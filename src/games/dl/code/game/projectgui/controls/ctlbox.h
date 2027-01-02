#ifndef PROJECTGUI_CTLBOX_H
#define PROJECTGUI_CTLBOX_H

#include "types.h"
#include "../../ige/ige.h"

struct CtlBox {
	/* 0x00 */ float m_fLerp;
	/* 0x04 */ float m_fX;
	/* 0x08 */ float m_fY;
	/* 0x0c */ float m_fW;
	/* 0x10 */ float m_fH;
	/* 0x14 */ float m_fDX;
	/* 0x18 */ float m_fDY;
	/* 0x1c */ float m_fDW;
	/* 0x20 */ float m_fDH;
	/* 0x24 */ u8 m_bShown;
	/* 0x28 */ float m_fShown;
	/* 0x2c */ HANDLE_ID m_iHandle;
	/* 0x30 */ void *vtable;

	void Create(HANDLE_ID handle) __asm__("Create");
	void SetShown(bool shown) __asm__("SetShown");
	void SetTarget(HANDLE_ID target, bool jump) __asm__("SetTarget___dupe2");
	void SetTarget(float x, float y, float w, float h, bool jump) __asm__("SetTarget___dupe3");
	void GetRect(float &x, float &y, float &w, float &h, bool target) __asm__("GetRect");
	bool Update() __asm__("Update___dupe60");

	// The original visibility test narrows its result to a byte at the call site.
	int IsVisible() { return m_bShown || m_fShown != 0.0f; }
};

#endif
