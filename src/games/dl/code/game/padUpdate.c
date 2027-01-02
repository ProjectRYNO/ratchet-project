// SPDX-License-Identifier: GPL-3.0-only
/* Adapted 2027-01-02 from OpenRAC/rac4-decomp contributors.
 * https://github.com/OpenRAC/rac4-decomp/tree/edeadfc0501c3dcebb85f47b45071e6ea7ea41cd
 * src/game/system/pad_update.c
 * ProjectRYNO types, names and boot object bindings. See drawCamera.LICENSE.
 */
#include "effectVu.h"

extern s32 g_gameType;
extern s32 g_gameRules;
extern void *pPad0;
extern u8 g_PadOut;
extern u8 D_3D8C90[];

extern s32 scePadGetState(s32, s32);
extern void ProcessPadInput(void *, void *, s32);
extern s32 scePadInfoMode(s32, s32, s32, s32);
extern s32 scePadSetMainMode(s32, s32, s32, s32);
extern s32 scePadGetReqState(s32, s32);
extern s32 scePadInfoAct(s32, s32, s32, s32);
extern s32 scePadSetActAlign(s32, s32, u8 *);
extern s32 scePadInfoPressMode(s32, s32);
extern s32 scePadEnterPressMode(s32, s32);
extern u8 sceMtapGetConnection(s32);
extern s32 scePadRead(s32, s32, void *);
extern void scePadSetActDirect(s32, s32, void *);

/* Updates one pad for a frame: reads the connection state, steps the setup of analog mode,
   actuators and pressure mode, then reads the data, processes the input and sends the actuator
   values. */
