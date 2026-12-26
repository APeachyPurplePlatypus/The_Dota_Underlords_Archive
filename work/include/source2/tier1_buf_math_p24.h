#pragma once
// src: public/tier1/utlvector.h, public/mathlib/mathlib.h;
//      imp:tier0.dll!V_cosf, imp:tier0.dll!V_sinf, imp:tier0.dll!AssertMsg_ConditionFailed;
//      verified against server.dll:0xb3d8b0, 0xb10080, 0xb51910 &
//                       client.dll:0xa6f020, 0xa44850, 0xa9ac40.
// Standalone Source 2 Tier1 vector, mathlib polar & GCSDK handler-lookup header
// (reads frozen tier1/utlvector.h, mathlib_vmatrix.h 100% read-only;
//  zero frozen-header edits, zero shadow structs, zero opaque filler).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"
#include "source2/mathlib_vmatrix.h"

extern "C" {
__declspec(dllimport) float V_sinf(float x); // src: imp:tier0.dll!V_sinf
__declspec(dllimport) bool AssertMsg_ConditionFailed(const void* pAssertLoc, const char* pMsg, ...); // src: imp:tier0.dll!AssertMsg_ConditionFailed
}

// ---------------------------------------------------------------------------
// 1. CUtlVector<T>::EnsureCapacity for 24-byte element (server:0xb3d8b0 / client:0xa6f020; 107 B x2)
// ---------------------------------------------------------------------------
struct CUtlVectorEntry24 {
    void* m_pKey;
    void* m_pValue;
    void* m_pOwner;
};
static_assert(sizeof(CUtlVectorEntry24) == 0x18, "CUtlVectorEntry24 size");

class CUtlVectorEntry24Ops : public CUtlVector<CUtlVectorEntry24> {
public:
    void EnsureEntryCapacity(int nNum); // 107 B x2
};
static_assert(sizeof(CUtlVectorEntry24Ops) == sizeof(CUtlVector<CUtlVectorEntry24>), "CUtlVectorEntry24Ops size");

// ---------------------------------------------------------------------------
// 2. Polar coordinate evaluation (server:0xb10080 / client:0xa44850; 160 B x2, exact-refs)
// ---------------------------------------------------------------------------
struct PolarCoord2D_t {
    float m_flAngleDeg; // +0x00
    float m_flRadius;   // +0x04
};
static_assert(sizeof(PolarCoord2D_t) == 0x08, "PolarCoord2D_t size");

Vector2D& EvalPolarCoordScaled(const PolarCoord2D_t* pCoords, Vector2D& vOut, int nIndex, float flScale); // 160 B x2, exact-refs

// ---------------------------------------------------------------------------
// 3. GCSDK FindMsgHandlerById (server:0xb51910 / client:0xa9ac40; 138 B x2)
// ---------------------------------------------------------------------------
namespace GCSDK {

struct CMsgHandlerEntry {
    int32_t m_nMsgID;  // +0x00
    int32_t m_nFlags;  // +0x04
    void* m_pContext;  // +0x08
    void* m_pHandler;  // +0x10
    void* m_pSchema;   // +0x18
    void* m_pFactory;  // +0x20
    void* m_pUserData; // +0x28
};
static_assert(offsetof(CMsgHandlerEntry, m_pHandler) == 0x10, "CMsgHandlerEntry::m_pHandler");
static_assert(sizeof(CMsgHandlerEntry) == 0x30, "CMsgHandlerEntry size");

extern bool g_bMsgHandlerTableDirty;            // src: server.dll:0x12540b8
extern uint8_t g_MsgHandlerAssertLoc;           // src: server.dll:0xc71b00
extern int32_t g_nMsgHandlerCount;              // src: server.dll:0x1254098
extern CMsgHandlerEntry* g_pMsgHandlerEntries;  // src: server.dll:0x12540a0

void* FindMsgHandlerById(int32_t nMsgID); // 138 B x2

} // namespace GCSDK
