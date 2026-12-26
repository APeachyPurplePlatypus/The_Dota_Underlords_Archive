#pragma once
// src: RTTI (.?AVDelayedSchemaData_HTTPResponseData@@, .?AVIDelayedSchemaData@@ in server.dll & client.dll);
//      imp:tier0.dll!g_pMemAlloc; disasm server.dll:0x9c1320 & client.dll:0x9195d0 (107 B x2 = 214 B, exact-refs).
// Canonical Source 2 DelayedSchemaData_HTTPResponseData header (reads frozen tier0_memalloc.h read-only).

// Names: public TF2 econ_item_system.h (IDelayedSchemaData, InitializeSchema, m_nExpectedVersion).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "tier0_memalloc.h"
#include "tier1/utlbuffer.h"

class CEconItemSchema;
class ISteamHTTP;

class IDelayedSchemaData {
public:
    virtual ~IDelayedSchemaData() {}
    virtual bool InitializeSchema(CEconItemSchema* pItemSchema) = 0; // slot 1

protected:
    // public TF2 name and signature; expanded in the override
    bool InitializeSchemaInternal(CEconItemSchema* pItemSchema, CUtlBuffer& bufRawData, bool bInitAsBinary, uint32_t nExpectedVersion);
};

class DelayedSchemaData_HTTPResponseData : public IDelayedSchemaData {
public:
    DelayedSchemaData_HTTPResponseData();
    // public TF2 form; expanded in CGCUpdateItemSchema::OnHTTPCompleted, server.dll:0x9c18d1
    DelayedSchemaData_HTTPResponseData(ISteamHTTP* pHTTP, uint32_t hRequest, uint32_t unBodySize, uint32_t nExpectedVersion);
    ~DelayedSchemaData_HTTPResponseData() override = default;     // src: server.dll:0x9c1320, client.dll:0x9195d0
    bool InitializeSchema(CEconItemSchema* pItemSchema) override; // src: server.dll:0x9c1160, client.dll:0x919410

    bool m_bValid;               // +0x08 guess: name
    CUtlBuffer m_bufRawData;     // +0x10..+0x50
    uint32_t m_nExpectedVersion; // +0x50
};
static_assert(offsetof(DelayedSchemaData_HTTPResponseData, m_bufRawData) == 0x10, "m_bufRawData offset");
static_assert(offsetof(DelayedSchemaData_HTTPResponseData, m_nExpectedVersion) == 0x50, "m_nExpectedVersion offset");
static_assert(sizeof(DelayedSchemaData_HTTPResponseData) == 0x58, "DelayedSchemaData_HTTPResponseData size");
