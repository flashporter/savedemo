/* Save Demo: the lower screen and the 3D depth.
   The upper screen shows the boxes and the messages, without the row of buttons; on the lower one the same boxes are dragged
   with the stylus, and the buttons are below them.
   ADAPTATION: Flash has no second screen and no stereo picture. */
#include "platform/flash/port_hooks.h"

enum { FIELD_H = 278 }; /* the buttons of the original begin here */

/* the big dim "Click to Drag" is far away, the boxes lie on the screen, the one that is held lifts off it */
/* as2c-base: fde51fde833c */
bool PortHooks_layer(void *object, float *depth)
{
	PlayState *s = PORT_STATE(PlayState);
	if (s == NULL) { /* the title screen: "click to test" is the lower screen's button */
		return !as3_is(object, &FlxText_class) || FlxText_get_size(object) >= 32;
	}
	if (object == (void *)s->demoSave || object == (void *)s->demoLoad || object == (void *)s->demoClear || object == (void *)s->demoQuit) {
		return false;
	}
	if (s->dragging && s->dragTarget != NULL && (object == (void *)s->dragTarget ||
		(as3_is(s->dragTarget, &FlxButton_class) && object == (void *)((FlxButton *)s->dragTarget)->label))) {
		*depth = -0.7f;
	} else if (as3_is(object, &FlxText_class) && FlxText_get_size(object) >= 50) {
		*depth = 0.9f;
	}
	return true;
}

/* as2c-base: 93c8e46e27f1 */
bool PortHooks_drawBottom(BitmapData *dst)
{
	PlayState *s = PORT_STATE(PlayState);
	if (s == NULL || s->boxGroup == NULL) {
		PortHooks_view(0, 0, 0, 0);
		PortHooks_start(dst, "Save Demo", "Drag the boxes with the stylus,\nsave where they are, and load it again.");
		return true;
	}
	PortHooks_view(0, 0, FlxG_width, FIELD_H);
	PortHooks_rect(dst, 0, 0, 320, 240, 0xFF000000u);
	const Number k = 0.72;
	const int x0 = 16, y0 = 3, w = (int)(FlxG_width * k), h = (int)(FIELD_H * k);
	PortHooks_rect(dst, x0 - 2, y0 - 2, w + 4, h + 4, 0xFF747474u);
	PortHooks_rect(dst, x0, y0, w, h, 0xFF000000u);
	PortHooks_text(dst, x0, y0 + h / 2 - 12, w, "drag the boxes here", 16, 0xFF222222u, "center", NULL);
	PortHooks_touchStage(x0, y0, w, h, 0, 0, FlxG_width, FIELD_H);
	const FlxGroup *g = s->boxGroup;
	for (uint32_t i = 0; g->members != NULL && i < g->members->length; i++) {
		FlxButton *b = List_getObj(g->members, (int32_t)i);
		if (b == NULL || !b->exists) {
			continue;
		}
		bool held = s->dragging && (void *)s->dragTarget == (void *)b;
		int x = x0 + (int)(b->x * k), y = y0 + (int)(b->y * k), side = 23;
		PortHooks_rect(dst, x, y, side, side, 0xFF000000u);
		PortHooks_rect(dst, x + 1, y + 1, side - 2, side - 2, held ? 0xFFFFFFFFu : 0xFFAAAAAAu);
		PortHooks_text(dst, x, y + 6, side, FlxText_get_text(b->label), 8, 0xFF333333u, "center", NULL);
	}
	PortHooks_rect(dst, 0, y0 + h + 2, 320, 240 - y0 - h - 2, 0xFF000000u); /* (a box that hangs out below) */
	PortHooks_button(dst, 4, 209, 75, 28, "Save Locations", "Save", false);
	PortHooks_button(dst, 83, 209, 75, 28, "Load Locations", "Load", false);
	PortHooks_button(dst, 162, 209, 75, 28, "Clear Save", "Clear", false);
	PortHooks_button(dst, 241, 209, 75, 28, "Quit", NULL, false);
	return true;
}
