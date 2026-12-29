#ifndef IGE_FRAMES_H
#define IGE_FRAMES_H

#include "../ige.h"
#include "../core/core.h"
#include "../Events/events.h"
#include "../memory/memory.h"
#include "../driver/ps2driver/ps2driver.h"
#include "../../fonts.h"
#include "../../vector.h"
#include "widget2d.h"

void PackQuadLTRB(vec2 *vPoints, float fL, float fT, float fR, float fB) __asm__("PackQuadLTRB");
void TranslatePoints(vec2 *vPoints, int iCount, float fTransX, float fTransY) __asm__("TranslatePoints");
void ScalePoints(vec2 *vPoints, int iCount, float fScaleX, float fScaleY) __asm__("ScalePoints");
void RotatePoints(vec2 *vPoints, int iCount, float fRot) __asm__("RotatePoints");

struct iFrameLayoutManagerVtable : iObjectVtable { // vtable[0..7]
	/* 0x18 */ void (*Update)(iFrameLayoutManager *manager, BoundingRectangle &rect, IgeSmartPtr<iFrame> *frames);
	/* 0x1c */ void (*ManageEvent)(iFrameLayoutManager *manager, Event &event);
};

struct iFrameLayoutManager : iObject { // 0xc
};

struct WidgetTextAreaDataScrollModeView { // byte view of WidgetTextAreaData.auto_scroll_state
	char pad[0x51];
	/* 0x51 */ unsigned char auto_scroll_state;
};

struct DataSourceVtableView : DataSourceVtable { // vtable[0..6]
	/* 0x18 */ int (*GetFrame)(DataSource *source);
};

struct WidgetRectangleFadeView { // unsigned byte view of WidgetRectangle fade fields
	unsigned char pad[0x54];
	/* 0x54 */ unsigned char m_total_fade_frames;
	/* 0x55 */ unsigned char m_fade_frame;
	/* 0x56 */ unsigned char m_renderstate;
};

extern iFrameVtable __vt_6iFrame;

static inline iFrameVtable *iFrame_GetVtable(iFrame *frame)
{
	return (iFrameVtable *)frame->__vtable;
}

static inline iFrame *iFrame_SafeDownCast(iObject *object)
{
	if (object != 0 && object->__vtable->IsATypeOf(object, iFrame_id) != 0) {
		return (iFrame *)object;
	}
	return 0;
}

static inline iFrame *iFrame_FromHandle(HANDLE_ID handleId)
{
	Engine *engine = Engine_GetInstance();

	return iFrame_SafeDownCast(GetObject(Engine_GetCurrentCanvas(engine), handleId));
}

static inline void iFrame_ReleasePtr(IgeSmartPtr<iFrame> *ptr)
{
	if (ptr->m_p) {
		DecreaseAsReferenced(ptr->m_p);
	}
	ptr->m_p = 0;
}

static inline void iFrame_AssignPtr(IgeSmartPtr<iFrame> *ptr, iFrame *p)
{
	if (ptr->m_p != 0) {
		DecreaseAsReferenced(ptr->m_p);
	}
	ptr->m_p = p;
	if (p != 0) {
		CountAsReferenced(p);
	}
}

static inline unsigned char iFrame_IsATypeOfInline(iFrame *frame, unsigned int typeId)
{
	if (iFrame_id == typeId) {
		return 1;
	}
	return IsATypeOf_iObject(frame, typeId);
}

void ClampValue_float(float *result, float lower, float upper) __asm__("ClampValue_float_");

// frames/Frame.cpp
iFrame *iFrame_iFrame(iFrame *frame) __asm__("iFrame");
bool iFrame_CopyFrom(iFrame *frame, iObject *from) __asm__("CopyFrom___dupe3");
void iFrame_SetAlignmentFlag(iFrame *frame, unsigned int x_align, unsigned int y_align) __asm__("SetAlignmentFlag");
bool iFrame_ManageActionEvents(iFrame *frame, Event *r) __asm__("ManageActionEvents");
bool iFrame_ManageEvent(iFrame *frame, Event *r) __asm__("ManageEvent");
void iFrame_RenderFrame(iFrame *frame, BoundingRectangle *rGivenArea, IGE_MTX3 *matrix, float fAlpha) __asm__("RenderFrame");
void iFrame_RenderDebugRectangle(iFrame *frame, BoundingRectangle *rGivenArea) __asm__("RenderDebugRectangle");
void iFrame_GetBoundingRectangle(iFrame *frame, BoundingRectangle *rcParent, BoundingRectangle *rcOut, bool bAlign) __asm__("GetBoundingRectangle___dupe2");
void iFrame_Destroy(iFrame *frame, int flags) __asm__("_iFrame");
bool iFrame_IsATypeOf(iFrame *frame, unsigned int typeId) __asm__("IsATypeOf___dupe3");
unsigned int iFrame_GetId(iFrame *frame) __asm__("GetId___dupe2");

