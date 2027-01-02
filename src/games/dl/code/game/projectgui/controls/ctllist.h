#ifndef PROJECTGUI_CTLLIST_H
#define PROJECTGUI_CTLLIST_H

#include "ctlbox.h"
#include "../../ige/core/core.h"
#include "../../ige/facadeapi/facadeApi.h"

struct CtlList;

typedef struct ctlListItem {
	/* 0x00 */ u8 bEnabled;
	/* 0x04 */ Panel pnlItem;
	/* 0x08 */ void *pData;
	/* 0x0c */ u8 bDirty;
	/* 0x0d */ u8 bCreated;
	/* 0x10 */ float fOffset;
	/* 0x14 */ float fHalfSize;
} ctlListItem_t;

typedef void (*CtlList_ItemCB_f)(CtlList *, ctlListItem_t *, int);
typedef bool (*CursorValidate_f)(int);

bool GuiMain_CursorNext(int &cursor, int count, CursorValidate_f validate) __asm__("GuiMain_CursorNext");
bool GuiMain_CursorPrev(int &cursor, int count, CursorValidate_f validate) __asm__("GuiMain_CursorPrev");
HANDLE_ID Panel_Element(Panel *panel, int index) __asm__("Element");

struct CtlList : CtlBox {
	/* 0x34 */ ctlListItem_t *m_vItems;
	/* 0x38 */ CtlList_ItemCB_f m_fcUpdate;
	/* 0x3c */ int m_iSource;
	/* 0x40 */ float m_fTotalSize;
	/* 0x44 */ CursorValidate_f m_fcValidate;
	/* 0x48 */ int m_iBounds;
	/* 0x4c */ int m_iSize;
	/* 0x50 */ int m_iCount;
	/* 0x54 */ int m_iFocus;
	/* 0x58 */ int m_iUpdates;
	/* 0x5c */ float m_fIdealOffset;
	/* 0x60 */ float m_fOffset;
	/* 0x64 */ int m_iFirstVis;
	/* 0x68 */ int m_iLastVis;
	void GetItemSize(int item, float &w, float &h) __asm__("GetItemSize");
	void CreateItems(ctlListItem_t *items, int size, int source) __asm__("CreateItems");
	void Create(ctlListItem_t *items, int size, CtlList_ItemCB_f update, int source, int bounds) __asm__("Create___dupe2");
	void Clear() __asm__("Clear");
	void SetValidator(CursorValidate_f validate) __asm__("SetValidator");
	void SetFocus(int item) __asm__("SetFocus");
	void FocusNext() __asm__("FocusNext");
	void FocusPrev() __asm__("FocusPrev");
	void GetFocusRect(float &x, float &y, float &w, float &h) __asm__("GetFocusRect");
	void Insert(void *data, int at) __asm__("Insert");
	void UpdateSizes() __asm__("UpdateSizes");
	void UpdateIdealOffset() __asm__("UpdateIdealOffset");
	bool Update() __asm__("Update___dupe61");
};

#endif
