#ifndef __LAYOUT_CANVAS_H__
#define __LAYOUT_CANVAS_H__ 1
#include "comitia/common/types.h"
#include <stdint.h>
#include <stdbool.h>
void canvas_init_monitor(Monitor *m);
void canvas_cleanup_monitor(Monitor *m);
void canvas_apply_transform(Client *c, int32_t x, int32_t y);
void canvas_get_scene_pos(Client *c, int32_t *x, int32_t *y);
void canvas_pan(Monitor *m, double dx, double dy);
void canvas_zoom(Monitor *m, double delta, double cx, double cy);
void canvas_zoom_reset(Monitor *m);
void canvas_spawnregion_begin(void);
void canvas_spawnregion_update(void);
void canvas_spawnregion_finish(void);
void canvas_spawnregion_cancel(void);
bool canvas_spawnregion_active(void);
void canvas_set_pending_spawn_geo(struct wlr_box geo);
bool canvas_take_pending_spawn_geo(struct wlr_box *geo);
void canvas_on_client_map(Client *c);
extern bool canvas_mode_active;
#endif
