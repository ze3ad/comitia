#ifndef __LAYOUT_LAYOUT_H__
#define __LAYOUT_LAYOUT_H__ 1

#include "comitia/common/types.h"
#include "comitia/layout/dwindle.h"
#include "comitia/layout/horizontal.h"
#include "comitia/layout/overview.h"
#include "comitia/layout/scroll.h"
#include "comitia/layout/tag_ratio.h"
#include "comitia/layout/vertical.h"
#include <stdbool.h>
#include <stdint.h>

/* layout(s) */
typedef struct Layout {
	const char *symbol;
	void (*arrange)(Monitor *);
	const char *name;
	uint32_t id;
} Layout;

extern Layout overviewlayout;

enum {
	TILE,
	SCROLLER,
	GRID,
	MONOCLE,
	DECK,
	CENTER_TILE,
	VERTICAL_SCROLLER,
	VERTICAL_TILE,
	VERTICAL_GRID,
	VERTICAL_DECK,
	RIGHT_TILE,
	DWINDLE,
	FAIR,
	VERTICAL_FAIR,
};

extern Layout layouts[14];

#endif
