#define _POSIX_C_SOURCE 200809L
#include "comitia/layout/custom.h"
#include "comitia/common/server.h"
#include "comitia/common/util.h"
#include "comitia/config/parse.h"
#include "comitia/layout/arrange.h"
#include "comitia/layout/layout.h"
#include "comitia/manage/client.h"
#include "comitia/manage/monitor.h"
#include <math.h>
#include <string.h>
#include <wlr/types/wlr_output_layout.h>

extern Layout layouts[];

static Layout custom_layout_objs[CUSTOM_LAYOUT_MAX];
static char custom_symbols[CUSTOM_LAYOUT_MAX][16];
static char custom_names[CUSTOM_LAYOUT_MAX][64];
static int custom_count = 0;

static bool visible_tiled(Client *c, Monitor *m) {
	return VISIBLEON(c, m) && ISTILED(c);
}

static const CustomLayoutDef *def_for_layout(const Layout *l) {
	if (!l) return NULL;
	for (int i = 0; i < config.custom_layout_count; i++) {
		if (strcmp(config.custom_layouts[i].name, l->name) == 0)
			return &config.custom_layouts[i];
	}
	return NULL;
}

static void arrange_custom(Monitor *m) {
	if (!m) return;
	const Layout *l = m->pertag->ltidxs[get_mon_curtag(m)];
	const CustomLayoutDef *def = def_for_layout(l);
	if (!def || def->zone_count <= 0) { tile(m); return; }

	int n = 0; Client *c;
	wl_list_for_each(c, &server.clients, link) if (visible_tiled(c, m)) n++;
	if (n == 0) return;

	struct wlr_box box = m->w;
	int goh = server.enable_gaps ? (int)m->gappoh : 0;
	int gov = server.enable_gaps ? (int)m->gappov : 0;
	int gih = server.enable_gaps ? (int)m->gappih : 0;
	int giv = server.enable_gaps ? (int)m->gappiv : 0;
	if (config.smartgaps && n == 1) { goh = gov = gih = giv = 0; }
	box.x += goh; box.y += gov; box.width -= 2*goh; box.height -= 2*gov;
	if (box.width < 1) box.width = 1;
	if (box.height < 1) box.height = 1;

	int zi = 0;
	wl_list_for_each(c, &server.clients, link) {
		if (!visible_tiled(c, m)) continue;
		int slot = zi < def->zone_count ? zi : def->zone_count - 1;
		const CustomZone *z = &def->zones[slot];
		int x = box.x + (int)lroundf(z->x * box.width);
		int y = box.y + (int)lroundf(z->y * box.height);
		int w = (int)lroundf(z->w * box.width);
		int h = (int)lroundf(z->h * box.height);
		/* simple gap inside zones: split gap between adjacent edges by inset */
		x += gih / 2; y += giv / 2; w -= gih; h -= giv;
		if (w < 1) w = 1;
		if (h < 1) h = 1;
		client_tile_resize(c, (struct wlr_box){x, y, w, h}, 0);
		zi++;
	}
}

void custom_layout_clear(void) {
	custom_count = 0;
	memset(custom_layout_objs, 0, sizeof(custom_layout_objs));
}

void custom_layout_register_all(void) {
	custom_layout_clear();
	int n = config.custom_layout_count;
	if (n > CUSTOM_LAYOUT_MAX) n = CUSTOM_LAYOUT_MAX;
	for (int i = 0; i < n; i++) {
		CustomLayoutDef *d = &config.custom_layouts[i];
		snprintf(custom_symbols[i], sizeof(custom_symbols[i]), "%s", d->symbol[0] ? d->symbol : "C");
		snprintf(custom_names[i], sizeof(custom_names[i]), "%s", d->name);
		custom_layout_objs[i].symbol = custom_symbols[i];
		custom_layout_objs[i].arrange = arrange_custom;
		custom_layout_objs[i].name = custom_names[i];
		custom_layout_objs[i].id = 1000 + i;
	}
	custom_count = n;
}

const Layout *custom_layout_get(const char *name) {
	if (!name) return NULL;
	for (int i = 0; i < custom_count; i++) {
		if (strcmp(custom_layout_objs[i].name, name) == 0) return &custom_layout_objs[i];
	}
	return NULL;
}

void custom_layout_arrange(Monitor *m, const CustomLayoutDef *def) {
	(void)def; arrange_custom(m);
}
