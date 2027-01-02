#include "common.h"
#include "game_section.h"
#include "deserializers.h"
#include "../core/core.h"
#include "../facadeapi/facadeApi.h"
#include "../frames/frames.h"

int strncmp(const char *s1, const char *s2, unsigned int n) __asm__("strncmp");

GAME_SECTION(IGE_GetVisitibility) bool IGE_GetVisibility(unsigned int *pData, unsigned int which_key)
{
	return (pData[which_key & 0xFFFFFFF8] & (1 << (which_key & 7))) != 0;
}

GAME_SECTION(IGE_GetInt) int IGE_GetInt(char *p)
{
	return *(int *)p;
}

GAME_SECTION(IGE_GetUInt) unsigned int IGE_GetUInt(char *p)
{
	return *(unsigned int *)p;
}

GAME_SECTION(IGE_GetFloat) float IGE_GetFloat(char *p)
{
	return *(float *)p;
}

GAME_SECTION(IGE_GetChar) unsigned char IGE_GetChar(char *p)
{
	return *(unsigned char *)p;
}

GAME_SECTION(IGE_GetUShort) unsigned short IGE_GetUShort(char *p)
{
	return *(unsigned short *)p;
}

GAME_SECTION(IGE_GetFps) unsigned int IGE_GetFps(unsigned int control_flag)
{
	return (control_flag >> 2) & 0x3F;
}

GAME_SECTION(WalkLiteral) char *WalkLiteral(char *p, unsigned int safety_cap)
{
	unsigned int i = 0;
	char *c;

	if (safety_cap != 0) {
	loop:
		c = p + i;
		i++;
		if (*(unsigned char *)c == 0) {
			return AlignNextLoc(c + 1, 4);
		}
		if (i < safety_cap) {
			goto loop;
		}
	}
	return 0;
}

GAME_SECTION(FetchControlBlock) void FetchControlBlock(char *p, unsigned int &type, unsigned int &number)
{
	unsigned int block = IGE_GetUInt(p);
	type = block >> 0x10;
	number = block & 0xFFFF;
}

GAME_SECTION(DeserializeFrameContainer) char *DeserializeFrameContainer(void *pData, bool set_in_layer, HANDLE_ID base_id, HANDLE_ID parent_or_layer_id, unsigned int control_flags, bool add_to_parent)
{
	char *p = (char *)pData;
	unsigned int flags;
	HANDLE_ID container_id;
	float x, y, width, height;
	int anim_id;
	bool visible;
	int bit;

	if (control_flags & 1) {
		p = WalkLiteral(p, 0x1000);
		p = WalkLiteral(p, 0x1000);
	}
	flags = IGE_GetUInt(p);
	p += 4;
	container_id = IGE_GetUInt(p) + base_id;
	p += 4;
	x = IGE_GetFloat(p);
	p += 4;
	y = IGE_GetFloat(p);
	p += 4;
	width = IGE_GetFloat(p);
	p += 4;
	height = IGE_GetFloat(p);
	p += 4;
	anim_id = IGE_GetInt(p);
	p += 4;
	visible = IGE_GetUInt(p) != 0;
	p += 4;
	CreateFrameContainer(container_id);
	SetAnimationId(container_id, anim_id);
	for (bit = 0; bit < 8; ++bit) {
		unsigned int flag = 1u << bit;
		SetControlFlags(container_id, flag, flags & flag);
	}
	SetVisibility(container_id, visible);
	if (add_to_parent) {
		if (set_in_layer) {
			SetCanvasLayer(parent_or_layer_id, container_id);
		} else {
			AddFrameToContainer(parent_or_layer_id, container_id);
		}
	}
	SetPosition(container_id, x, y);
	SetScale(container_id, width, height);
	p = DeserializeHierarchy(p, 0, 0, base_id, container_id, control_flags, 1);
	p = DeserializeEventStream(p, base_id, container_id, control_flags);
	if (!set_in_layer) {
		p = WalkLiteral(p, 0x1000);
	}
	return p;
}

