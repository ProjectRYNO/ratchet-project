#include "common.h"
#include "game_section.h"
#include "core.h"

GAME_SECTION(iObject) iObject *iObject_iObject(iObject *object)
{
	object->refCount = 0;
	object->__vtable = &__vt_7iObject;
	return object;
}

GAME_SECTION(IsATypeOf___dupe2) bool IsATypeOf_iObject(iObject *object, unsigned int typeID)
{
	return typeID == 0;
}

GAME_SECTION(CountAsReferenced) unsigned int CountAsReferenced(iObject *object)
{
	return ++object->refCount;
}

GAME_SECTION(DecreaseAsReferenced) unsigned int DecreaseAsReferenced(iObject *object)
{
	unsigned int count = object->refCount;

	if (count != 0) {
		object->refCount = count - 1;
	}
	return object->refCount;
}

GAME_SECTION(CopyFrom___dupe2) bool CopyFrom_iObject(iObject *object, iObject *p)
{
	object->m_control_flags = p->m_control_flags;
	return 1;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_005015F0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\tsw $5, 0x0($2)\n"
	"\tnop\n");
