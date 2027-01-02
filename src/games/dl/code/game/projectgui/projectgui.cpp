#include "common.h"
#include "game_section.h"
#include "projectgui.h"
#include "types.h"
#include "ige/core/core.h"
#include "ige/Events/events.h"
#include "ige/facadeapi/facadeApi.h"
#include "ige/driver/ps2driver/ps2driver.h"
#include "../hud.h"
#include "../globals.h"
#include "../fs.h"
#include "../wad.h"

struct ConcreteIconDataSource;
struct ConcreteDataSourceWidget3d;
struct ConcreteLoadedImageBuffer;
struct ConcretePreLoadedImageBuffer;
struct IgeMemoryMap;
extern MEMSLOTS memSlots __asm__("D_0023AB00");
extern u8 digeRam[] __asm__("D_270CC0");
extern Canvas canvases[5] __asm__("D_2A1CC0");
extern wadinfo g_wad __asm__("D_001C2040");
extern hudGlobals Hud __asm__("Hud");
extern int pendingGameMode __asm__("pendingGameMode");
IgeMemoryMap *igeMap __asm__("D_221524") GAME_GP_DATA = 0;
int igeMapReady __asm__("D_221528") GAME_GP_DATA = 0;
int canvasesReady __asm__("D_22152C") GAME_GP_DATA = 0;
u8 skipUpdate __asm__("D_21F54D") GAME_GP_DATA = 0;
u8 sendInput __asm__("D_21F54E") GAME_GP_DATA = 0;
u32 inputFlags __asm__("D_21F550") GAME_GP_DATA = 0;
extern u8 skipRender __asm__("D_21F554") GAME_GP_DATA;
extern u8 heap0[] __asm__("D_2EEDA0");
extern u8 heap1[] __asm__("D_2A1CE0");
extern u8 heap2[] __asm__("D_2EF1A0");
extern u8 heap3[] __asm__("D_2F11A0");
extern u8 heap4[] __asm__("D_2CC4E0");

extern "C" {
	void *memset(void *, int, unsigned int);
	ConcreteIconDataSource &GetIconDataSource();
	ConcreteLoadedImageBuffer &GetLoadedImageBuffer(int);
	ConcreteDataSourceWidget3d &GetWidget3dDataSource();
	ConcretePreLoadedImageBuffer &GetPreLoadedImageBufferSource(int);
	void GUI_Startup(bool);
}

