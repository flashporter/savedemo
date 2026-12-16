/* PlayState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static As3DynSite _dx1; /* a dynamic access's site */
static As3DynSite _dx2; /* a dynamic access's site */
static As3DynSite _dx3; /* a dynamic access's site */
static As3DynSite _dx4; /* a dynamic access's site */
static As3DynSite _dx5; /* a dynamic access's site */
static As3DynSite _dx6; /* a dynamic access's site */
static As3DynSite _dx7; /* a dynamic access's site */
static As3DynSite _dx8; /* a dynamic access's site */
static As3DynSite _dx9; /* a dynamic access's site */
static As3DynSite _dx10; /* a dynamic access's site */
static As3DynSite _dx11; /* a dynamic access's site */
static As3DynSite _dx12; /* a dynamic access's site */
static As3DynSite _dx13; /* a dynamic access's site */
static As3DynSite _dx14; /* a dynamic access's site */
static As3DynSite _dx15; /* a dynamic access's site */

static const GameVT PlayState_gvt = {
	.FlxBasic_destroy = (void *)FlxGroup_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)PlayState_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)FlxGroup_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)PlayState_create,
};
static const As3GcRef PlayState_gcRefs[] = {
	{(uint16_t)offsetof(PlayState, cameras), 0},
	{(uint16_t)offsetof(PlayState, members), 0},
	{(uint16_t)offsetof(PlayState, _sortIndex), 0},
	{(uint16_t)offsetof(PlayState, gameSave), 0},
	{(uint16_t)offsetof(PlayState, boxGroup), 0},
	{(uint16_t)offsetof(PlayState, dragOffset), 0},
	{(uint16_t)offsetof(PlayState, dragTarget), 0},
	{(uint16_t)offsetof(PlayState, demoSave), 0},
	{(uint16_t)offsetof(PlayState, demoLoad), 0},
	{(uint16_t)offsetof(PlayState, demoClear), 0},
	{(uint16_t)offsetof(PlayState, demoQuit), 0},
	{(uint16_t)offsetof(PlayState, topText), 0},
};
const As3Class PlayState_class = {
	"PlayState", &FlxState_class, (void *(*)(void))PlayState_new,
	.gvt = &PlayState_gvt,
	.gcRefs = PlayState_gcRefs,
	.gcRefCount = 12,
};

PlayState *PlayState_new(void)
{
	PlayState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &PlayState_class;
	self->length = NAN;
	self->numBoxes = 20;
	self->dragging = false;
	PlayState_ctor(self);
	return self;
}

void PlayState_ctor(PlayState *self)
{
	SUPER(FlxState_ctor((FlxState *)self));
}

