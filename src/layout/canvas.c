#include "comitia/layout/canvas.h"
#include "comitia/common/server.h"
#include "comitia/common/log.h"
#include "comitia/common/util.h"
#include "comitia/manage/monitor.h"
#include "comitia/manage/client.h"
#include "comitia/input/pointer.h"
#include "comitia/dispatch/bind.h"
#include <math.h>
#include <stdlib.h>
#include <wlr/types/wlr_scene.h>
#include <wlr/types/wlr_cursor.h>

bool canvas_mode_active = false;

typedef struct { double cx,cy; } CanvasTag;
typedef struct {
  CanvasTag tags[33];
  double zoom, pan_x, pan_y;
  int32_t spawn_active;
  double sx1,sy1,sx2,sy2;
  struct wlr_scene_rect *rect;
  struct wlr_box pending;
  bool has_pending;
} CanvasMon;
static CanvasMon cmons[16];

static CanvasMon *cm(Monitor *m){
  int i=0; Monitor *it; wl_list_for_each(it,&server.monitors,link){ if(it==m) break; i++; }
  if(i<0||i>=16) i=0; return &cmons[i];
}

void canvas_init_monitor(Monitor *m){ CanvasMon *c=cm(m); memset(c,0,sizeof(*c)); c->zoom=1.0; }
void canvas_cleanup_monitor(Monitor *m){ CanvasMon *c=cm(m); if(c->rect){ wlr_scene_node_destroy(&c->rect->node); c->rect=NULL; } }

static int curtag(Monitor *m){ uint32_t t=get_mon_curtag(m); int i=0; while(i<32 && !((1u<<i)&t)) i++; return i<32?i:0; }

void canvas_get_scene_pos(Client *c, int32_t *x, int32_t *y){
  if(!c||!c->mon){ *x=c?c->geom.x:0; *y=c?c->geom.y:0; return; }
  CanvasMon *m=cm(c->mon); int t=curtag(c->mon);
  double z=m->zoom; if(fabs(z)<1e-6) z=1.0;
  *x=(int32_t)llround((c->geom.x + m->tags[t].cx) * z + m->pan_x);
  *y=(int32_t)llround((c->geom.y + m->tags[t].cy) * z + m->pan_y);
}
void canvas_apply_transform(Client *c, int32_t x, int32_t y){
  if(!c||!c->scene) return;
  if(!canvas_mode_active || !c->mon){ wlr_scene_node_set_position(&c->scene->node,x,y); return; }
  int32_t sx,sy; c->geom.x=x; c->geom.y=y; canvas_get_scene_pos(c,&sx,&sy);
  wlr_scene_node_set_position(&c->scene->node,sx,sy);
}
void canvas_pan(Monitor *m, double dx, double dy){
  if(!m) return; CanvasMon *c=cm(m); int t=curtag(m); c->tags[t].cx += dx; c->tags[t].cy += dy;
  Client *cl; wl_list_for_each(cl,&server.clients,link){ if(cl->mon==m && VISIBLEON(cl,m)) canvas_apply_transform(cl,cl->geom.x,cl->geom.y); }
}
void canvas_zoom(Monitor *m, double delta, double cx, double cy){
  if(!m) return; CanvasMon *c=cm(m); double old=c->zoom, nz=old+delta; if(nz<0.2)nz=0.2; if(nz>3.0)nz=3.0;
  c->pan_x = cx - (cx-c->pan_x)*nz/old; c->pan_y = cy - (cy-c->pan_y)*nz/old; c->zoom=nz;
  Client *cl; wl_list_for_each(cl,&server.clients,link){ if(cl->mon==m && VISIBLEON(cl,m)) canvas_apply_transform(cl,cl->geom.x,cl->geom.y); }
}
void canvas_zoom_reset(Monitor *m){ if(!m)return; CanvasMon *c=cm(m); c->zoom=1.0; c->pan_x=c->pan_y=0; Client *cl; wl_list_for_each(cl,&server.clients,link){ if(cl->mon==m&&VISIBLEON(cl,m)) canvas_apply_transform(cl,cl->geom.x,cl->geom.y);} }