GAME_SECTION(ValidateIgeBinaryData) void *ValidateIgeBinaryData(void *pData, unsigned int &control_flags)
{
	char *result = 0;
	control_flags = 0;
	if (ExtractVersion(pData) == 0x40502) {
		Engine *engine;
		control_flags = IGE_GetUInt((char *)pData + 0x10);
		result = (char *)pData + 0x14;
		if (Engine_m_instance.mp_data)
			engine = &Engine_m_instance;
		else
			engine = Engine_InitInstance();
		SetFps(engine, IGE_GetFps(control_flags));
	}
	return result;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_005027D0,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

GAME_SECTION(FindAnimationTOC) void *FindAnimationTOC(void *pIgeBank)
{
	unsigned int control_flags;
	char *p;
	unsigned int number_screens;
	unsigned int offset;

	p = (char *)ValidateIgeBinaryData(pIgeBank, control_flags);
	if (p != 0) {
		number_screens = IGE_GetUInt(p);
		p += 4;
		offset = IGE_GetUInt(p + (number_screens << 2));
		if (offset == 0) {
			return 0;
		}
		p = (char *)(offset + (unsigned int)pIgeBank);
	}
	return p;
}

GAME_SECTION(FindAnimationGroup) char *FindAnimationGroup(void *pIgeBank, int which_group)
{
	char *p;
	int number_groups;

	p = (char *)FindAnimationTOC(pIgeBank);
	if (p != 0) {
		number_groups = IGE_GetInt(p);
		p += 4;
		if (which_group < number_groups && which_group >= 0) {
			p = (char *)(IGE_GetUInt(p + (which_group << 2)) + (unsigned int)pIgeBank);
		} else {
			p = 0;
		}
	}
	return p;
}

GAME_SECTION(FindScreenParentContainer) void *FindScreenParentContainer(void *pIgeBank, unsigned int which_screen, unsigned int &control_flags, HANDLE_ID &relative_id)
{
	char *pCursor;
	unsigned int number_screens;

	pCursor = (char *)ValidateIgeBinaryData(pIgeBank, control_flags);
	if (pCursor != 0) {
		number_screens = IGE_GetUInt(pCursor);
		pCursor += 4;
		if (which_screen < number_screens) {
			pCursor = (char *)pIgeBank + IGE_GetUInt(pCursor + (which_screen << 2));
		}
	}
	return pCursor;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00502930,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

GAME_SECTION(CreateScreen) bool CreateScreen(void *pIgeBank, int layer, int which_screen, bool vis, bool focus, HANDLE_ID base_id)
{
	unsigned int control_flags;
	HANDLE_ID relative_id;
	bool result;
	void *p;

	control_flags = 0;
	relative_id = 0;
	result = 1;
	p = FindScreenParentContainer(pIgeBank, which_screen, control_flags, relative_id);
	if (p != 0) {
		int created = DeserializeHierarchy(p, 1, 1, base_id, layer, control_flags, 0) != 0;
		int shown = SetVisibility(base_id, 1) != 0;
		result = created & shown;
	}
	return result;
}

GAME_SECTION(ExtractVersion) unsigned int ExtractVersion(void *pData)
{
	unsigned char *text = (unsigned char *)pData;
	unsigned int version = 0;
	int shift = 5;
	int i;
	if (strncmp(IGE_headerMagic, (char *)text, 7) == 0) {
		text += 7;
		for (i = 0; i < 9; i++) {
			unsigned char digit;
			if (shift < 0)
				break;
			if (text[i] == '.')
				continue;
			digit = text[i] - '0';
			if (digit < 10) {
				version |= (unsigned int)digit << (shift * 4);
				shift--;
			} else {
				version = 0;
				break;
			}
		}
	}
	return version;
}

GAME_SECTION(DeserializeWidget3d) char *DeserializeWidget3d(void *pData, HANDLE_ID base_id, HANDLE_ID parent_id, unsigned int control_flags)
{
	int aligned;
	char *pCursor;
	unsigned int frame_control_flags;
	HANDLE_ID widget_id;
	float x, y, w, h;
	int associatedAnimGroupId;
	bool visible;
	unsigned int color;
	unsigned char bits;
	unsigned short vert_count;
	unsigned short poly_count;
	unsigned char keyframe_number;
	unsigned short vertex_words;
	int pitch;
	int pitch2;
	int i;
	int padding;

	aligned = control_flags & 1;
	pCursor = (char *)pData;
	if (aligned != 0) {
		pCursor = WalkLiteral(WalkLiteral(pCursor, 0x1000), 0x1000);
	}
	frame_control_flags = IGE_GetUInt(pCursor);
	pCursor += 4;
	widget_id = IGE_GetUInt(pCursor) + base_id;
	pCursor += 4;
	x = IGE_GetFloat(pCursor);
	pCursor += 4;
	y = IGE_GetFloat(pCursor);
	pCursor += 4;
	w = IGE_GetFloat(pCursor);
	pCursor += 4;
	h = IGE_GetFloat(pCursor);
	pCursor += 4;
	associatedAnimGroupId = IGE_GetInt(pCursor);
	pCursor += 4;
	visible = IGE_GetUInt(pCursor) != 0;
	pCursor += 4;
	color = IGE_GetUInt(pCursor);
	pCursor += 4;
	CreateWidget3d_2D(widget_id, 0, color, x, y, w, h, 0.0f);
	SetAnimationId(widget_id, associatedAnimGroupId);
	SetAlignmentFlags(widget_id, 3, 3);
	SetDataSource(widget_id, pCursor, 0);
	for (i = 0; i < 8; i++) {
		SetControlFlags(widget_id, 1U << i, frame_control_flags & (1U << i));
	}
	SetVisibility(widget_id, visible);
	bits = IGE_GetChar(pCursor + 0x15);
	if (((bits >> 1) & 1) == 0) {
		pCursor[0x15] = bits | 2;
		*(unsigned int *)pCursor = (unsigned int)pCursor + IGE_GetUInt(pCursor);
		pCursor += 4;
		*(unsigned int *)pCursor = (unsigned int)pCursor + IGE_GetUInt(pCursor);
		pCursor += 4;
		*(unsigned int *)pCursor = (unsigned int)pCursor + IGE_GetUInt(pCursor);
		pCursor += 4;
		*(unsigned int *)pCursor = (unsigned int)pCursor + IGE_GetUInt(pCursor);
		pCursor += 4;
	} else {
		pCursor += 16;
	}
	vert_count = IGE_GetUShort(pCursor);
	pCursor += 2;
	poly_count = IGE_GetUShort(pCursor);
	pCursor += 2;
	keyframe_number = IGE_GetChar(pCursor);
	pCursor += 2;
	vertex_words = IGE_GetUShort(pCursor);
	pCursor += 10;
	switch (keyframe_number) {
	case 0:
		pitch = vertex_words * 4;
		pCursor += vert_count * pitch + poly_count * 4;
		break;
	case 1:
		pitch2 = vertex_words * 4;
		pCursor += vert_count * pitch2 + poly_count * 2;
		for (padding = 0; padding < (poly_count * 2) % 4; padding++) {
			pCursor++;
		}
		break;
	}
	pCursor = DeserializeEventStream(pCursor, base_id, widget_id, control_flags);
	if (aligned != 0) {
		pCursor = WalkLiteral(pCursor, 0x1000);
	}
	AddFrameToContainer(parent_id, widget_id);
	return pCursor;
}

GAME_SECTION(DeserializeWidgetTextArea) char *DeserializeWidgetTextArea(void *pData, HANDLE_ID base_id, HANDLE_ID parent_id, unsigned int control_flags)
{
	int aligned;
	char *pCursor;
	unsigned int frame_control_flags;
	HANDLE_ID widget_id;
	float x, y, sx, sy;
	int associatedAnimGroupId;
	bool visible;
	unsigned int color;
	char *pText;
	int i;

	aligned = control_flags & 1;
	pCursor = (char *)pData;
	if (aligned != 0) {
		pCursor = WalkLiteral(WalkLiteral(pCursor, 0x1000), 0x1000);
	}
	frame_control_flags = IGE_GetUInt(pCursor);
	pCursor += 4;
	widget_id = IGE_GetUInt(pCursor) + base_id;
	pCursor += 4;
	x = IGE_GetFloat(pCursor);
	pCursor += 4;
	y = IGE_GetFloat(pCursor);
	pCursor += 4;
	sx = IGE_GetFloat(pCursor);
	pCursor += 4;
	sy = IGE_GetFloat(pCursor);
	pCursor += 4;
	associatedAnimGroupId = IGE_GetInt(pCursor);
	pCursor += 4;
	visible = IGE_GetUInt(pCursor) != 0;
	pCursor += 4;
	color = IGE_GetUInt(pCursor);
	pCursor += 4;
	pText = pCursor;
	pCursor = WalkLiteral(pCursor, 0x20);
	CreateWidgetTextArea(widget_id, pText, color, x, y, sx, sy, 1.0f);
	SetAnimationId(widget_id, associatedAnimGroupId);
	for (i = 0; i < 32; i++) {
		SetControlFlags(widget_id, 1U << i, frame_control_flags & (1U << i));
	}
	SetVisibility(widget_id, visible);
	SetAlignmentFlags(widget_id, 3, 3);
	SetWidgetTextAreaAlignment(widget_id, (eX_WINDOWTEXT_ALIGNMENT)0, (eY_WINDOWTEXT_ALIGNMENT)0);
	SetDropShadow(widget_id, 1);
	pCursor = DeserializeEventStream(pCursor, base_id, widget_id, control_flags);
	if (aligned != 0) {
		pCursor = WalkLiteral(pCursor, 0x1000);
	}
	AddFrameToContainer(parent_id, widget_id);
	return pCursor;
}

GAME_SECTION(DeserializeWidgetRectangle) char *DeserializeWidgetRectangle(void *pData, HANDLE_ID base_id, HANDLE_ID parent_id, unsigned int control_flags)
{
	int aligned;
	char *p;
	int anim_id;
	HANDLE_ID widget_id;
	int bit;
	bool visible;
	unsigned int flags;
	int color;
	float pos_x;
	float pos_y;
	float scale_x;
	float scale_y;

	aligned = control_flags & 1;
	p = (char *)pData;
	if (aligned != 0) {
		p = WalkLiteral(WalkLiteral(p, 0x1000), 0x1000);
	}
	flags = IGE_GetUInt(p);
	p += 4;
	widget_id = IGE_GetUInt(p) + base_id;
	p += 4;
	pos_x = IGE_GetFloat(p);
	p += 4;
	pos_y = IGE_GetFloat(p);
	p += 4;
	scale_x = IGE_GetFloat(p);
	p += 4;
	scale_y = IGE_GetFloat(p);
	p += 4;
	anim_id = IGE_GetInt(p);
	p += 4;
	visible = IGE_GetUInt(p) != 0;
	p += 4;
	color = IGE_GetUInt(p);
	p += 4;
	CreateWidgetRectangle(widget_id, color, pos_x, pos_y, scale_x, scale_y, 0);
	SetAnimationId(widget_id, anim_id);
	for (bit = 0; bit < 8; bit++) {
		SetControlFlags(widget_id, 1U << bit, flags & (1U << bit));
	}
	SetVisibility(widget_id, visible);
	SetAlignmentFlags(widget_id, 3, 3);
	p = DeserializeEventStream(p, base_id, widget_id, control_flags);
	if (aligned != 0) {
		p = WalkLiteral(p, 0x1000);
	}
	AddFrameToContainer(parent_id, widget_id);
	return p;
}

GAME_SECTION(DeserializeWidgetText) char *DeserializeWidgetText(void *pData, HANDLE_ID base_id, HANDLE_ID parent_id, unsigned int control_flags)
{
	int aligned = control_flags & 1;
	unsigned int flags;
	HANDLE_ID widget_id;
	float pos_x, pos_y, scale_x, scale_y;
	int anim_id;
	bool visible;
	int color;
	int bit;
	char *text;
	char *p = (char *)pData;

	if (aligned) {
		p = WalkLiteral(WalkLiteral(p, 0x1000), 0x1000);
	}
	flags = IGE_GetUInt(p);
	p += 4;
	widget_id = IGE_GetUInt(p) + base_id;
	p += 4;
	pos_x = IGE_GetFloat(p);
	p += 4;
	pos_y = IGE_GetFloat(p);
	p += 8;
	scale_x = IGE_GetFloat(p);
	p += 4;
	scale_y = IGE_GetFloat(p);
	p += 4;
	anim_id = IGE_GetInt(p);
	p += 4;
	visible = IGE_GetUInt(p) != 0;
	p += 4;
	color = IGE_GetUInt(p);
	p += 4;
	text = p;
	p = WalkLiteral(p, 0x20);
	CreateWidgetText(widget_id, text, color, pos_x, pos_y, scale_x, scale_y);
	SetAnimationId(widget_id, anim_id);
	for (bit = 0; bit < 32; bit++) {
		SetControlFlags(widget_id, 1U << bit, flags & (1U << bit));
	}
	SetVisibility(widget_id, visible);
	SetDropShadow(widget_id, 1);
	p = DeserializeEventStream(p, base_id, widget_id, control_flags);
	if (aligned) {
		p = WalkLiteral(p, 0x1000);
	}
	AddFrameToContainer(parent_id, widget_id);
	return p;
}

GAME_SECTION(DeserializeEventStream) char *DeserializeEventStream(void *pData, HANDLE_ID base_id, HANDLE_ID widget_id, unsigned int control_flags)
{
	char *p = (char *)pData;
	unsigned int type;
	unsigned int number;
	unsigned int event_type;
	unsigned int number_events;
	unsigned int action_type;
	unsigned int number_actions;
	int aligned;
	EventResponseTOC *toc;
	unsigned int i;
	unsigned int j;
	unsigned int k;
	unsigned int n;
	EventArray *events;
	Event event;
	Engine *engine;
	EngineData *data;
	Canvas *canvas;
	iObject *object;
	iFrame *frame;

	aligned = control_flags & 1;
	type = 0;
	number = 0;
	FetchControlBlock(p, type, number);
	if (type != 9)
		return p;
	p += 4;
	if (aligned)
		p = WalkLiteral(p, 0x1000);
	toc = 0;
	if (number != 0)
		toc = AllocateEventBlock_EventResponseTOC();
	for (i = 0; i < number; i++) {
		events = AllocateEventBlock_EventArray();
		toc->m_array[i] = events;
		event_type = 0;
		number_events = 0;
		FetchControlBlock(p, event_type, number_events);
		p += 4;
		n = 0;
		for (j = 0; j < number_events; j++) {
			int kind;
			unsigned int value;
			if (aligned)
				p = WalkLiteral(p, 0x1000);
			p += 4;
			kind = IGE_GetUInt(p);
			p += 4;
			value = IGE_GetUInt(p);
			p += 4;
			Event_SetEventData(&event, 0, kind, 0, value);
			events->m_events[n] = event;
			if (aligned)
				p = WalkLiteral(p, 0x1000);
			n++;
		}
		action_type = 0;
		number_actions = 0;
		FetchControlBlock(p, action_type, number_actions);
		p += 4;
		for (k = 0; k < number_actions; k++) {
			int target;
			int kind;
			unsigned int value;
			if (aligned)
				p = WalkLiteral(p, 0x1000);
			target = IGE_GetUInt(p) + base_id;
			p += 4;
			kind = IGE_GetUInt(p);
			p += 4;
			value = IGE_GetUInt(p);
			p += 4;
			Event_SetEventData(&event, target, kind, 0, value);
			events->m_events[n] = event;
			if (aligned)
				p = WalkLiteral(p, 0x1000);
			n++;
		}
	}
	if (aligned)
		p = WalkLiteral(p, 0x1000);
	engine = &Engine_m_instance;
	data = engine->mp_data;
	if (data == 0)
		data = Engine_InitInstance()->mp_data;
	canvas = 0;
	if (data != 0)
		canvas = data->mp_Canvases[data->m_current_canvas];
	object = GetObject(canvas, widget_id);
	if (object != 0 && object->__vtable->IsATypeOf(object, iFrame_id))
		frame = (iFrame *)object;
	else
		frame = 0;
	if (toc != 0)
		frame->m_event_listen_toc = toc;
	return p;
}

GAME_SECTION(DeserializeHierarchy) char *DeserializeHierarchy(void *pData, bool first_call, bool set_in_layer, HANDLE_ID base_id, HANDLE_ID parent_id, unsigned int control_flags, bool add_to_parent)
{
	char *p = (char *)pData;
	unsigned int type;
	unsigned int number;
	unsigned int i;

	type = 0;
	number = 0;
	do {
		if (strncmp(IGE_hierarchyEndMagic, p, 7) == 0)
			break;
		if (strncmp(IGE_widgetPconEndMagic, p, 15) == 0)
			break;
		if (strncmp(IGE_widgetContEndMagic, p, 15) == 0)
			break;
		FetchControlBlock(p, type, number);
		if (type == 9)
			break;
		p += 4;
		if (type == 5 && first_call == 0)
			break;
		for (i = 0; i < number && p != 0; i++) {
			switch (type) {
			case 4:
			case 5:
				p = DeserializeFrameContainer(p, set_in_layer, base_id, parent_id, control_flags, add_to_parent);
				break;
			case 1:
				p = DeserializeWidgetText(p, base_id, parent_id, control_flags);
				break;
			case 2:
				p = DeserializeWidgetRectangle(p, base_id, parent_id, control_flags);
				break;
			case 3:
				p = DeserializeWidget3d(p, base_id, parent_id, control_flags);
				break;
			case 9:
				p = DeserializeEventStream(p - 4, base_id, parent_id, control_flags);
				break;
			case 10:
				p = DeserializeWidgetTextArea(p, base_id, parent_id, control_flags);
				break;
			default:
				p = 0;
				break;
			}
		}
	} while (p != 0);
	return p;
}

GAME_SECTION(SetAnimationId) bool SetAnimationId(HANDLE_ID widget_id, int anim_id)
{
	bool result;
	void *p_ige_ram;
	iFrame *pObject;
	char *anim_data;

	result = 0;
	p_ige_ram = GetIgeData(Engine_GetCurrentCanvas(Engine_GetInstance()));
	if (p_ige_ram != 0) {
		pObject = iFrame_FromHandle(widget_id);
		if (pObject != 0) {
			if (anim_id >= 0)
				anim_data = FindAnimationGroup(p_ige_ram, anim_id);
			else
				anim_data = 0;
			if (anim_data != 0 || anim_id == -1) {
				pObject->m_animation_id = anim_id;
				result = 1;
			}
		}
	}
	return result;
}

GAME_SECTION(AllocateEventBlock_EventResponseTOC_) EventResponseTOC *AllocateEventBlock_EventResponseTOC(void)
{
	iHeap *heap;
	EventResponseTOC *p;
	EventArray **q;
	int i;

	heap = GetHeap(Engine_GetInstance(), HEAP_EVENT_LIST);
	p = (EventResponseTOC *)heap->__vtable->Allocate(heap, 0xC0);
	if (p != 0) {
		p = (EventResponseTOC *)operator_new(0xC0, p);
		q = p->m_array + 47;
		for (i = 47; i >= 0; i--)
			*q-- = 0;
		return p;
	}
	return 0;
}

GAME_SECTION(AllocateEventBlock_EventArray_) EventArray *AllocateEventBlock_EventArray(void)
{
	iHeap *heap;
	void *p;
	EventArray *result;

	heap = GetHeap(Engine_GetInstance(), HEAP_EVENT_LIST);
	p = heap->__vtable->Allocate(heap, 0xC0);
	if (p == 0) {
		result = 0;
	} else {
		p = operator_new(0xC0, p);
		result = EventArray_EventArray((EventArray *)p);
	}
	return result;
}