void PlayState_create(PlayState *self)
{
	FlxText *dragText = NULL;
	int32_t i = 0;
	FlxButton *box = NULL;
	Number _t1;
	uint32_t _t2;
	Number _t3;
	Number _t4;
	Number _t5;
	AS3_SELF(self);
	FlxG_set_framerate(60);
	FlxG_set_flashFramerate(60);
	/* So here's the core of this demo - the FlxSave you have to instantiate a new one before you can use it */
	AS3_STORE_FIELD(FlxSave *, self, self->gameSave, FlxSave_new());
	/* And then you have to bind it to the save data, you can use different bind strings in different parts of your game */
	/* you MUST bind the save before it can be used. */
	FlxSave_bind((FlxSave *)self->gameSave, "SaveDemo");
	/* Since we need the text before the usual end of the demo we'll initialize it up here. */
	AS3_STORE_FIELD(FlxText *, self, self->topText, FlxText_new(0, 2, FlxG_width, "Welcome!", true));
	FlxText_set_alignment(self->topText, "center");
	/* This just makes some dim text with instructions */
	dragText = (_t1 = (((Number)FlxG_height / 2) - 20), _t2 = FlxG_width, FlxText_new(5, _t1, _t2, NativeText_lang("PlayState.create#4", "Click to Drag"), true));
	V_FlxSprite_set_color(dragText, AS3_UINT(0x10101010));
	FlxText_set_size(dragText, 50);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)dragText);
	/* Set out offset to non-null here */
	AS3_STORE_FIELD(FlxPoint *, self, self->dragOffset, FlxPoint_new(0, 0));
	/* Make a group to place the boxes in */
	AS3_STORE_FIELD(FlxGroup *, self, self->boxGroup, FlxGroup_new(0));
	/* And let's make some boxes! */
	for (i = 0; i < self->numBoxes; i++) {
		/* If we already have some save data to work with, then let's go ahead and put it to use */
		if (!any_is_null(dyn_get_site(&_dx1, &PlayState_class, AS3_NN(FlxSave *, self->gameSave)->data, "boxPositions"))) {
			box = (_t3 = any_to_num(dyn_get_site(&_dx3, &PlayState_class, dyn_index_in(&PlayState_class, dyn_get_site(&_dx2, &PlayState_class, AS3_NN(FlxSave *, self->gameSave)->data, "boxPositions"), any_num(i)), "x")), _t4 = any_to_num(dyn_get_site(&_dx5, &PlayState_class, dyn_index_in(&PlayState_class, dyn_get_site(&_dx4, &PlayState_class, AS3_NN(FlxSave *, self->gameSave)->data, "boxPositions"), any_num(i)), "y")), FlxButton_new(_t3, _t4, as3_num_toString((((int64_t)i + 1)), 10), any_obj(NULL)));
			/* I'm using a FlxButton in this instance because I can use if(button.state == FlxButton.PRESSED) */
			/* to detect if the mouse is held down on a button */
			FlxText_set_text(self->topText, "Loaded positions");
		} else {
			/* If not, oh well we'll just put them in the default locations */
			box = (_t5 = ((((Number)i * 35)) + 9), FlxButton_new(_t5, 50, as3_num_toString((((int64_t)i + 1)), 10), any_obj(NULL)));
			if (((Number)i * 35) > 360) {
				AS3_NN(FlxButton *, box)->y = 85;
				AS3_NN(FlxButton *, box)->x = (((((Number)i * 35) - 2)) - 339);
			}
			FlxText_set_text(self->topText, "No save found, using default positions");
		}
		FlxSprite_makeGraphic((FlxSprite *)box, 32, 32, 0xFFAAAAAAu, false, NULL);
		/* Make a graphic for our button, instead of the default */
		FlxGroup_add((FlxGroup *)self->boxGroup, (FlxBasic *)box);
		/* And add it to the group */
	}
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->boxGroup);
	/* Add the group to the state */
	/* Get out buttons set up along the bottom of the screen */
	AS3_STORE_FIELD(FlxButton *, self, self->demoSave, FlxButton_new(2, (Number)(((int64_t)FlxG_height - 22)), "Save Locations", any_fn(self, (void *)PlayState_onSave)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->demoSave);
	AS3_STORE_FIELD(FlxButton *, self, self->demoLoad, FlxButton_new(82, (Number)(((int64_t)FlxG_height - 22)), "Load Locations", any_fn(self, (void *)PlayState_onLoad)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->demoLoad);
	AS3_STORE_FIELD(FlxButton *, self, self->demoClear, FlxButton_new(202, (Number)(((int64_t)FlxG_height - 22)), "Clear Save", any_fn(self, (void *)PlayState_onClear)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->demoClear);
	AS3_STORE_FIELD(FlxButton *, self, self->demoQuit, FlxButton_new(320, (Number)(((int64_t)FlxG_height - 22)), "Quit", any_fn(self, (void *)PlayState_onQuit)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->demoQuit);
	/* Let's not forget about our old text, which needs to be above everything else */
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->topText);
	/* Let's re show the cursors */
	Mouse_show((Mouse *)FlxG_mouse, NULL, 1, 0, 0);
	flash_ui_Mouse_hide();
}

void PlayState_update(PlayState *self)
{
	FlxButton *a = NULL;
	uint32_t _i1;
	As3List *_l1;
	AS3_SELF(self);
	/* This is just to make the text at the top fade out */
	if (FlxSprite_get_alpha((FlxSprite *)self->topText) > 0) {
		FlxSprite_set_alpha((FlxSprite *)self->topText, (FlxSprite_get_alpha((FlxSprite *)self->topText) - .005));
	}
	SUPER(FlxGroup_update((FlxGroup *)self));
	/* if you've clicked, lets see if you clicked on a button */
	/* Note something like this needs to be after super.update() that way the button's state has updated to reflect the mouse event */
	if (Mouse_justPressed((Mouse *)FlxG_mouse)) {
		for (_l1 = AS3_NN(FlxGroup *, self->boxGroup)->members, _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
			if (!list_has_item(_l1, _i1))
				continue;
			a = AS3_ITEM_TO(FlxButton *, List_get(_l1, _i1), List_getObj(_l1, _i1), &FlxButton_class);
			if (AS3_NN(FlxButton *, a)->status == FlxButton_PRESSED) {
				AS3_NN(FlxPoint *, self->dragOffset)->x = (AS3_NN(FlxButton *, a)->x - AS3_NN(Mouse *, FlxG_mouse)->x);
				/* The offset is used to make the box stick to the cursor and not snap to the corner */
				AS3_NN(FlxPoint *, self->dragOffset)->y = (AS3_NN(FlxButton *, a)->y - AS3_NN(Mouse *, FlxG_mouse)->y);
				self->dragging = true;
				AS3_STORE_FIELD(FlxObject *, self, self->dragTarget, (FlxObject *)a);
			}
		}
	}
	/* If you let go, then release that box! */
	if (Mouse_justReleased((Mouse *)FlxG_mouse)) {
		AS3_STORE_FIELD(FlxObject *, self, self->dragTarget, NULL);
		self->dragging = false;
	}
	/* And lets move the box around */
	if (self->dragging) {
		AS3_NN(FlxObject *, self->dragTarget)->x = (AS3_NN(Mouse *, FlxG_mouse)->x + AS3_NN(FlxPoint *, self->dragOffset)->x);
		AS3_NN(FlxObject *, self->dragTarget)->y = (AS3_NN(Mouse *, FlxG_mouse)->y + AS3_NN(FlxPoint *, self->dragOffset)->y);
	}
}

/* Called when the user clicks the 'Save Locations' button */
void PlayState_onSave(PlayState *self)
{
	FlxButton *a = NULL;
	int32_t tempCount = 0;
	Any _t1;
	uint32_t _i2;
	As3List *_l2;
	uint32_t _i3;
	As3List *_l3;
	Any _t4;
	int32_t _t5;
	FlxPoint *_t6;
	AS3_SELF(self);
	/* Do we already have a save? if not then we need to make one */
	if (any_is_null(dyn_get_site(&_dx6, &PlayState_class, AS3_NN(FlxSave *, self->gameSave)->data, "boxPositions"))) {
		/* lets make a new array at the location data/ */
		/* don't worry, if its not there - then flash will make a new variable there */
		/* You can also do something like gameSave.data.randomBool = true; */
		/* and if randomBool didn't exist before, then flash will create a boolean there. */
		/* though it's best to make a new type() before setting it, so you know the correct type is kept */
		_t1 = AS3_NN(FlxSave *, self->gameSave)->data, dyn_set_site(&_dx7, &PlayState_class, _t1, "boxPositions", any_obj(List_new()));
		for (_l2 = AS3_NN(FlxGroup *, self->boxGroup)->members, _i2 = 0; _l2 != NULL && _i2 < _l2->length; _i2++) {
			if (!list_has_item(_l2, _i2))
				continue;
			a = AS3_ITEM_TO(FlxButton *, List_get(_l2, _i2), List_getObj(_l2, _i2), &FlxButton_class);
			/* Cast the boxPositions as an array, you don't have to - but i like my FlashDevelop to highlight so i know im doing it right. */
			List_push(AS3_NN(As3List *, ((As3List *)as3_as(any_to_inst(dyn_get_site(&_dx8, &PlayState_class, AS3_NN(FlxSave *, self->gameSave)->data, "boxPositions")), &As3List_class))), any_obj(FlxPoint_new(AS3_NN(FlxButton *, a)->x, AS3_NN(FlxButton *, a)->y)));
		}
		FlxText_set_text(self->topText, "Created a new save, and saved positions");
		FlxSprite_set_alpha((FlxSprite *)self->topText, 1);
	} else {
		/* So we already have some save data? lets overwrite the data WITHOUT ASKING! oooh so bad :P */
		/* Now we're not doing a real for-loop here, because i REALLY like for each, so we'll need our own index count */
		tempCount = 0;
		/* For each button in the group boxGroup - I'm sure you see why I like this already */
		for (_l3 = AS3_NN(FlxGroup *, self->boxGroup)->members, _i3 = 0; _l3 != NULL && _i3 < _l3->length; _i3++) {
			if (!list_has_item(_l3, _i3))
				continue;
			a = AS3_ITEM_TO(FlxButton *, List_get(_l3, _i3), List_getObj(_l3, _i3), &FlxButton_class);
			_t4 = dyn_get_site(&_dx9, &PlayState_class, AS3_NN(FlxSave *, self->gameSave)->data, "boxPositions"), _t5 = tempCount, _t6 = FlxPoint_new(AS3_NN(FlxButton *, a)->x, AS3_NN(FlxButton *, a)->y), dyn_index_set_in(&PlayState_class, _t4, any_num(_t5), any_obj(_t6));
			tempCount++;
		}
		FlxText_set_text(self->topText, "Overwrote old positions");
		FlxSprite_set_alpha((FlxSprite *)self->topText, 1);
	}
}

/* Called when the user clicks the 'Load Locations' button */
void PlayState_onLoad(PlayState *self)
{
	int32_t tempCount = 0;
	FlxButton *a = NULL;
	uint32_t _i1;
	As3List *_l1;
	AS3_SELF(self);
	/* Loading what? Theres no save data! */
	if (any_is_null(dyn_get_site(&_dx10, &PlayState_class, AS3_NN(FlxSave *, self->gameSave)->data, "boxPositions"))) {
		FlxText_set_text(self->topText, "Failed to load - There's no save");
		FlxSprite_set_alpha((FlxSprite *)self->topText, 1);
	} else {
		/* Note that above I saved the positions as an array of FlxPoints, When the SWF is closed and re-opened the Types in the */
		/* array lose their type, and for some reason cannot be re-cast as a FlxPoint. They become regular Flash Objects with the correct */
		/* variables though, so you're safe to use them - just your IDE won't highlight recognize and highlight the variables */
		tempCount = 0;
		for (_l1 = AS3_NN(FlxGroup *, self->boxGroup)->members, _i1 = 0; _l1 != NULL && _i1 < _l1->length; _i1++) {
			if (!list_has_item(_l1, _i1))
				continue;
			a = AS3_ITEM_TO(FlxButton *, List_get(_l1, _i1), List_getObj(_l1, _i1), &FlxButton_class);
			AS3_NN(FlxButton *, a)->x = any_to_num(dyn_get_site(&_dx12, &PlayState_class, dyn_index_in(&PlayState_class, dyn_get_site(&_dx11, &PlayState_class, AS3_NN(FlxSave *, self->gameSave)->data, "boxPositions"), any_num(tempCount)), "x"));
			AS3_NN(FlxButton *, a)->y = any_to_num(dyn_get_site(&_dx14, &PlayState_class, dyn_index_in(&PlayState_class, dyn_get_site(&_dx13, &PlayState_class, AS3_NN(FlxSave *, self->gameSave)->data, "boxPositions"), any_num(tempCount)), "y"));
			tempCount++;
		}
		FlxText_set_text(self->topText, "Loaded positions");
		FlxSprite_set_alpha((FlxSprite *)self->topText, 1);
	}
}

/* Called when the user clicks the 'Clear Save' button */
void PlayState_onClear(PlayState *self)
{
	AS3_SELF(self);
	/* Lets just wipe the whole boxPositions array */
	dyn_set_site(&_dx15, &PlayState_class, AS3_NN(FlxSave *, self->gameSave)->data, "boxPositions", any_obj(NULL));
	FlxText_set_text(self->topText, "Save erased");
	FlxSprite_set_alpha((FlxSprite *)self->topText, 1);
}

/* This just quits - state.destroy() is automatically called upon state changing */
void PlayState_onQuit(PlayState *self)
{
	AS3_SELF(self);
	FlxSave_close((FlxSave *)self->gameSave, 0, any_obj(NULL));
	FlxG_switchState((FlxState *)MenuState_new());
}

void PlayState_static_init(void)
{
}
