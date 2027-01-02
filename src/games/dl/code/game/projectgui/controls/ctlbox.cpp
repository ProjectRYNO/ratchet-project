#include "common.h"
#include "ctlbox.h"
#include "game_section.h"
#include "../../ige/core/core.h"
#include "../../ige/facadeapi/facadeApi.h"

GAME_SECTION(Create) void CtlBox::Create(HANDLE_ID handle)
{
	m_fLerp = 1.0f;
	m_fX = 0.0f;
	m_fY = 0.0f;
	m_fW = 0.0f;
	m_fH = 0.0f;
	m_bShown = false;
	m_fShown = 0.0f;
	if (!m_iHandle) {
		if (!handle)
			handle = Panel_AllocID();
		m_iHandle = handle;
	}
	CreateFrameContainer(m_iHandle);
	SetFrameContainerControlFlags(m_iHandle, 1, true);
}

GAME_SECTION(SetShown) void CtlBox::SetShown(bool shown)
{
	m_bShown = shown;
}

GAME_SECTION(SetTarget___dupe2) void CtlBox::SetTarget(HANDLE_ID target, bool jump)
{
	float x, y, w, h;

	GetPosition(target, x, y);
	GetScale(target, w, h);
	SetTarget(x, y, w, h, jump);
}

GAME_SECTION(SetTarget___dupe3) void CtlBox::SetTarget(float x, float y, float w, float h, bool jump)
{
	if (!(u8)IsVisible() || jump) {
		m_fDX = 0.0f;
		m_fDY = 0.0f;
		m_fDW = 0.0f;
		m_fDH = 0.0f;
		SetPosition(m_iHandle, x, y);
		SetScale(m_iHandle, w, h);
		m_fLerp = 0.0f;
	} else {
		m_fDX = m_fX - x;
		m_fDY = m_fY - y;
		m_fDW = m_fW - w;
		m_fDH = m_fH - h;
		m_fLerp = 1.0f;
	}
	m_fX = x;
	m_fY = y;
	m_fW = w;
	m_fH = h;
}

GAME_SECTION(GetRect) void CtlBox::GetRect(float &x, float &y, float &w, float &h, bool target)
{
	x = m_fX;
	y = m_fY;
	w = m_fW;
	h = m_fH;
	if (!target && m_fLerp != 0.0f) {
		x += m_fDX * m_fLerp;
		y += m_fDY * m_fLerp;
		w += m_fDW * m_fLerp;
		h += m_fDH * m_fLerp;
	}
}

float GuiMain_TransTo(float &value, u8 state) __asm__("GuiMain_TransTo");

GAME_SECTION(Update___dupe60) bool CtlBox::Update()
{
	// With neither transition active, retail returns the incoming $17.
	register bool changed __asm__("$17");
	__asm__("" : "=r"(changed));

	if (!m_bShown && m_fShown == 0.0f)
		return false;
	if (GuiMain_TransTo(m_fShown, m_bShown) != 0.0f) {
		SetVisibility(m_iHandle, m_fShown != 0.0f);
		changed = true;
	}
	if (GuiMain_TransTo(m_fLerp, false) != 0.0f) {
		if (m_iHandle) {
			float x, y, w, h;

			GetRect(x, y, w, h, false);
			SetPosition(m_iHandle, x, y);
			SetScale(m_iHandle, w, h);
		}
		changed = true;
	}
	if (!(u8)IsVisible()) {
		m_fDX = 0.0f;
		m_fDY = 0.0f;
		m_fDW = 0.0f;
		m_fDH = 0.0f;
		m_fLerp = 0.0f;
	}
	return changed;
}

// D21: isolated epilogue and delay-slot fragments after Update, with no return.
JUNK_ASM(func_004A0F70,
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n"
	"\tnop\n"
	"\tdaddu $2, $3, $0\n"
	"\tnop\n"
	"\taddu $2, $2, $5\n"
	"\tnop\n"
	"\taddiu $29, $29, 0x10\n");