extern "C" GAME_SECTION(Ige_GetMemoryMap) IgeMemoryMap *Ige_GetMemoryMap()
{
	if (!igeMapReady) {
		igeMap = (IgeMemoryMap *)operator_new(0x39400, memSlots.gui);
		igeMapReady = 1;
	}
	return igeMap;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004964C0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(GetMultiplayerMap) u8 *GetMultiplayerMap()
{
	return (u8 *)Ige_GetMemoryMap() + 0x18c00;
}

extern "C" GAME_SECTION(GetDigeRam) void *GetDigeRam()
{
	return digeRam;
}

extern "C" GAME_SECTION(InitDigeRam) void InitDigeRam()
{
	Fs::Sync(1);
	Fs::Load(0, (u32)GetDigeRam(), g_wad.bonus.dige.offset + g_wad.bonus.sector, g_wad.bonus.dige.length, 0, 0, 0);
}

extern "C" GAME_SECTION(GetCanvas) Canvas *GetCanvas(int index)
{
	if (!canvasesReady) {
		Canvas *canvas = canvases;
		for (int i = 4; i != -1; --i) {
			Canvas_Canvas(canvas);
			++canvas;
		}
		canvasesReady = 1;
	}
	return &canvases[index];
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004965E0,
	"\taddiu $29, $29, 0x40\n"
	"\tnop\n");

extern "C" GAME_SECTION(Ige_InitOnce) void Ige_InitOnce()
{
	memset(memSlots.gui, 0xdeadbeef, 0x40000);
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00496618,
	"\taddiu $29, $29, 0x20\n"
	"\tnop\n");

extern "C" GAME_SECTION(Ige_Init) bool Ige_Init()
{
	bool ok = true;
	InitGuiFacade();
	InitIgeDriver(NTSC_SCREEN);
	Engine_InitInstance();
	InitDigeRam();
	Engine *engine = Engine_GetInstance();
	for (int i = 0; i < 5; ++i) {
		InitCanvas(GetCanvas(i), i);
		SetIgeData(GetCanvas(i), GetDigeRam());
		SetIgeDataLayer(GetCanvas(i), 32);
		RegisterCanvas(engine, i, GetCanvas(i));
	}
	// The concrete sources in projectdatasources.cpp all begin with a DataSource.
	RegisterDataSource(engine, 0, (DataSource *)&GetIconDataSource());
	RegisterDataSource(engine, 1, (DataSource *)&GetLoadedImageBuffer(0));
	RegisterDataSource(engine, 2, (DataSource *)&GetLoadedImageBuffer(1));
	RegisterDataSource(engine, 3, (DataSource *)&GetLoadedImageBuffer(2));
	RegisterDataSource(engine, 4, (DataSource *)&GetLoadedImageBuffer(3));
	RegisterDataSource(engine, 5, (DataSource *)&GetWidget3dDataSource());
	RegisterDataSource(engine, 6, (DataSource *)&GetPreLoadedImageBufferSource(0));
	RegisterDataSource(engine, 7, (DataSource *)&GetPreLoadedImageBufferSource(1));
	RegisterDataSource(engine, 8, (DataSource *)&GetPreLoadedImageBufferSource(1));
	RegisterDataSource(engine, 9, (DataSource *)&GetPreLoadedImageBufferSource(1));
	ok &= InitHeap(engine, (eHeapType)0, 0x400, heap0, 0x10);
	ok &= InitHeap(engine, (eHeapType)1, 0x2a800, heap1, 0x70);
	ok &= InitHeap(engine, (eHeapType)2, 0x2000, heap2, 0xc0);
	ok &= InitHeap(engine, (eHeapType)3, 0x2000, heap3, 0x70);
	ok &= InitHeap(engine, (eHeapType)4, 0x228c0, heap4, 0x210);
	Engine_SetCurrentCanvas(engine, 0);
	GUI_Startup(true);
	SetCanvasSizes(1.0f, 1.0f);
	return ok;
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_004968E0,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n");

extern "C" GAME_SECTION(Ige_Update) void Ige_Update()
{
	Engine_Update(Engine_GetInstance());
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00496920,
	"\tsw $0, 0x20($2)\n"
	"\tnop\n");

extern "C" GAME_SECTION(Ige_UpdateCanvas) void Ige_UpdateCanvas(int canvas)
{
	if (skipUpdate)
		return;
	if (sendInput) {
		sendInput = false;
		Event event;
		Event_SetEventData(&event, 0, 1, inputFlags, 0);
		Enqueue(GetEventQue(Engine_GetCurrentCanvas(Engine_GetInstance())), &event);
	}
	SetCurrentCanvas(canvas);
	UpdateCurrentCanvas(Engine_GetInstance());
	GarbageCollect(GetGarbageCollector(0), 20);
}

extern "C" GAME_SECTION(Ige_RenderEnginePreDraws) void Ige_RenderEnginePreDraws()
{
	RenderPreDraws(Engine_GetInstance());
}

extern "C" GAME_SECTION(Ige_RenderEnginePostDraws) void Ige_RenderEnginePostDraws()
{
	RenderPostDraws(Engine_GetInstance());
}

extern "C" GAME_SECTION(Ige_RenderCanvas) void Ige_RenderCanvas(int canvas)
{
	if (Hud.noDraw || pendingGameMode == 3 || skipRender)
		return;
	Engine_SetCurrentCanvas(Engine_GetInstance(), canvas);
	RenderCurrentCanvas(Engine_GetInstance());
}

// D21: Unreferenced instruction fragments following a return or tail jump.
JUNK_ASM(func_00496B18,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\tsb $2, 0($28)\n"
	"\tnop\n");

extern "C" GAME_SECTION(HudState_SetState) void HudState_SetState(HudState_State &state, int target)
{
	if (state.state != target) {
		state.state = target;
		state.trigger = true;
	}
}

extern "C" GAME_SECTION(HudState_CheckStateTrigger) bool HudState_CheckStateTrigger(HudState_State &state)
{
	if (state.trigger) {
		state.trigger = false;
		return true;
	}
	return false;
}