// frames/FrameContainer.cpp
iFrame *FrameContainer_GetChild(FrameContainer *container, int index) __asm__("GetChild");
int FrameContainer_GetNumberChildren(FrameContainer *container) __asm__("GetNumberChildren");
bool FrameContainer_CopyFrom(FrameContainer *container, iObject *from) __asm__("CopyFrom___dupe4");
bool FrameContainer_ManageActionEvents(FrameContainer *container, Event *r) __asm__("ManageActionEvents___dupe2");
bool FrameContainer_ManageEvent(FrameContainer *container, Event *r) __asm__("ManageEvent___dupe2");
bool FrameContainer_AddFrame(FrameContainer *container, HANDLE_ID handleId) __asm__("AddFrame");
void FrameContainer_RemoveAllFrames(FrameContainer *container) __asm__("RemoveAllFrames");
bool FrameContainer_AddFrameToContainerAfter(FrameContainer *container, HANDLE_ID frame_to_add, HANDLE_ID id_after) __asm__("AddFrameToContainerAfter___dupe2");
bool FrameContainer_RemoveFrameFromContainer(FrameContainer *container, HANDLE_ID frame_to_remove) __asm__("RemoveFrameFromContainer___dupe2");
bool FrameContainer_RemoveFrameAt(FrameContainer *container, int pos) __asm__("RemoveFrameAt");
bool FrameContainer_InsertFrameAt(FrameContainer *container, HANDLE_ID handle_id, int pos) __asm__("InsertFrameAt");
FrameContainer *FrameContainer_FrameContainer(FrameContainer *container) __asm__("FrameContainer");
void FrameContainer_Destroy(FrameContainer *container, int flags) __asm__("_FrameContainer");
void FrameContainer_SetFrameContainerControlFlags(FrameContainer *container, unsigned int flags, bool value) __asm__("SetFrameContainerControlFlags___dupe2");
bool FrameContainer_GetFrameContainerControlFlag(FrameContainer *container, unsigned int flags) __asm__("GetFrameContainerControlFlag");
void FrameContainer_SetBoundingRectangle(FrameContainer *container, float left, float right, float top, float bottom) __asm__("SetBoundingRectangle");
void FrameContainer_Render(FrameContainer *container, BoundingRectangle *rcParent, IGE_MTX3 *matrix, float fAlpha) __asm__("Render___dupe2");
bool FrameContainer_Update(FrameContainer *container, BoundingRectangle *rGivenRectangle) __asm__("Update___dupe102");
unsigned int FrameContainer_GetId(FrameContainer *container) __asm__("GetId___dupe3");
int FrameContainer_IsATypeOf(FrameContainer *container, unsigned int typeId) __asm__("IsATypeOf___dupe4");
void FastMemCopy___dupe2(void *destination, void *source, int size) __asm__("FastMemCopy___dupe2");

// frames/WidgetText.cpp
WidgetText *WidgetText_WidgetText(WidgetText *widget) __asm__("WidgetText");
bool WidgetText_CopyFrom(WidgetText *widget, iObject *from) __asm__("CopyFrom___dupe7");
unsigned int WidgetText_GetId(WidgetText *widget) __asm__("GetId___dupe6");
void SetWidgetTextControlFlags(WidgetText *widget, unsigned char flags, bool value) __asm__("SetWidgetTextControlFlags");
bool GetWidgetTextControlFlags(WidgetText *widget, unsigned char flags) __asm__("GetWidgetTextControlFlags");
bool WidgetText_ManageActionEvents(WidgetText *widget, Event *r) __asm__("ManageActionEvents___dupe4");
void WidgetText_Render(WidgetText *widget, BoundingRectangle *rcParent, IGE_MTX3 *matrix, float fAlpha) __asm__("Render___dupe5");
void WidgetText_GetBoundingRectangle(WidgetText *widget, BoundingRectangle *rcParent, BoundingRectangle *rcOut, bool bAlign) __asm__("FUN_0050e7e0");
bool WidgetText_Update(WidgetText *widget, BoundingRectangle *r) __asm__("func_0050E9E8");
int WidgetText_IsATypeOf(WidgetText *widget, unsigned int typeId) __asm__("IsATypeOf6");
void WidgetText_Destroy(WidgetText *widget, int flags) __asm__("FUN_0050ea48");
unsigned int WidgetTextArea_GetId(WidgetTextArea *widget) __asm__("func_0050EA78");
bool FontGetClampScale(void) __asm__("FontGetClampScale");
void FontClampScale(int clamp_scale) __asm__("FontClampScale");
void EnableFontColors(void) __asm__("EnableFontColors");
void DisableFontColors(void) __asm__("DisableFontColors");
void FontPrint(float x, float y, float scale_x, float scale_y, unsigned long rgba, char *s, int length, int alignment, int enable_drop_shadow, unsigned long drop_shadow_color, float drop_shadow_x_offset, float drop_shadow_y_offset) __asm__("FontPrint");
int FontLenScaled(const char *s, int len, float scale) __asm__("FontLenScaled");
void FontPrintWindow(FontWindow *window, unsigned long rgba, char *s, int length, float scale_x, float scale_y, unsigned long drop_shadow_rgba) __asm__("FontPrintWindow");
void FontPrintWindowScaledGenericList(FontWindow *window, unsigned long rgba, char **ps, int sCnt, unsigned long tex0, void *font_table, short selectedIdx, unsigned long selectedRgba, int &selectedLineX, int &selectedLineY, float user_font_scale) __asm__("FontPrintWindowScaledGenericList");
int GetIconFrame(int icon, int frame) __asm__("GetIconFrame");

