#ifndef PROJECTGUI_IMAGEBUFFER_H
#define PROJECTGUI_IMAGEBUFFER_H

#include "types.h"
#include "../ige/core/core.h"

typedef enum dataSourceType {
	DATASOURCE_ICON_TYPE = 0,
	DATASOURCE_IMAGEBUFFER_TYPE = 1,
	DATASOURCE_WIDGET3D_TYPE = 2
} dataSourceType_e;

struct DataSourceImageBuffer : DataSource {
	bool IsUndefined() { return m_state == 1; }
	bool IsDataReady() { return m_state == 2; }
	bool IsFetchingData() { return m_state == 4; }
	bool IsAbortingRequest() { return m_state == 8; }
	bool IsWaitingOnDevice() { return m_state == 16; }

	dataSourceType_e GetType() __asm__("GetType___dupe3");
};

struct ConcretePreLoadedImageBuffer : DataSourceImageBuffer {
	/* 0x08 */ u32 tex0;
	/* 0x0c */ void *m_memory_buffer;
	/* 0x10 */ void *m_decompressed_buffer;

	bool AbortLastRequest() __asm__("AbortLastRequest___dupe2");
	bool RequestData(HANDLE_ID handle) __asm__("RequestData___dupe4");
	bool SetDataParams(void *memory, void *decompressed) __asm__("SetDataParams");
	void *GetData() __asm__("GetData___dupe3");
	bool Update() __asm__("Update___dupe64");
};

#endif
