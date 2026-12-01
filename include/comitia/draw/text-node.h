#ifndef jump_label_node_H
#define jump_label_node_H

#include <cairo.h>
#include <pango/pango.h>
#include <pango/pangocairo.h>
#include <stdbool.h>
#include <stdint.h>

#if defined(__has_include) && __has_include(<scenefx/types/wlr_scene.h>)
#include <scenefx/types/wlr_scene.h>
#else
#include <wlr/types/wlr_scene.h>
#endif

typedef struct {
	float fg_color[4];
	float bg_color[4];
	float focus_fg_color[4];
	float focus_bg_color[4];
	float border_color[4];
	int32_t border_width;
	int32_t corner_radius;
	int32_t padding_x;
	int32_t padding_y;
	const char *font_desc;
} DecorateDrawData;

struct comitia_text_buffer {
	struct wlr_buffer base;
	cairo_surface_t *surface;
};

struct comitia_text_measure {
	cairo_surface_t *surface;
	cairo_t *cr;
	PangoContext *context;
	PangoLayout *layout;
	float scale;
};

typedef struct ComitiaJumpLabel {
	struct wlr_scene_tree *scene;
	struct wlr_scene_rect *border;
	struct wlr_scene_rect *bg;
	struct wlr_scene_buffer *scene_buffer;
	struct comitia_text_buffer *buffer;
	struct comitia_text_measure measure;

	float fg_color[4];
	float bg_color[4];
	float focus_fg_color[4];
	float focus_bg_color[4];
	float border_color[4];
	int32_t border_width;
	int32_t corner_radius;
	int32_t padding_x;
	int32_t padding_y;
	char *font_desc;

	char *cached_text;
	char *cached_font_desc;
	float cached_scale;
	float cached_fg_color[4];
	bool cached_focused;
	int32_t surface_pixel_w;
	int32_t surface_pixel_h;

	bool focused;

	int32_t text_logical_w;
	int32_t text_logical_h;
	int32_t logical_width;
	int32_t logical_height;
} ComitiaJumpLabel;

typedef struct ComitiaBarDecoration {
	uint32_t type;
	bool is_tab;
	struct wlr_scene_tree *scene;
	struct wlr_scene_rect *border;
	struct wlr_scene_rect *bg;
	struct wlr_scene_buffer *scene_buffer;
	struct comitia_text_buffer *buffer;
	void *node_data;
	struct comitia_text_measure measure;

	float fg_color[4];
	float bg_color[4];
	float focus_fg_color[4];
	float focus_bg_color[4];
	float border_color[4];
	int32_t border_width;
	int32_t corner_radius;
	int32_t padding_x;
	int32_t padding_y;
	char *font_desc;

	int32_t target_width;
	int32_t target_height;

	char *cached_text;
	char *cached_font_desc;
	float cached_scale;
	float cached_fg_color[4];
	bool cached_focused;
	bool cached_center_secondary_line;
	int32_t cached_clip_pixel_w;
	int32_t surface_pixel_w;
	int32_t surface_pixel_h;

	bool focused;
	bool center_secondary_line;

	char *last_text;
	float last_scale;

	int32_t text_logical_w;
	int32_t text_logical_h;
	int32_t logical_width;
	int32_t logical_height;

	struct wlr_scene_buffer *close_buffer;
	struct comitia_text_buffer *close_texture;
	bool close_enabled;
	bool close_hover;
	int32_t close_size;
	int32_t close_margin;
	float close_color[4];
	float close_hover_color[4];
	float close_x_color[4];
	int32_t close_cached_size;
	float close_cached_scale;
	bool close_cached_hover;
	bool close_cached_valid;
} ComitiaBarDecoration;

void comitia_text_global_finish(void);
ComitiaJumpLabel *
comitia_jump_label_node_create(struct wlr_scene_tree *parent,
								DecorateDrawData data);
void comitia_jump_label_node_destroy(ComitiaJumpLabel *node);
void comitia_jump_label_node_set_background(ComitiaJumpLabel *node, float r,
											 float g, float b, float a);
void comitia_jump_label_node_set_border(ComitiaJumpLabel *node, float r,
										 float g, float b, float a,
										 int32_t width, int32_t radius);
void comitia_jump_label_node_set_padding(ComitiaJumpLabel *node,
										  int32_t pad_x, int32_t pad_y);
void comitia_jump_label_node_update(ComitiaJumpLabel *node, const char *text,
									 float scale);

ComitiaBarDecoration *comitia_bar_decoration_create(
	void *cdata, uint32_t type, bool is_tab, struct wlr_scene_tree *parent,
	DecorateDrawData data, int32_t width, int32_t height);
void comitia_bar_decoration_destroy(ComitiaBarDecoration *node);
void comitia_bar_decoration_set_size(ComitiaBarDecoration *node,
									  int32_t width, int32_t height);
void comitia_bar_decoration_update(ComitiaBarDecoration *node,
									const char *text, float scale);

void comitia_jump_label_node_set_focus(ComitiaJumpLabel *node, bool focused);
void comitia_bar_decoration_set_focus(ComitiaBarDecoration *node,
									   bool focused);
void comitia_bar_decoration_set_center_secondary_line(
	ComitiaBarDecoration *node, bool centered);

void comitia_bar_decoration_set_colors(ComitiaBarDecoration *node,
										const float fg[4], const float bg[4]);

void comitia_bar_decoration_set_close(ComitiaBarDecoration *node,
									   bool enabled, int32_t size,
									   int32_t margin);
void comitia_bar_decoration_set_close_color(ComitiaBarDecoration *node,
											 const float circle[4]);
void comitia_bar_decoration_set_close_hover(ComitiaBarDecoration *node,
											 bool hover);
bool comitia_bar_decoration_close_contains(ComitiaBarDecoration *node,
											double lx, double ly);

void comitia_jump_label_node_apply_config(ComitiaJumpLabel *node,
										   const DecorateDrawData *data);
void comitia_bar_decoration_apply_config(ComitiaBarDecoration *node,
										  const DecorateDrawData *data);
#endif // jump_label_node_H
