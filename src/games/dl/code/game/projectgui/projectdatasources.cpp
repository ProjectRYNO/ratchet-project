#include "common.h"
#include "game_section.h"
#include "imagebuffer.h"
#include "../ige/frames/frames.h"
#include "../fs.h"
#include "../wad.h"

struct HudWidget;

// Keep the icon and widget bases as first members for static GP initialization.
struct DataSourceWidget3d {
	/* 0x00 */ DataSource base;

	dataSourceType_e GetType() __asm__("GetType");
};

struct DataSourceIcon {
	/* 0x00 */ DataSource base;

	dataSourceType_e GetType() __asm__("GetType___dupe2");
};

struct ConcreteIconDataSource {
	/* 0x00 */ DataSourceIcon source;
	/* 0x08 */ int frame;

	bool RequestData(HANDLE_ID frame) __asm__("RequestData");
	bool RequestData(HANDLE_ID frame, HANDLE_ID subFrame) __asm__("RequestData___dupe2");
	int GetData() __asm__("GetData");
	bool AbortLastRequest() __asm__("AbortLastRequest___dupe3");
	bool Update() __asm__("Update___dupe65");
};

struct ConcreteDataSourceWidget3d {
	/* 0x00 */ DataSourceWidget3d source;

	bool RequestData(HANDLE_ID handle) __asm__("RequestData___dupe5");
	bool AbortLastRequest() __asm__("AbortLastRequest___dupe4");
	HudWidget *GetData() __asm__("GetData___dupe4");
	bool Update() __asm__("Update___dupe66");
};

struct ConcreteLoadedImageBuffer : DataSourceImageBuffer {
	/* 0x08 */ u32 tex0;
	/* 0x0c */ void *m_memory_buffer;
	/* 0x10 */ void *m_decompressed_buffer;
	/* 0x14 */ fileblock *m_fileblock;
	/* 0x18 */ u32 m_sector;
	/* 0x1c */ HANDLE_ID m_last_id;

	bool AbortLastRequest() __asm__("AbortLastRequest");
	bool RequestData(HANDLE_ID handle) __asm__("RequestData___dupe3");
	void *GetData() __asm__("GetData___dupe2");
	bool Update() __asm__("Update___dupe63");
	void startLoad();
};

struct iconDataSourceVtable : DataSourceVtableView {
	/* 0x1c */ bool (*requestFrame)(ConcreteIconDataSource *, HANDLE_ID, HANDLE_ID);
};

int FastDecompress(char *, char *) __asm__("FastDecompress");
extern DataSourceVtable loadedVtable __asm__("D_3D1460");
extern DataSourceVtable preLoadedVtable __asm__("D_3D1440");
extern iconDataSourceVtable iconVtable __asm__("D_3D1480");
extern DataSourceVtable widgetVtable __asm__("D_3D1420");

ConcreteLoadedImageBuffer *initLoaded(ConcreteLoadedImageBuffer *) __asm__("ConcreteLoadedImageBuffer");
ConcretePreLoadedImageBuffer *initPreLoaded(ConcretePreLoadedImageBuffer *) __asm__("ConcretePreLoadedImageBuffer");

inline void ConcreteLoadedImageBuffer::startLoad()
{
	Fs::Sync(1);
	Fs::LoadAsync(0, (u32)m_memory_buffer, m_fileblock[m_last_id].offset + m_sector,
		m_fileblock[m_last_id].length, 0, 0, 0);
	m_state = 4;
}

// The data source instances and initialization guards are in GuiMenu_CommonData.
ConcreteIconDataSource iconSource __asm__("D_2215C8") GAME_GP_DATA = {};
int iconInitialized __asm__("D_2215D4") GAME_GP_DATA = 0;
int loadedInitialized __asm__("D_2215D8") GAME_GP_DATA = 0;
ConcreteDataSourceWidget3d widgetSource __asm__("D_2215E0") GAME_GP_DATA = {};
int widgetInitialized __asm__("D_2215EC") GAME_GP_DATA = 0;
int preLoadedInitialized __asm__("D_2215F0") GAME_GP_DATA = 0;

