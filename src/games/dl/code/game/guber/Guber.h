#ifndef GUBER_GUBER_H
#define GUBER_GUBER_H

#include "types.h"
#include "GuberMoby.h"

struct MobyInstance;
struct Vehicle;

extern Guber *ObjectList[2][7];
extern void *ObjectMemory[7];
extern s16 ObjectIndexUsageCount[7][768];
extern s32 kObjectSizes[7];
extern s32 LocalHostId;

Guber *GetObject(u32 uid) __asm__("GetObject___dupe2");
u32 ReserveObject(s32 object_type, s32 creator_id) __asm__("ReserveObject");
Guber *CreateReservedObject(u32 uid, s32 master_id) __asm__("CreateReservedObject");
u32 GetUID(MobyInstance *moby) __asm__("GetUID");
Guber *GetObject(MobyInstance *moby) __asm__("GetObject___dupe3");
void SetMobyObjectPtrToMe(Guber *object, MobyInstance *moby) __asm__("SetMobyObjectPtrToMe");
u32 NewUniqueId(s32 object_type, s32 host_id, s32 instance_index) __asm__("NewUniqueId");
void NotifyChildSpawned(Guber *object, Guber *child) __asm__("NotifyChildSpawned");
s32 GetTeam(Guber *object) __asm__("GetTeam");
void InitInstance(Vehicle *vehicle) __asm__("InitInstance___dupe2");
void Update(Vehicle *vehicle) __asm__("Update___dupe107");

#endif
