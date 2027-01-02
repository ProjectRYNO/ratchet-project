#include "common.h"
#include "game_section.h"
#include "ctllist.h"

float SlideDelt(float &, float, float, float) __asm__("SlideDelt");

GAME_SECTION(GetItemSize) void CtlList::GetItemSize(int item, float &w, float &h)
{
	if (m_iBounds > 0) {
		ctlListItem_t *entry = (ctlListItem_t *)(item * sizeof(ctlListItem_t) + (u32)m_vItems);
		GetScale(Panel_Element(&entry->pnlItem, m_iBounds), w, h);
	} else {
		w = 0.0f;
		h = 0.0f;
	}
}

GAME_SECTION(CreateItems) void CtlList::CreateItems(ctlListItem_t *items, int size, int source)
{
	CtlBox::Create(0);
	SetFrameContainerControlFlags(m_iHandle, 1, false);
	Create_FrameContainer(m_iHandle + 2);
	SetFrameContainerControlFlags(m_iHandle + 2, 1, true);
	AddFrameToContainer(m_iHandle, m_iHandle + 2);

	m_vItems = items;
	m_iSource = source;
	m_iFocus = -1;
	m_iSize = size;
	m_iCount = 0;
	for (int i = 0; i < m_iSize; ++i) {
		m_vItems[i].bCreated = false;
		m_vItems[i].bDirty = false;
		m_vItems[i].pData = 0;
	}

	Create_WidgetRectangle(m_iHandle + 1);
	SetColor(m_iHandle + 1, 0x80202020);
	SetDropShadow(m_iHandle + 1, true);
	AddFrameToContainer(m_iHandle, m_iHandle + 1);
	m_iUpdates |= 3;
}

GAME_SECTION(Create___dupe2) void CtlList::Create(ctlListItem_t *items, int size, CtlList_ItemCB_f update, int source, int bounds)
{
	m_fcUpdate = update;
	m_iBounds = bounds;
	m_fcValidate = 0;
	CreateItems(items, size, source);
}

GAME_SECTION(Clear) void CtlList::Clear()
{
	for (int i = 0; i < m_iCount; ++i) {
		if (m_vItems[i].bCreated)
			SetVisibility(m_vItems[i].pnlItem.m_iIndex, false);
	}
	m_iCount = 0;
	m_iFocus = -1;
}

GAME_SECTION(SetValidator) void CtlList::SetValidator(CursorValidate_f validate)
{
	m_fcValidate = validate;
	if (m_iFocus >= 0 && m_fcValidate && !m_fcValidate(m_iFocus))
		FocusNext();
}

GAME_SECTION(SetFocus) void CtlList::SetFocus(int item)
{
	if (!m_iCount)
		return;
	if (item > m_iCount - 1)
		item = m_iCount - 1;
	if (item < 0)
		item = 0;
	if (item != m_iFocus) {
		if (m_iFocus >= 0)
			m_vItems[m_iFocus].bDirty = true;
		m_iFocus = item;
		if (m_iFocus >= 0)
			m_vItems[m_iFocus].bDirty = true;
		m_iUpdates |= 2;
	}
	if (m_iFocus >= 0 && m_fcValidate && !m_fcValidate(m_iFocus))
		FocusNext();
}

GAME_SECTION(FocusNext) void CtlList::FocusNext()
{
	int focus = m_iFocus;

	if (GuiMain_CursorNext(focus, m_iCount, m_fcValidate))
		SetFocus(focus);
}

GAME_SECTION(FocusPrev) void CtlList::FocusPrev()
{
	int focus = m_iFocus;

	if (GuiMain_CursorPrev(focus, m_iCount, m_fcValidate))
		SetFocus(focus);
}

GAME_SECTION(GetFocusRect) void CtlList::GetFocusRect(float &x, float &y, float &w, float &h)
{
	float itemW, itemH;

	GetRect(x, y, w, h, false);
	GetItemSize(m_iFocus, itemW, itemH);
	y -= h * 0.5f;
	y += m_fIdealOffset - m_vItems[m_iFocus].fOffset;
	h = itemH;
}

