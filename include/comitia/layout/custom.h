#ifndef __LAYOUT_CUSTOM_H__
#define __LAYOUT_CUSTOM_H__ 1

typedef struct Monitor Monitor;
typedef struct Layout Layout;
#include <stdbool.h>
#include <stdint.h>

#define CUSTOM_LAYOUT_MAX_ZONES 16
#define CUSTOM_LAYOUT_MAX 32

typedef struct CustomZone {
	float x, y, w, h;
	bool main;
} CustomZone;

typedef struct CustomLayoutDef {
	char name[64];
	char symbol[16];
	CustomZone zones[CUSTOM_LAYOUT_MAX_ZONES];
	int zone_count;
	int overflow_last; /* 1: stack extras in last zone */
} CustomLayoutDef;

void custom_layout_register_all(void);
void custom_layout_clear(void);
const Layout *custom_layout_get(const char *name);
void custom_layout_arrange(Monitor *m, const CustomLayoutDef *def);

#endif
