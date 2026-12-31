#include "common.h"
#include "game_section.h"
#include "ige/facadeapi/facadeApi.h"
#include "ige/core/core.h"
#include "ige/frames/frames.h"
#include "guber/GuberEvent.h"
#include "vector.h"

int gameMode GAME_GP_DATA = 0;
u32 CreateSpawned(s16, s16, guberEvent_t **, Guber *) __asm__("CreateSpawned");

extern "C" GAME_SECTION(M6908_SpawnMoby)
int M6908_SpawnMoby(Guber *pParent, vec3 spawnPos, vec3 groundGrav, int dropGadgets, int dropUpgrades)
{
	guberEvent_t *pSpawnEvent = 0;
	register u32 uid __asm__("$18") = CreateSpawned(6908, 0x40, &pSpawnEvent, pParent);
	if (pSpawnEvent) {
		write(pSpawnEvent, (char *)&spawnPos, sizeof(spawnPos));
		write(pSpawnEvent, (char *)&groundGrav, sizeof(groundGrav));
		int gadgets = dropGadgets;
		write(pSpawnEvent, (char *)&gadgets, sizeof(gadgets));
		int upgrades = dropUpgrades;
		write(pSpawnEvent, (char *)&upgrades, sizeof(upgrades));
	}
	return uid;
}

JUNK_ASM(func_00430CF0,
	"\taddiu $29, $29, 0x60\n"
	"\tnop\n"
	"\taddiu $29, $29, 0xe0\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x30\n"
	"\tnop\n");

extern "C" GAME_SECTION(M6908_Icon_Update) void M6908_Icon_Update(int iPlayer, float fIconLerp)
{
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(iPlayer);
	if (!IsCreated(0x1d0000)) {
		SetCurrentCanvas(iTmp);
		return;
	}
	if (!gameMode) {
		for (int iIndex = 0; iIndex < 20; iIndex++) {
			if (fIconLerp <= 0.0f)
				continue;
			if (fIconLerp < 1.0f)
				SetAlpha(iIndex + 0x1d0001, fIconLerp);
		}
	}
	SetCurrentCanvas(iTmp);
}

JUNK_ASM(func_00430DE8, "\taddiu $29, $29, 0x30\n\tnop\n");

extern "C" GAME_SECTION(M6908_Icon_Hide) void M6908_Icon_Hide(int iPlayer)
{
	int iTmp = GetCurrentCanvas();
	SetCurrentCanvas(iPlayer);
	if (!IsCreated(0x1d0000)) {
		SetCurrentCanvas(iTmp);
		return;
	}
	for (int iIndex = 0; iIndex < 20; iIndex++)
		SetVisibility(iIndex + 0x1d0001, false);
	SetCurrentCanvas(iTmp);
}

static inline Engine *getFacadeEngine(void)
{
	Engine *engine = &Engine_m_instance;
	if (engine->mp_data)
		return engine;
	return Engine_InitInstance();
}

GAME_SECTION(Create_WidgetRectangle_) bool Create_WidgetRectangle(HANDLE_ID handleId)
{
	bool result = 0;
	Engine *engine;
	iHeap *heap;
	EngineData *data;
	Canvas *canvas;
	unsigned int size;
	void *block;
	WidgetRectangle *object;

	engine = getFacadeEngine();
	data = engine->mp_data;
	canvas = data != 0 ? data->mp_Canvases[data->m_current_canvas] : 0;
	SetFacadeSize(0x5c);
	size = GetFacadeSize();
	if (canvas != 0 && !IsObjectIdInUse(canvas, handleId)) {
		heap = GetHeap(getFacadeEngine(), HEAP_WIDGET);
		block = heap->__vtable->Allocate(heap, size);
		if (block != 0) {
			object = WidgetRectangle_WidgetRectangle((WidgetRectangle *)operator_new(0x5c, block));
			result = AddObject(canvas, object, handleId) != 0;
			if (!result) {
				object->__vtable->Destroy(object, 2);
				heap = GetHeap(getFacadeEngine(), HEAP_WIDGET);
				heap->__vtable->Free(heap, block);
			}
		}
	}
	return result;
}