GAME_SECTION(Insert) void CtlList::Insert(void *data, int at)
{
	if (at < 0)
		at = m_iCount;
	if (!m_vItems[m_iCount].bCreated) {
		m_vItems[m_iCount].bCreated = true;
		Panel_Create(&m_vItems[m_iCount].pnlItem, m_iSource, -1);
		AddFrameToContainer(m_iHandle + 2, m_vItems[m_iCount].pnlItem.m_iIndex);
	}
	SetVisibility(m_vItems[m_iCount].pnlItem.m_iIndex, true);
	for (int i = m_iCount; i > at; --i) {
		m_vItems[i].bEnabled = m_vItems[i - 1].bEnabled;
		m_vItems[i].pData = m_vItems[i - 1].pData;
		m_vItems[i].bDirty = true;
	}
	m_vItems[at].bEnabled = true;
	m_vItems[at].pData = data;
	m_vItems[at].bDirty = true;
	if (m_iFocus < 0)
		m_iFocus = 0;
	else if (m_iFocus >= at)
		++m_iFocus;
	++m_iCount;
	m_iUpdates |= 3;
}

GAME_SECTION(UpdateSizes) void CtlList::UpdateSizes()
{
	m_fTotalSize = 0.0f;
	if (m_iCount) {
		float w, h = m_fTotalSize;

		for (int i = 0; i < m_iCount; ++i) {
			GetItemSize(i, w, h);
			m_vItems[i].fOffset = -(m_fTotalSize + h * 0.5f);
			m_fTotalSize += h;
		}
	}
	m_iUpdates |= 2;
}

GAME_SECTION(UpdateIdealOffset) void CtlList::UpdateIdealOffset()
{
	if (m_iCount) {
		float unused, h;

		GetRect(unused, unused, unused, h, false);
		float limit = -(m_fTotalSize - h);
		float offset = h * 0.5f + m_vItems[m_iFocus].fOffset;
		limit = limit <? 0.0f;
		offset = offset <? 0.0f;
		m_fIdealOffset = offset >? limit;
	} else {
		m_fIdealOffset = 0.0f;
	}
}

GAME_SECTION(Update___dupe61) bool CtlList::Update()
{
	if (CtlBox::Update()) {
		float w, h;

		GetScale(m_iHandle, w, h);
		SetRectLTRB(m_iHandle + 2, 0.0f, 0.0f, w, h);
	}
	if (m_iUpdates & 1)
		UpdateSizes();
	if (m_iUpdates & 2)
		UpdateIdealOffset();
	bool changed = m_iUpdates != 0;
	m_iUpdates = 0;
	if (SlideDelt(m_fOffset, m_fIdealOffset, 0.2f, 0.001f) != 0.0f || changed) {
		float unused, w, h;

		GetRect(unused, unused, w, h, false);
		m_iFirstVis = m_iCount;
		m_iLastVis = -1;
		float top, bottom;
		if (m_fTotalSize <= h) {
			top = 0.0f;
			bottom = h;
		} else {
			top = -m_fOffset / m_fTotalSize * h;
			bottom = h - (m_fTotalSize - h + m_fOffset) / m_fTotalSize * h;
		}
		float left = w + 0.00390625f;
		SetRectLTRB(m_iHandle + 1, left, top, left + 0.01953125f, bottom);
		w *= 0.5f;
		for (int i = 0; i < m_iCount; ++i) {
			float y = m_fOffset - m_vItems[i].fOffset;
			float itemH;

			SetPosition(m_vItems[i].pnlItem.m_iIndex, w, y);
			GetItemSize(i, unused, itemH);
			itemH *= 0.5f;
			float last = y + itemH;
			float first = y - itemH;
			if ((last >= 0.0f && last < h) || (first > 0.0f && first <= h)) {
				m_iFirstVis = i < m_iFirstVis ? i : m_iFirstVis;
				m_iLastVis = i > m_iLastVis ? i : m_iLastVis;
			}
			m_vItems[i].bDirty = true;
		}
		changed = true;
	}
	if (m_fcUpdate) {
		for (int i = m_iFirstVis; i <= m_iLastVis; ++i) {
			if (m_vItems[i].bDirty) {
				m_fcUpdate(this, &m_vItems[i], i);
				m_vItems[i].bDirty = false;
				changed = true;
			}
		}
	}
	return changed;
}

GAME_SECTION(Element) HANDLE_ID Panel_Element(Panel *panel, int index)
{
	return panel->m_iIndex + index;
}

// D21: isolated return-value assignment after Element.
JUNK_ASM(func_004A1A70, "\tdaddu $2, $0, $0\n");
