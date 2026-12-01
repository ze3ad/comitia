#ifndef COMITIA_DRAW_DIM_NODE_H
#define COMITIA_DRAW_DIM_NODE_H

#include <cairo.h>
#include <stdbool.h>
#include <stdint.h>
#include <wlr/types/wlr_buffer.h>

#if defined(__has_include) && __has_include(<scenefx/types/wlr_scene.h>)
#include <scenefx/types/wlr_scene.h>
#else
#include <wlr/types/wlr_scene.h>
#endif

struct comitia_dim_buffer {
	struct wlr_buffer base;
	cairo_surface_t *surface;
};

typedef struct ComitiaDimNode {
	struct wlr_scene_buffer *scene_buffer;
	struct comitia_dim_buffer *buffer;
	float color[4];
} ComitiaDimNode;

ComitiaDimNode *comitia_dim_node_create(struct wlr_scene_tree *parent,
										  const float color[4]);
void comitia_dim_node_destroy(ComitiaDimNode *node);

void comitia_dim_node_set_color(ComitiaDimNode *node, const float color[4]);
void comitia_dim_node_set_radius(ComitiaDimNode *node, int32_t radius);
void comitia_dim_node_set_box(ComitiaDimNode *node, int32_t x, int32_t y,
							   int32_t width, int32_t height);
void comitia_dim_node_set_enabled(ComitiaDimNode *node, bool enabled);

#endif