bool canvas_spawnregion_active(void){ Monitor*m=server.selected_monitor?server.selected_monitor:monitor_at_point(server.cursor->x,server.cursor->y); return m&&cm(m)->spawn_active; }
void canvas_spawnregion_begin(void){
  Monitor*m=server.selected_monitor; if(!m||!canvas_mode_active) return; CanvasMon*c=cm(m); c->spawn_active=1; c->has_pending=false;
  c->sx1=c->sx2=server.cursor->x; c->sy1=c->sy2=server.cursor->y;
  if(!c->rect){ float col[4]={0.75f,0.52f,0.99f,0.20f}; c->rect=wlr_scene_rect_create(server.layers[LyrBlock],1,1,col); }
  wlr_scene_node_set_position(&c->rect->node,(int)c->sx1,(int)c->sy1); wlr_scene_rect_set_size(c->rect,1,1); wlr_scene_node_set_enabled(&c->rect->node,true);
}
void canvas_spawnregion_update(void){
  Monitor*m=server.selected_monitor; if(!m) return; CanvasMon*c=cm(m); if(!c->spawn_active||!c->rect) return;
  c->sx2=server.cursor->x; c->sy2=server.cursor->y;
  int x=(int)fmin(c->sx1,c->sx2), y=(int)fmin(c->sy1,c->sy2), w=(int)fabs(c->sx2-c->sx1), h=(int)fabs(c->sy2-c->sy1);
  if(w<1)w=1; if(h<1)h=1; wlr_scene_node_set_position(&c->rect->node,x,y); wlr_scene_rect_set_size(c->rect,w,h);
}
void canvas_spawnregion_cancel(void){ Monitor*m=server.selected_monitor; if(!m) return; CanvasMon*c=cm(m); c->spawn_active=0; if(c->rect) wlr_scene_node_set_enabled(&c->rect->node,false); }
void canvas_spawnregion_finish(void){
  Monitor*m=server.selected_monitor; if(!m) return; CanvasMon*c=cm(m); if(!c->spawn_active) return;
  c->spawn_active=0; if(c->rect) wlr_scene_node_set_enabled(&c->rect->node,false);
  double x1=c->sx1,y1=c->sy1,x2=server.cursor->x,y2=server.cursor->y;
  int sx=(int)fmin(x1,x2), sy=(int)fmin(y1,y2), sw=(int)fabs(x2-x1), sh=(int)fabs(y2-y1);
  if(sw<30||sh<30) return;
  double z=c->zoom; if(fabs(z)<1e-6)z=1.0; int t=curtag(m);
  c->pending.x=(int32_t)llround((sx-c->pan_x)/z - c->tags[t].cx);
  c->pending.y=(int32_t)llround((sy-c->pan_y)/z - c->tags[t].cy);
  c->pending.width=(int32_t)llround(sw/z); c->pending.height=(int32_t)llround(sh/z); c->has_pending=true;
  char *cmd[]={"kitty",NULL}; Arg a={.v=(void*)cmd}; spawn(&a);
}
void canvas_set_pending_spawn_geo(struct wlr_box geo){ Monitor*m=server.selected_monitor; if(m){cm(m)->pending=geo; cm(m)->has_pending=true;} }
bool canvas_take_pending_spawn_geo(struct wlr_box *geo){ Monitor*m=server.selected_monitor; if(!m) return false; CanvasMon*c=cm(m); if(!c->has_pending) return false; *geo=c->pending; c->has_pending=false; return true; }
void canvas_on_client_map(Client *c){
  if(!canvas_mode_active||!c||!c->mon) return;
  struct wlr_box g; if(canvas_take_pending_spawn_geo(&g)){ c->isfloating=1; c->geom=g; c->float_geom=g; }
}
