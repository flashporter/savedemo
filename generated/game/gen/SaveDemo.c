/* SaveDemo.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT SaveDemo_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.DisplayObject_sigOf = (void *)Sprite_sigOf,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObjectContainer_addBounds,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_contentHitTest = (void *)Sprite_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObjectContainer_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObjectContainer_hitTestPoint,
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
	.DisplayObject_contentCacheKey = (void *)Sprite_contentCacheKey,
	.DisplayObject_pixelContent = (void *)Sprite_pixelContent,
	.DisplayObject_contentRecordable = (void *)Sprite_contentRecordable,
	.DisplayObject_drawContent = (void *)Sprite_drawContent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef SaveDemo_gcRefs[] = {
	{(uint16_t)offsetof(SaveDemo, _listeners), 1},
	{(uint16_t)offsetof(SaveDemo, _dispatchTarget), 1},
	{(uint16_t)offsetof(SaveDemo, name), 0},
	{(uint16_t)offsetof(SaveDemo, _mask), 0},
	{(uint16_t)offsetof(SaveDemo, _maskOwner), 0},
	{(uint16_t)offsetof(SaveDemo, _parent), 0},
	{(uint16_t)offsetof(SaveDemo, loadedBy), 0},
	{(uint16_t)offsetof(SaveDemo, blendMode), 0},
	{(uint16_t)offsetof(SaveDemo, filters), 0},
	{(uint16_t)offsetof(SaveDemo, scrollRect), 0},
	{(uint16_t)offsetof(SaveDemo, opaqueBackground), 1},
	{(uint16_t)offsetof(SaveDemo, accessibilityProperties), 1},
	{(uint16_t)offsetof(SaveDemo, scale9Grid), 0},
	{(uint16_t)offsetof(SaveDemo, _clipBd), 0},
	{(uint16_t)offsetof(SaveDemo, _filterBd), 0},
	{(uint16_t)offsetof(SaveDemo, _cacheBd), 0},
	{(uint16_t)offsetof(SaveDemo, _ct), 0},
	{(uint16_t)offsetof(SaveDemo, focusRect), 1},
	{(uint16_t)offsetof(SaveDemo, contextMenu), 1},
	{(uint16_t)offsetof(SaveDemo, _children), 0},
	{(uint16_t)offsetof(SaveDemo, hitArea), 0},
	{(uint16_t)offsetof(SaveDemo, soundTransform), 1},
	{(uint16_t)offsetof(SaveDemo, _graphics), 0},
	{(uint16_t)offsetof(SaveDemo, _state), 0},
	{(uint16_t)offsetof(SaveDemo, _mouse), 0},
	{(uint16_t)offsetof(SaveDemo, _iState), 0},
	{(uint16_t)offsetof(SaveDemo, _requestedState), 0},
	{(uint16_t)offsetof(SaveDemo, _focus), 0},
	{(uint16_t)offsetof(SaveDemo, _soundTray), 0},
	{(uint16_t)offsetof(SaveDemo, _soundTrayBars), 0},
	{(uint16_t)offsetof(SaveDemo, _debugger), 0},
	{(uint16_t)offsetof(SaveDemo, _replay), 0},
	{(uint16_t)offsetof(SaveDemo, _replayCancelKeys), 0},
	{(uint16_t)offsetof(SaveDemo, _replayCallback), 1},
};
const As3Class SaveDemo_class = {
	"SaveDemo", &FlxGame_class, (void *(*)(void))SaveDemo_new,
	.gvt = &SaveDemo_gvt,
	.gcRefs = SaveDemo_gcRefs,
	.gcRefCount = 34,
};

SaveDemo *SaveDemo_new(void)
{
	if (!SaveDemo_inited)
		SaveDemo_static_init();
	SaveDemo *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &SaveDemo_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	self->_soundTrayTimer = NAN;
	AS3_STORE_WB_ANY(self->_replayCallback, ANY_NULL);
	SaveDemo_ctor(self);
	return self;
}

void SaveDemo_ctor(SaveDemo *self)
{
	SUPER(FlxGame_ctor((FlxGame *)self, 400, 300, &MenuState_class, 1, 20, 20, false));
	self->forceDebugger = true;
}

bool SaveDemo_inited;
void SaveDemo_static_init(void)
{
	if (SaveDemo_inited)
		return;
	SaveDemo_inited = true;
	FlxGame_static_init();
}
