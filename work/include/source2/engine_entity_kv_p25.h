#pragma once
// src: str "Cannot save KV3 text to a non-text buffer!";
//      verified against server.dll:0xb26cd0, 0xb4e0f0, 0xb50990, 0xb69ad0, 0xbd9a80 &
//                       client.dll:0xa547c0.
// Standalone Source 2 paired entity-system, KV3-text, GCSDK stat & Tier1 helper header
// (reads frozen entity_common.h, engine_entity_script_p24.h, engine_tier1_extra_p24.h,
//  tier1/utlbuffer.h 100% read-only; zero frozen-header edits, zero pad virtuals, zero shadow structs).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/entity_common.h"
#include "source2/engine_entity_script_p24.h"
#include "source2/engine_tier1_extra_p24.h"
#include "source2/tier1/utlbuffer.h"

// ---------------------------------------------------------------------------
// 1. CEntitySystem::AllocSymbolLocal (server:0xb26cd0 / client:0xa547c0; 86 B x2)
// ---------------------------------------------------------------------------
class CEntitySystemTreeOps : public CEntitySystem {
public:
    CUtlSymbolLarge* AllocSymbolLocal(CUtlSymbolLarge* pOut, const char* pszStr); // 86 B x2
};
static_assert(sizeof(CEntitySystemTreeOps) == sizeof(CEntitySystem), "CEntitySystemTreeOps size");

// ---------------------------------------------------------------------------
// 3. SaveKV3TextChecked (server:0xb69ad0; 53 B) — reuses frozen CUtlBuffer & CUtlStringUnit
// ---------------------------------------------------------------------------
extern bool SaveKV3TextImpl(const void* pKV3, GCSDK::CUtlStringUnit* pErrOut, CUtlBuffer* pBuf, int32_t nFlags); // src: server.dll:0xb69b10
bool SaveKV3TextChecked(const void* pKV3, GCSDK::CUtlStringUnit* pErrOut, CUtlBuffer* pBuf); // 53 B

// ---------------------------------------------------------------------------
// 4. Tier1 Symbol helper (server:0xbd9a80)
// ---------------------------------------------------------------------------
#pragma pack(push, 1)
struct CKVSymbolHandle {
    uint64_t m_nOwner;  // +0x00
    uint8_t m_nKind;    // +0x08
    uint16_t m_nSymbol; // +0x09

    const char* GetString() const; // 57 B
};
#pragma pack(pop)
static_assert(offsetof(CKVSymbolHandle, m_nSymbol) == 0x09, "CKVSymbolHandle::m_nSymbol");

extern uint8_t g_KVSymbolTable; // src: server.dll:0x125b010
extern const char* LookupKVSymbolString(void* pSymTab, const uint16_t* pSym); // src: server.dll:0xbe9550