GAME_SECTION(UpdatePad) void UpdatePad(u8 *pad)
{
	s32 v1;
	s32 port;
	s32 slot;
	s32 v0;
	s32 i;
	s32 length;
	*((s32 *) (pad + 0x1a0)) = 0;
	v1 = *((s32 *) (pad + 0x1b0));
	port = pad[0x54c];
	slot = pad[0x558];
	*((s32 *) (pad + 0x1ac)) = *((s32 *) (pad + 0x348));
	*((s32 *) (pad + 0x1b0)) = 0;
	*((s32 *) (pad + 0x1bc)) = v1;
	*((s32 *) (pad + 0x19c)) = scePadGetState(port, slot);
	if ((*((s32 *) (pad + 0x19c))) == 0)
	{
		*((s32 *) (pad + 0x198)) = 0;
		pad[0x551] = 1;
	}
	if (((g_gameType == 0) && (g_gameRules == 0)) && (pad == pPad0))
	{
		g_PadOut = 0;
	}
	switch (*((s32 *) (pad + 0x198)))
	{
		case 0:
			if (((g_gameType == 0) && (g_gameRules == 0)) && (pad == pPad0))
		{
			g_PadOut = 1;
		}
			v1 = *((s32 *) (pad + 0x19c));
			if ((v1 != 6) && (v1 != 2))
		{
			if ((*((void **) (pad + 0x56c))) != ((void *) 0))
			{
				((void (*)(void *, void *, s32, s32)) (*((void **) (pad + 0x56c))))(pad, D_3D8C90, 0x20, *((s32 *) (pad + 0x570)));
			}
			ProcessPadInput(pad, D_3D8C90, 0x20);
			pad[0x559] = 0;
			return;
		}
			if ((*((s32 *) (pad + 0x560)) = scePadInfoMode(port, slot, 1, 0)) == 0)
		{
			return;
		}
			*((s32 *) (pad + 0x564)) = scePadInfoMode(port, slot, 2, 0);
			if ((*((s32 *) (pad + 0x564))) > 0)
		{
			*((s32 *) (pad + 0x560)) = *((s32 *) (pad + 0x564));
		}
			*((s32 *) (pad + 0x55c)) = 0;
			switch (*((s32 *) (pad + 0x560)))
		{
			default:
				*((s32 *) (pad + 0x198)) = 0x63;
				return;

			case 4:
				*((s32 *) (pad + 0x198)) = 0x28;
				return;

			case 7:
				*((s32 *) (pad + 0x198)) = 0x46;
				return;

		}


		case 0x28:
			if (scePadInfoMode(port, slot, 2, 0) == 0)
		{
			*((s32 *) (pad + 0x198)) = 0x63;
			return;
		}
			*((s32 *) (pad + 0x198)) += 1;

		case 0x29:
			if (scePadSetMainMode(port, slot, 1, 3) != 1)
		{
			return;
		}
			*((s32 *) (pad + 0x198)) += 1;
			return;

		case 0x2a:
			if (scePadGetReqState(port, slot) == 1)
		{
			*((s32 *) (pad + 0x198)) -= 1;
		}
			if (scePadGetReqState(port, slot) == 0)
		{
			*((s32 *) (pad + 0x198)) = 0;
		}
			return;

		case 0x46:
		{
			u8 *p;
			if (scePadInfoAct(port, slot, -1, 0) == 0)
			{
				*((s32 *) (pad + 0x198)) = 0x63;
			}
			pad[0x553] = 1;
			pad[0x552] = 0;
			for (i = 2; i < 6; i++)
			{
				p = pad + 0x552;
				p[i] = 0xff;
			}

			if (scePadSetActAlign(port, slot, pad + 0x552) == 0)
			{
				return;
			}
			*((s32 *) (pad + 0x198)) += 1;
			return;
		}

		case 0x48:
			if (scePadInfoPressMode(port, slot) == 0)
		{
			*((s32 *) (pad + 0x55c)) = 0;
			*((s32 *) (pad + 0x198)) = 0x63;
		}
		else
		{
			*((s32 *) (pad + 0x198)) = 0x4c;
		}
			return;

		case 0x4c:
			if (scePadEnterPressMode(port, slot) == 0)
		{
			*((s32 *) (pad + 0x198)) = 0x48;
			return;
		}
			*((s32 *) (pad + 0x198)) += 1;
			return;

		case 0x47:

		case 0x4d:
			if (scePadGetReqState(port, slot) == 1)
		{
			*((s32 *) (pad + 0x198)) -= 1;
		}
			if (scePadGetReqState(port, slot) == 0)
		{
			*((s32 *) (pad + 0x198)) += 1;
		}
			return;

		case 0x4e:
			*((s32 *) (pad + 0x198)) = 0x63;
			return;

	}

	if (pad[0x559] == 0)
	{
		pad[0x550] = sceMtapGetConnection(pad[0x54c]);
	}
	pad[0x559] = 1;
	v0 = *((s32 *) (pad + 0x19c));
	if ((v0 != 6) && (v0 != 2))
	{
		return;
	}
	if (scePadRead(port, slot, pad + 0x574) == 0)
	{
		return;
	}
	pad[0x551] = 0;
	if (pad[0x574] == 0)
	{
		length = ((pad[0x575] & 0xf) * 2) + 2;
		if (length >= 0x15)
		{
			length = 0x14;
		}
		if ((*((void **) (pad + 0x56c))) != ((void *) 0))
		{
			((void (*)(void *, void *, s32, s32)) (*((void **) (pad + 0x56c))))(pad, pad + 0x574, length, *((s32 *) (pad + 0x570)));
		}
		ProcessPadInput(pad, pad + 0x574, length);
		*((s32 *) (pad + 0x1dc)) = pad[0x575];
	}
	if ((*((s32 *) (pad + 0x1dc))) > 0)
	{
		if (((*((s32 *) (pad + 0x55c))) != 0) && ((*((s32 *) (pad + 0x1dc))) != (*((s32 *) (pad + 0x55c)))))
		{
			*((s32 *) (pad + 0x55c)) = 0;
			*((s32 *) (pad + 0x198)) = 0;
		}
		else
			if ((*((s32 *) (pad + 0x1dc))) > 0)
		{
			*((s32 *) (pad + 0x55c)) = *((s32 *) (pad + 0x1dc));
		}
	}
	scePadSetActDirect(port, slot, pad + 0x188);
	pad[0x188] = 0;
	pad[0x189] = 0;
}