// frames/WidgetTextArea.cpp
WidgetTextArea *WidgetTextArea_WidgetTextArea(WidgetTextArea *widget) __asm__("WidgetTextArea");
bool WidgetTextArea_CopyFrom(WidgetTextArea *widget, iObject *from) __asm__("CopyFrom___dupe8");
void WidgetTextArea_Destroy(WidgetTextArea *widget, unsigned int flags) __asm__("_WidgetTextArea");
void WidgetTextArea_ResetScrollState(WidgetTextArea *widget) __asm__("ResetScrollState");
void WidgetTextArea_SetText(WidgetTextArea *widget, char *p) __asm__("SetText___dupe2");
void WidgetTextArea_SetTextScale(WidgetTextArea *widget, float textScale) __asm__("SetTextScale___dupe2");
void WidgetTextArea_SetListText(WidgetTextArea *widget, char **p, short cnt, short selectedIdx, unsigned int selectedClr) __asm__("SetListText");
void WidgetTextArea_SetLineSpacing(WidgetTextArea *widget, float t) __asm__("SetLineSpacing");
bool WidgetTextArea_GetLineSpacing(WidgetTextArea *widget, float *t) __asm__("GetLineSpacing");
bool WidgetTextArea_GetSelectedLinePosition(WidgetTextArea *widget, float *x, float *y) __asm__("GetSelectedLinePosition");
void WidgetTextArea_SetTextScroll(WidgetTextArea *widget, float x, float y, bool wait_initially) __asm__("SetTextScroll");
void WidgetTextArea_SetTextScrollSpeed(WidgetTextArea *widget, float x) __asm__("SetTextScrollSpeed");
void WidgetTextArea_SetTextScrollFirstDelay(WidgetTextArea *widget, int frames) __asm__("SetTextScrollFirstDelay");
void WidgetTextArea_SetTextScrollRepeatDelay(WidgetTextArea *widget, int frames) __asm__("SetTextScrollRepeatDelay");
void WidgetTextArea_SetWidgetTextAreaControlFlags(WidgetTextArea *widget, unsigned int iFlags, bool bState) __asm__("SetWidgetTextAreaControlFlags___dupe2");
bool WidgetTextArea_GetWidgetTextAreaControlFlag(WidgetTextArea *widget, unsigned int flags) __asm__("GetWidgetTextAreaControlFlag");
bool WidgetTextArea_SetWidgetTextAreaAlignment(WidgetTextArea *widget, int x_align, int y_align) __asm__("SetWidgetTextAreaAlignment___dupe2");
void WidgetTextArea_SetFont(WidgetTextArea *widget, int font) __asm__("SetFont");
void WidgetTextArea_GetTextSizes(WidgetTextArea *widget, float *fW, float *fH) __asm__("GetTextSizes___dupe2");
void WidgetTextArea_UpdateTextSizes(WidgetTextArea *widget) __asm__("FUN_0050f080");
void WidgetTextArea_UpdateScrolling(WidgetTextArea *widget, float *fLoc, float fWindowSize, float fItemSize) __asm__("UpdateScrolling");
void WidgetTextArea_Render(WidgetTextArea *widget, BoundingRectangle *rcParent, IGE_MTX3 *matrix, float fAlpha) __asm__("Render___dupe6");
bool WidgetTextArea_Update(WidgetTextArea *widget, BoundingRectangle *r) __asm__("Update___dupe105");
int WidgetTextArea_IsATypeOf(WidgetTextArea *widget, unsigned int typeId) __asm__("IsATypeOf___dupe7");
void FontSet(int) __asm__("FontSet");

