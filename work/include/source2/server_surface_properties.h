#pragma once
// src: RTTI (.?AVCGameSurfacePropertiesList@@ in server.dll, COL off=0x0);
//      str ("Parse error on %s: %s\n");
//      imp (tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log);
//      reads server_entities.h read-only.
// Standalone Source 2 server CGameSurfacePropertiesList engine header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

class ISurfacePropsRegistry {
public:
    virtual void Sp0(); virtual void Sp1(); virtual void Sp2();
    virtual void Sp3(); virtual void Sp4(); virtual void Sp5();
    virtual int32_t GetSurfaceCount(); // slot 6 (+0x30)
};

struct CSurfacePropsKVStorage {
    ~CSurfacePropsKVStorage(); // src: server.dll:0xb5bea0

    uint8_t m_OpaqueKV[0x630]; // +0x00..+0x630 // RULE-EXCEPTION: filler-member, opaque KeyValues3 parse buffer (0x630 B)
};
static_assert(sizeof(CSurfacePropsKVStorage) == 0x630, "CSurfacePropsKVStorage size");

struct CSurfacePropsParseBuffer {
    CSurfacePropsParseBuffer(const char* pszPath); // src: server.dll:0xbce830

    CUtlStringOwned m_ErrorMsg;       // +0x00
    CSurfacePropsKVStorage m_Storage; // +0x08..+0x638
};
static_assert(sizeof(CSurfacePropsParseBuffer) == 0x638, "CSurfacePropsParseBuffer size");

extern int32_t g_nSurfacePropsLogChannel; // src: server.dll:0x127ebec

class CGameSurfacePropertiesList;
bool Server_SurfacePropsParse(CGameSurfacePropertiesList* pSelf, CSurfacePropsParseBuffer* pBuf, ISurfacePropsRegistry* pRegistry); // src: server.dll:0xbceb60

// ---- CGameSurfacePropertiesList (server.dll engine surface properties table) ----
class CGameSurfacePropertiesList {
public:
    virtual ~CGameSurfacePropertiesList();

    void LoadFromFile(ISurfacePropsRegistry* pRegistry); // server.dll:0x753760 (215 B)

    uint8_t m_Opaque08[0x08]; // +0x08..+0x10 // RULE-EXCEPTION: filler-member, opaque non-schema header before m_pszFileName (+0x10)
    const char* m_pszFileName;// +0x10
    int32_t m_nSurfaceCount;  // +0x18
};
static_assert(offsetof(CGameSurfacePropertiesList, m_pszFileName) == 0x10, "CGameSurfacePropertiesList::m_pszFileName");
static_assert(offsetof(CGameSurfacePropertiesList, m_nSurfaceCount) == 0x18, "CGameSurfacePropertiesList::m_nSurfaceCount");
