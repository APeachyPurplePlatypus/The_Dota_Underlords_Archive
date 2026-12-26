#pragma once
// src: RTTI (.?AVCCommentaryViewPosition@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CCommentaryViewPosition 0x6a8 [0 fields], base CSprite 0x6a8);
//      str ("materials/sprites/redglow1.vmat", "precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_sprite.h read-only.
// Standalone Source 2 server CCommentaryViewPosition header.

#include <stddef.h>
#include <stdint.h>

#include "server_sprite.h"

namespace CommentaryViewPosDetail {

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* pszPath); // src: imp:tier0.dll!V_GetFileExtension
__declspec(dllimport) void Warning(const char* pMsg, ...);                 // src: imp:tier0.dll!Warning
}

class IMaterialPrecacheContext {
public:
    virtual void PcV0(); virtual void PcV1();
    virtual void AddMaterial(const char* pszPath); // slot 2 (+0x10)
};

struct CEntityPrecacheArg {
    uint64_t m_nArg00;                      // +0x00
    uint64_t m_nArg08;                      // +0x08
    IMaterialPrecacheContext* m_pContext;   // +0x10
};
static_assert(offsetof(CEntityPrecacheArg, m_pContext) == 0x10, "CEntityPrecacheArg::m_pContext");

struct CEntityPrecacheFallback {
    uint64_t m_nField00;                    // +0x00
    IMaterialPrecacheContext* m_pDefaultCtx;// +0x08
};
static_assert(offsetof(CEntityPrecacheFallback, m_pDefaultCtx) == 0x08, "CEntityPrecacheFallback::m_pDefaultCtx");

extern CEntityPrecacheFallback* g_pPrecacheFallback; // src: server.dll:0x12538a0

} // namespace CommentaryViewPosDetail

// ---- CCommentaryViewPosition (schema server.dll.json: sizeof 0x6a8, 0 fields, base CSprite 0x6a8) ----
class CCommentaryViewPosition : public CSprite {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7, server.dll:0x80a4b0
    void Precache(CommentaryViewPosDetail::CEntityPrecacheArg* pArg); // server.dll:0x80a5b0 (86 B)
};
static_assert(sizeof(CCommentaryViewPosition) == 0x6a8, "CCommentaryViewPosition size");