// frames/Widget3d.cpp
Widget3d_2D *Widget3d_2D_Widget3d_2D(Widget3d_2D *widget) __asm__("Widget3d_2D");
int Widget3d_2D_IsATypeOf(Widget3d_2D *widget, unsigned int typeId) __asm__("IsATypeOf___dupe8");
unsigned int Widget3d_2D_GetId(Widget3d_2D *widget) __asm__("GetId___dupe7");
void Widget3d_2D_Render(Widget3d_2D *widget, BoundingRectangle *rGivenRectangle, IGE_MTX3 *matrix, float fAlpha) __asm__("Render___dupe7");
void Widget3d_2D_GetBoundingRectangle(Widget3d_2D *widget, BoundingRectangle *rcParent, BoundingRectangle *rcOut) __asm__("GetBoundingRectangle___dupe3");
void GetWidget2DScreenSize(Widget2D *pwidget, float scale_x, float scale_y, float theta_radians, float &size_x, float &size_y, float t_frame) __asm__("GetWidget2DScreenSize");
bool Widget3d_2D_Update(Widget3d_2D *widget, BoundingRectangle *r) __asm__("Update___dupe106");
bool Widget3d_2D_CopyFrom(Widget3d_2D *widget, iObject *from) __asm__("CopyFrom___dupe9");
void Widget3d_2D_Destroy(Widget3d_2D *widget, int flags) __asm__("_Widget3d_2D");
float FastWrapRot(int frame_cnt, float t) __asm__("FastWrapRot");
void DrawWidget2D(Widget2D *pwidget, int scr_x, int scr_y, float scale_x, float scale_y, float theta_radians, unsigned int rgba, float t_frame) __asm__("DrawWidget2D");

// frames/WidgetHollowRectangle.cpp
WidgetHollowRectangle *WidgetHollowRectangle_WidgetHollowRectangle(WidgetHollowRectangle *widget) __asm__("WidgetHollowRectangle");
bool WidgetHollowRectangle_CopyFrom(WidgetHollowRectangle *widget, iObject *from) __asm__("CopyFrom___dupe5");
int WidgetHollowRectangle_IsATypeOf(WidgetHollowRectangle *widget, unsigned int typeId) __asm__("IsATypeOf___dupe5");
unsigned int WidgetHollowRectangle_GetId(WidgetHollowRectangle *widget) __asm__("GetId___dupe4");
void WidgetHollowRectangle_Render(WidgetHollowRectangle *widget, BoundingRectangle *rGivenRectangle, IGE_MTX3 *matrix, float fAlpha) __asm__("Render___dupe3");
bool WidgetHollowRectangle_Update(WidgetHollowRectangle *widget, BoundingRectangle *r) __asm__("Update___dupe103");
void WidgetHollowRectangle_Destroy(WidgetHollowRectangle *widget, int flags) __asm__("_WidgetHollowRectangle");
void ClampValue_float(float *result, float lower, float upper) __asm__("ClampValue_float_");
void DrawScreenGQuad2(int x0, int y0, int x1, int y1, int z, int *rgbas) __asm__("DrawScreenGQuad___dupe2");

// frames/WidgetRectangle.cpp
WidgetRectangle *WidgetRectangle_WidgetRectangle(WidgetRectangle *widget) __asm__("WidgetRectangle");
bool WidgetRectangle_CopyFrom(WidgetRectangle *widget, iObject *from) __asm__("CopyFrom___dupe6");
void WidgetRectangle_SetTexture(WidgetRectangle *widget, int value) __asm__("SetTexture___dupe2");
bool WidgetRectangle_ManageActionEvents(WidgetRectangle *widget, Event *r) __asm__("ManageActionEvents___dupe3");
int WidgetRectangle_IsATypeOf(WidgetRectangle *widget, unsigned int typeId) __asm__("IsATypeOf___dupe6");
unsigned int WidgetRectangle_GetId(WidgetRectangle *widget) __asm__("GetId___dupe5");
void WidgetRectangle_SetDataSource(WidgetRectangle *widget, DataSource &r) __asm__("SetDataSource___dupe2");
void WidgetRectangle_SetVertexColors(WidgetRectangle *widget, unsigned int topleft, unsigned int topright, unsigned int botleft, unsigned int botright) __asm__("SetVertexColors___dupe2");
void WidgetRectangle_Render(WidgetRectangle *widget, BoundingRectangle *rcParent, IGE_MTX3 *matrix, float fAlpha) __asm__("Render___dupe4");
bool WidgetRectangle_Update(WidgetRectangle *widget, BoundingRectangle *r) __asm__("Update___dupe104");
void WidgetRectangle_Destroy(WidgetRectangle *widget, int flags) __asm__("_WidgetRectangle");

#endif
