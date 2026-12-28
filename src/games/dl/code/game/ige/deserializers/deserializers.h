#ifndef IGE_DESERIALIZERS_H
#define IGE_DESERIALIZERS_H

#include "../ige.h"
#include "../Events/events.h"

// Stream markers that begin or split the binary banks.
extern char IGE_headerMagic[] __asm__("D_220B18");
extern char IGE_hierarchyEndMagic[] __asm__("D_220B20");
extern char IGE_widgetPconEndMagic[] __asm__("D_220B28");
extern char IGE_widgetContEndMagic[] __asm__("D_220B38");

// deserializers/deserializers.cpp
bool IGE_GetVisibility(unsigned int *pData, unsigned int which_key) __asm__("IGE_GetVisitibility");
int IGE_GetInt(char *p) __asm__("IGE_GetInt");
unsigned int IGE_GetUInt(char *p) __asm__("IGE_GetUInt");
float IGE_GetFloat(char *p) __asm__("IGE_GetFloat");
unsigned char IGE_GetChar(char *p) __asm__("IGE_GetChar");
unsigned short IGE_GetUShort(char *p) __asm__("IGE_GetUShort");
unsigned int IGE_GetFps(unsigned int control_flag) __asm__("IGE_GetFps");
char *WalkLiteral(char *p, unsigned int safety_cap) __asm__("WalkLiteral");
void FetchControlBlock(char *p, unsigned int &type, unsigned int &number) __asm__("FetchControlBlock");
char *DeserializeFrameContainer(void *pData, bool set_in_layer, HANDLE_ID base_id, HANDLE_ID parent_or_layer_id, unsigned int control_flags, bool add_to_parent) __asm__("DeserializeFrameContainer");
void *ValidateIgeBinaryData(void *pData, unsigned int &control_flags) __asm__("ValidateIgeBinaryData");
void *FindAnimationTOC(void *pIgeBank) __asm__("FindAnimationTOC");
char *FindAnimationGroup(void *pIgeBank, int which_group) __asm__("FindAnimationGroup");
void *FindScreenParentContainer(void *pIgeBank, unsigned int which_screen, unsigned int &control_flags, HANDLE_ID &relative_id) __asm__("FindScreenParentContainer");
bool CreateScreen(void *pIgeBank, int layer, int which_screen, bool vis, bool focus, HANDLE_ID base_id) __asm__("CreateScreen");
unsigned int ExtractVersion(void *pData) __asm__("ExtractVersion");
char *DeserializeWidget3d(void *pData, HANDLE_ID base_id, HANDLE_ID parent_id, unsigned int control_flags) __asm__("DeserializeWidget3d");
char *DeserializeWidgetTextArea(void *pData, HANDLE_ID base_id, HANDLE_ID parent_id, unsigned int control_flags) __asm__("DeserializeWidgetTextArea");
char *DeserializeWidgetRectangle(void *pData, HANDLE_ID base_id, HANDLE_ID parent_id, unsigned int control_flags) __asm__("DeserializeWidgetRectangle");
char *DeserializeWidgetText(void *pData, HANDLE_ID base_id, HANDLE_ID parent_id, unsigned int control_flags) __asm__("DeserializeWidgetText");
char *DeserializeEventStream(void *pData, HANDLE_ID base_id, HANDLE_ID widget_id, unsigned int control_flags) __asm__("DeserializeEventStream");
char *DeserializeHierarchy(void *pData, bool first_call, bool set_in_layer, HANDLE_ID base_id, HANDLE_ID parent_id, unsigned int control_flags, bool add_to_parent) __asm__("DeserializeHierarchy");
bool SetAnimationId(HANDLE_ID widget_id, int anim_id) __asm__("SetAnimationId");
EventResponseTOC *AllocateEventBlock_EventResponseTOC(void) __asm__("AllocateEventBlock_EventResponseTOC_");
EventArray *AllocateEventBlock_EventArray(void) __asm__("AllocateEventBlock_EventArray_");

#endif