typedef struct imageBufferStorage {
	/* 0x000 */ u8 prefix[0x9f8];
	/* 0x9f8 */ ConcreteLoadedImageBuffer loaded[4];
	/* 0xa78 */ ConcretePreLoadedImageBuffer preLoaded[4];
} imageBufferStorage_t;

extern imageBufferStorage_t buffers __asm__("GuiSupport_CommonData");

GAME_SECTION(RequestData) bool ConcreteIconDataSource::RequestData(HANDLE_ID frame)
{
	return static_cast<iconDataSourceVtable *>(source.base.__vtable)->requestFrame(this, frame, 0);
}

GAME_SECTION(RequestData___dupe2) bool ConcreteIconDataSource::RequestData(HANDLE_ID frame, HANDLE_ID subFrame)
{
	this->frame = GetIconFrame(frame, subFrame);
	return this->frame != 0;
}

GAME_SECTION(GetData) int ConcreteIconDataSource::GetData()
{
	return frame;
}

extern "C" GAME_SECTION(GetIconDataSource) ConcreteIconDataSource &GetIconDataSource()
{
	if (!iconInitialized) {
		iconSource.source.base.m_state = 1;
		iconSource.source.base.__vtable = &iconVtable;
		iconSource.frame = 0;
		iconInitialized = 1;
	}
	return iconSource;
}

extern "C" GAME_SECTION(GetLoadedImageBuffer) ConcreteLoadedImageBuffer &GetLoadedImageBuffer(int which)
{
	if (!loadedInitialized) {
		ConcreteLoadedImageBuffer *buffer = buffers.loaded;
		for (int i = 3; i != -1; --i, ++buffer)
			initLoaded(buffer);
		loadedInitialized = 1;
	}
	return buffers.loaded[which];
}

extern "C" GAME_SECTION(GetWidget3dDataSource) ConcreteDataSourceWidget3d &GetWidget3dDataSource()
{
	if (!widgetInitialized) {
		widgetSource.source.base.m_state = 1;
		widgetSource.source.base.__vtable = &widgetVtable;
		widgetInitialized = 1;
	}
	return widgetSource;
}

extern "C" GAME_SECTION(GetPreLoadedImageBufferSource) ConcretePreLoadedImageBuffer &GetPreLoadedImageBufferSource(int which)
{
	if (!preLoadedInitialized) {
		ConcretePreLoadedImageBuffer *buffer = buffers.preLoaded;
		for (int i = 3; i != -1; --i, ++buffer)
			initPreLoaded(buffer);
		preLoadedInitialized = 1;
	}
	return buffers.preLoaded[which];
}

GAME_SECTION(ConcreteLoadedImageBuffer) ConcreteLoadedImageBuffer *initLoaded(ConcreteLoadedImageBuffer *source)
{
	source->m_state = 1;
	source->__vtable = &loadedVtable;
	source->tex0 = 0;
	source->m_memory_buffer = 0;
	source->m_decompressed_buffer = 0;
	source->m_fileblock = 0;
	source->m_sector = 0;
	source->m_last_id = 0;
	return source;
}

GAME_SECTION(AbortLastRequest) bool ConcreteLoadedImageBuffer::AbortLastRequest()
{
	m_state = 8;
	return true;
}

GAME_SECTION(RequestData___dupe3) bool ConcreteLoadedImageBuffer::RequestData(HANDLE_ID handle)
{
	bool accepted = false;

	if (m_fileblock && m_memory_buffer && !IsFetchingData() && !IsAbortingRequest()) {
		if (!Fs::IsLoading()) {
			if (m_fileblock[handle].length > 0) {
				m_last_id = handle;
				startLoad();
				accepted = true;
			}
		} else {
			m_last_id = handle;
			m_state = 16;
			accepted = true;
		}
	}
	return accepted;
}

