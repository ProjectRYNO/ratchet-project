#ifndef IGE_BEHAVIORS_H
#define IGE_BEHAVIORS_H

#include "../ige.h"
#include "../core/core.h"

struct iBehavior;

struct iBehaviorVtable : iObjectVtable { // vtable[0..7]
	/* 0x18 */ void (*SetCurrentTime)(iBehavior *behavior, float t);
	/* 0x1c */ bool (*ValidateExistance)(iBehavior *behavior);
};

template <class T>
struct ArrayList {
	/* 0x0 */ int m_size;
	/* 0x4 */ T m_data[1];
};

struct TimeLine {
	/* 0x00 */ int m_direction;
	/* 0x04 */ int m_mode;
	/* 0x08 */ unsigned char m_done;
	/* 0x0c */ void (*m_on_end)(int, int);
	/* 0x10 */ unsigned int m_time;
	/* 0x14 */ unsigned int m_duration;
	/* 0x18 */ ArrayList<int> m_ids;
};

extern iBehaviorVtable __vt_19KeyFramerBehavior2f;

// behaviors/iBehavior.cpp
bool iBehavior_ValidateExistance(iBehavior *behavior) __asm__("ValidateExistance");
void iBehavior_Destroy(iBehavior *behavior, int flags) __asm__("_iObject");

// behaviors/TimeLine.cpp
int *GetCell(ArrayList<int> *list, int cell) __asm__("GetCell");
void TimeLine_Update(TimeLine *timeline, unsigned int dt) __asm__("Update___dupe98");

// behaviors/KeyFramerBehavior2f.cpp
int IGE_GetInt(char *where) __asm__("IGE_GetInt");
char *FindAnimationGroup(void *dige_ram, int id) __asm__("FindAnimationGroup");
unsigned int KeyFramerBehavior2f_GetId(KeyFramerBehavior2f *behavior) __asm__("GetId");
char *KeyFramerBehavior2f_DeserializeDataPtrs(KeyFramerBehavior2f *behavior, char *where) __asm__("DeserializeDataPtrs");
void KeyFramerBehavior2f_SetCurrentFrame(KeyFramerBehavior2f *behavior, float frame) __asm__("SetCurrentFrame");
void KeyFramerBehavior2f_SetCurrentTime(KeyFramerBehavior2f *behavior, float t) __asm__("SetCurrentTime");
KeyFramerBehavior2f *KeyFramerBehavior2f_KeyFramerBehavior2f(KeyFramerBehavior2f *behavior, void *dige_ram,
	iFrame *pframe_to_mod) __asm__("KeyFramerBehavior2f");
bool KeyFramerBehavior2f_IsATypeOf(KeyFramerBehavior2f *behavior, unsigned int typeID) __asm__("IsATypeOf");
Widget3d_2D *SafeDownCast_Widget3d_2D(iObject *p) __asm__("SafeDownCast_Widget3d_2D_");
void KeyFramerBehavior2f_Destroy(KeyFramerBehavior2f *behavior, int flags) __asm__("_KeyFramerBehavior2f");
bool KeyFramerBehavior2f_CopyFrom(KeyFramerBehavior2f *behavior, iObject *p) __asm__("CopyFrom");

#endif
