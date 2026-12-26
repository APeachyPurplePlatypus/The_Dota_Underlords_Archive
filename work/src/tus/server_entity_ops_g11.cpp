// src: RTTI + schema work/schemas/server.dll.json (2 legacy src=None server.dll 242 B rows = 484 B:
//      CCommentaryAuto [sizeof 0x4b8, 3 schema CEntityIOOutput fields]: 0x810f40 scalar deleting dtor;
//      CTimerEntity [sizeof 0x4d8, 3 schema CEntityIOOutput fields + 7 schema scalars]: 0x889700 scalar
//      deleting dtor; zero frozen-header edits, zero ODR).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include <new>
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

namespace EntityOutputDtorSupport {

struct CEntityOutputActionList {
    void* m_pData;     // +0x00 (+0x18 in CEntityIOOutput)
    uint16_t m_nCount; // +0x08 (+0x20 in CEntityIOOutput)
    uint16_t m_nFlags; // +0x0a (+0x22 in CEntityIOOutput)
    uint32_t m_nPad0C; // +0x0c (+0x24 in CEntityIOOutput)

    ~CEntityOutputActionList() {
        if (m_nFlags & 1) {
            g_pMemAlloc->Free(m_pData);
            m_nFlags &= static_cast<uint16_t>(~1u);
        }
        m_pData = nullptr;
        m_nCount = 0;
    }
};
static_assert(sizeof(CEntityOutputActionList) == 0x10, "CEntityOutputActionList size");

class CEntityIOOutputBase {
public:
    virtual void* GetDesc() const;
    uint8_t m_Header[0x10];            // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque CEntityIOOutput descriptor storage (+0x08..+0x18)
    CEntityOutputActionList m_Actions; // +0x18..+0x28
};
static_assert(sizeof(CEntityIOOutputBase) == 0x28, "CEntityIOOutputBase size");

class CBaseEntityOutputBase {
public:
    CBaseEntityOutputBase();
    virtual void* GetSchemaBinding();
    virtual ~CBaseEntityOutputBase(); // server.dll:0x7d01c0
    uint8_t m_BaseEntityBody[0x440 - 0x08]; // RULE-EXCEPTION: filler-member, opaque server CBaseEntity state (sizeof 0x440)
};
static_assert(sizeof(CBaseEntityOutputBase) == 0x440, "CBaseEntityOutputBase size");

} // namespace EntityOutputDtorSupport

// 1. server.dll:0x810f40 (??_G 242 B) — schema CCommentaryAuto (0x4b8)
class CCommentaryAuto : public EntityOutputDtorSupport::CBaseEntityOutputBase {
public:
    EntityOutputDtorSupport::CEntityIOOutputBase m_OnCommentaryNewGame;          // +0x440 (schema)
    EntityOutputDtorSupport::CEntityIOOutputBase m_OnCommentaryMidGame;          // +0x468 (schema)
    EntityOutputDtorSupport::CEntityIOOutputBase m_OnCommentaryMultiplayerSpawn; // +0x490 (schema)

    CCommentaryAuto() {}
    virtual void* GetSchemaBinding() override;
};
static_assert(offsetof(CCommentaryAuto, m_OnCommentaryNewGame) == 0x440, "CCommentaryAuto::m_OnCommentaryNewGame");
static_assert(offsetof(CCommentaryAuto, m_OnCommentaryMidGame) == 0x468, "CCommentaryAuto::m_OnCommentaryMidGame");
static_assert(offsetof(CCommentaryAuto, m_OnCommentaryMultiplayerSpawn) == 0x490, "CCommentaryAuto::m_OnCommentaryMultiplayerSpawn");
static_assert(sizeof(CCommentaryAuto) == 0x4b8, "CCommentaryAuto size");

// 2. server.dll:0x889700 (??_G 242 B) — schema CTimerEntity (0x4d8)
class CTimerEntity : public EntityOutputDtorSupport::CBaseEntityOutputBase {
public:
    EntityOutputDtorSupport::CEntityIOOutputBase m_OnTimer;     // +0x440 (schema)
    EntityOutputDtorSupport::CEntityIOOutputBase m_OnTimerHigh; // +0x468 (schema)
    EntityOutputDtorSupport::CEntityIOOutputBase m_OnTimerLow;  // +0x490 (schema)
    int32_t m_iDisabled;                                        // +0x4b8 (schema)
    float m_flInitialDelay;                                     // +0x4bc (schema)
    float m_flRefireTime;                                       // +0x4c0 (schema)
    bool m_bUpDownState;                                        // +0x4c4 (schema)
    uint8_t m_nAlign4C5[3];                                     // +0x4c5..+0x4c8
    int32_t m_iUseRandomTime;                                   // +0x4c8 (schema)
    float m_flLowerRandomBound;                                 // +0x4cc (schema)
    float m_flUpperRandomBound;                                 // +0x4d0 (schema)
    uint32_t m_nAlign4D4;                                       // +0x4d4

    CTimerEntity() {}
    virtual void* GetSchemaBinding() override;
};
static_assert(offsetof(CTimerEntity, m_OnTimer) == 0x440, "CTimerEntity::m_OnTimer");
static_assert(offsetof(CTimerEntity, m_OnTimerLow) == 0x490, "CTimerEntity::m_OnTimerLow");
static_assert(offsetof(CTimerEntity, m_iDisabled) == 0x4b8, "CTimerEntity::m_iDisabled");
static_assert(offsetof(CTimerEntity, m_flUpperRandomBound) == 0x4d0, "CTimerEntity::m_flUpperRandomBound");
static_assert(sizeof(CTimerEntity) == 0x4d8, "CTimerEntity size");

CCommentaryAuto* ConstructCommentaryAuto(void* pMem) { return ::new (pMem) CCommentaryAuto(); }
CTimerEntity* ConstructTimerEntity(void* pMem) { return ::new (pMem) CTimerEntity(); }