GAME_SECTION(GetData___dupe2) void *ConcreteLoadedImageBuffer::GetData()
{
	if (m_decompressed_buffer)
		return m_decompressed_buffer;
	return m_memory_buffer;
}

GAME_SECTION(Update___dupe63) bool ConcreteLoadedImageBuffer::Update()
{
	if (IsWaitingOnDevice()) {
		if (!Fs::IsLoading())
			startLoad();
	} else if (IsAbortingRequest()) {
		if (!Fs::IsLoading())
			m_state = 1;
	} else if (IsFetchingData() && !Fs::IsLoading()) {
		if (m_decompressed_buffer)
			FastDecompress((char *)m_memory_buffer, (char *)m_decompressed_buffer);
		m_state = 2;
	}
	return true;
}

GAME_SECTION(ConcretePreLoadedImageBuffer) ConcretePreLoadedImageBuffer *initPreLoaded(ConcretePreLoadedImageBuffer *source)
{
	source->m_state = 1;
	source->__vtable = &preLoadedVtable;
	source->tex0 = 0;
	source->m_memory_buffer = 0;
	source->m_decompressed_buffer = 0;
	return source;
}

GAME_SECTION(AbortLastRequest___dupe2) bool ConcretePreLoadedImageBuffer::AbortLastRequest()
{
	return true;
}

GAME_SECTION(RequestData___dupe4) bool ConcretePreLoadedImageBuffer::RequestData(HANDLE_ID handle)
{
	if (m_memory_buffer) {
		if (m_decompressed_buffer)
			FastDecompress((char *)m_memory_buffer, (char *)m_decompressed_buffer);
		m_state = 2;
	} else {
		m_state = 1;
	}
	return true;
}

GAME_SECTION(SetDataParams) bool ConcretePreLoadedImageBuffer::SetDataParams(void *memory, void *decompressed)
{
	bool accepted = false;

	if (IsDataReady() || IsUndefined()) {
		m_memory_buffer = memory;
		m_decompressed_buffer = decompressed;
		if (memory && !decompressed)
			m_state = 2;
		accepted = true;
	}
	return accepted;
}

GAME_SECTION(GetData___dupe3) void *ConcretePreLoadedImageBuffer::GetData()
{
	if (m_decompressed_buffer)
		return m_decompressed_buffer;
	return m_memory_buffer;
}

GAME_SECTION(Update___dupe64) bool ConcretePreLoadedImageBuffer::Update()
{
	return true;
}

GAME_SECTION(GetType) dataSourceType_e DataSourceWidget3d::GetType()
{
	return DATASOURCE_WIDGET3D_TYPE;
}

GAME_SECTION(GetType___dupe2) dataSourceType_e DataSourceIcon::GetType()
{
	return DATASOURCE_ICON_TYPE;
}

GAME_SECTION(GetType___dupe3) dataSourceType_e DataSourceImageBuffer::GetType()
{
	return DATASOURCE_IMAGEBUFFER_TYPE;
}

GAME_SECTION(AbortLastRequest___dupe3) bool ConcreteIconDataSource::AbortLastRequest()
{
	return false;
}

GAME_SECTION(Update___dupe65) bool ConcreteIconDataSource::Update()
{
	return true;
}

GAME_SECTION(RequestData___dupe5) bool ConcreteDataSourceWidget3d::RequestData(HANDLE_ID handle)
{
	return false;
}

GAME_SECTION(AbortLastRequest___dupe4) bool ConcreteDataSourceWidget3d::AbortLastRequest()
{
	return false;
}

GAME_SECTION(GetData___dupe4) HudWidget *ConcreteDataSourceWidget3d::GetData()
{
	return 0;
}

GAME_SECTION(Update___dupe66) bool ConcreteDataSourceWidget3d::Update()
{
	return true;
}
