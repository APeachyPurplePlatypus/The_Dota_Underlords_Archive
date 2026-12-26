// src: RTTI + schema work/schemas/server.dll.json + .data -0x60 descriptors (6 legacy src=None server.dll
//      ClassOpsDispatch rows = 1,816 B: 5 x 319 B CDAC_Ability_* [Batrider_StickyNapalm 0x5e0,
//      DragonKnight_BreatheFire 0x5f0 with m_vStartPos +0x5e0, Medusa_StoneGaze 0x5e0, Treant_LeechSeed 0x5e0,
//      Lich_FrostShield 0x5e0; base ctor server.dll:0x0c9360] + 1 x 221 B CFuncTimescale 0x458 with all 5
//      exact schema fields [base ctor server.dll:0x7cfa00]; zero frozen-header edits, zero ODR).
// Canonical recipe: area=unattributed (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include <new>
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

inline void* __CRTDECL operator new(size_t nSize) { return g_pMemAlloc->Alloc(nSize); }

namespace ServerClassOpsG10 {

enum ClassOp_t {
    CLASSOP_NEW = 2,
    CLASSOP_DELETE = 3,
    CLASSOP_PLACEMENT_NEW = 4,
    CLASSOP_DESTRUCT = 5,
    CLASSOP_RUN = 6,
};

struct AbilityVecRaw {
    int32_t m_Size;
    void* m_pMemory;
    int32_t m_nAlloc;
    int32_t m_nGrow;
    AbilityVecRaw() {
        m_Size = 0;
        m_pMemory = nullptr;
        m_nAlloc = 0;
        m_nGrow = 0;
    }
};
static_assert(sizeof(AbilityVecRaw) == 0x18, "AbilityVecRaw size");

class CServerDACAbilityBase {
public:
    CServerDACAbilityBase();
    virtual void* GetSchemaBinding();
    virtual ~CServerDACAbilityBase();
    uint8_t m_AbilityBody[0x538 - 0x08]; // RULE-EXCEPTION: filler-member, opaque server CDAC_Ability state (sizeof 0x538)
};
static_assert(sizeof(CServerDACAbilityBase) == 0x538, "CServerDACAbilityBase size");

class CServerBaseEntityBase {
public:
    CServerBaseEntityBase();
    virtual void* GetSchemaBinding();
    virtual ~CServerBaseEntityBase();
    uint8_t m_BaseEntityBody[0x440 - 0x08]; // RULE-EXCEPTION: filler-member, opaque server CBaseEntity state (sizeof 0x440)
};
static_assert(sizeof(CServerBaseEntityBase) == 0x440, "CServerBaseEntityBase size");

template <typename T>
void* ClassOpsDispatch(int op, T* pObj) {
    switch (op) {
    case CLASSOP_NEW:
        return new T;
    case CLASSOP_DELETE:
        delete pObj;
        return reinterpret_cast<void*>(1);
    case CLASSOP_PLACEMENT_NEW:
        return ::new (pObj) T;
    case CLASSOP_DESTRUCT:
        pObj->~T();
        return reinterpret_cast<void*>(1);
    case CLASSOP_RUN:
        return pObj->GetSchemaBinding();
    }
    return nullptr;
}

} // namespace ServerClassOpsG10

// ---- 5 x 319 B CDAC_Ability_* (7 special CUtlVectors +0x538..+0x5e0) ----

class CDAC_Ability_Batrider_StickyNapalm : public ServerClassOpsG10::CServerDACAbilityBase {
public:
    ServerClassOpsG10::AbilityVecRaw m_Vecs[7]; // +0x538..+0x5e0
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Batrider_StickyNapalm() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Batrider_StickyNapalm() override;
};
static_assert(sizeof(CDAC_Ability_Batrider_StickyNapalm) == 0x5e0, "CDAC_Ability_Batrider_StickyNapalm size");

class CDAC_Ability_DragonKnight_BreatheFire : public ServerClassOpsG10::CServerDACAbilityBase {
public:
    ServerClassOpsG10::AbilityVecRaw m_Vecs[7]; // +0x538..+0x5e0
    float m_vStartPos[3];                       // +0x5e0 (schema: m_vStartPos)
    uint32_t m_nAlign5EC;                       // +0x5ec
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_DragonKnight_BreatheFire() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_DragonKnight_BreatheFire() override;
};
static_assert(offsetof(CDAC_Ability_DragonKnight_BreatheFire, m_vStartPos) == 0x5e0, "DragonKnight_BreatheFire::m_vStartPos");
static_assert(sizeof(CDAC_Ability_DragonKnight_BreatheFire) == 0x5f0, "CDAC_Ability_DragonKnight_BreatheFire size");

class CDAC_Ability_Medusa_StoneGaze : public ServerClassOpsG10::CServerDACAbilityBase {
public:
    ServerClassOpsG10::AbilityVecRaw m_Vecs[7]; // +0x538..+0x5e0
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Medusa_StoneGaze() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Medusa_StoneGaze() override;
};
static_assert(sizeof(CDAC_Ability_Medusa_StoneGaze) == 0x5e0, "CDAC_Ability_Medusa_StoneGaze size");

class CDAC_Ability_Treant_LeechSeed : public ServerClassOpsG10::CServerDACAbilityBase {
public:
    ServerClassOpsG10::AbilityVecRaw m_Vecs[7]; // +0x538..+0x5e0
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Treant_LeechSeed() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Treant_LeechSeed() override;
};
static_assert(sizeof(CDAC_Ability_Treant_LeechSeed) == 0x5e0, "CDAC_Ability_Treant_LeechSeed size");

class CDAC_Ability_Lich_FrostShield : public ServerClassOpsG10::CServerDACAbilityBase {
public:
    ServerClassOpsG10::AbilityVecRaw m_Vecs[7]; // +0x538..+0x5e0
    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CDAC_Ability_Lich_FrostShield() {}
    virtual void* GetSchemaBinding() override;
    virtual ~CDAC_Ability_Lich_FrostShield() override;
};
static_assert(sizeof(CDAC_Ability_Lich_FrostShield) == 0x5e0, "CDAC_Ability_Lich_FrostShield size");

// ---- 1 x 221 B CFuncTimescale (schema sizeof 0x458, all 5 exact fields) ----

class CFuncTimescale : public ServerClassOpsG10::CServerBaseEntityBase {
public:
    float m_flDesiredTimescale;    // +0x440 (schema)
    float m_flAcceleration;        // +0x444 (schema)
    float m_flMinBlendRate;        // +0x448 (schema)
    float m_flBlendDeltaMultiplier;// +0x44c (schema)
    bool m_isStarted;              // +0x450 (schema)
    uint8_t m_nAlign451[7];        // +0x451..+0x458

    // noinline: force-inline derived ctor into ClassOpsDispatch
    __forceinline CFuncTimescale()
        : m_flDesiredTimescale(1.0f)
        , m_flAcceleration(0.05f)
        , m_flMinBlendRate(0.1f)
        , m_flBlendDeltaMultiplier(3.0f)
        , m_isStarted(false)
    {}
    virtual void* GetSchemaBinding() override;
    virtual ~CFuncTimescale() override;
};
static_assert(offsetof(CFuncTimescale, m_flDesiredTimescale) == 0x440, "CFuncTimescale::m_flDesiredTimescale");
static_assert(offsetof(CFuncTimescale, m_flAcceleration) == 0x444, "CFuncTimescale::m_flAcceleration");
static_assert(offsetof(CFuncTimescale, m_flMinBlendRate) == 0x448, "CFuncTimescale::m_flMinBlendRate");
static_assert(offsetof(CFuncTimescale, m_flBlendDeltaMultiplier) == 0x44c, "CFuncTimescale::m_flBlendDeltaMultiplier");
static_assert(offsetof(CFuncTimescale, m_isStarted) == 0x450, "CFuncTimescale::m_isStarted");
static_assert(sizeof(CFuncTimescale) == 0x458, "CFuncTimescale size");

template void* ServerClassOpsG10::ClassOpsDispatch<CDAC_Ability_Batrider_StickyNapalm>(int, CDAC_Ability_Batrider_StickyNapalm*);    // server.dll:0x17fe80 (319 B)
template void* ServerClassOpsG10::ClassOpsDispatch<CDAC_Ability_DragonKnight_BreatheFire>(int, CDAC_Ability_DragonKnight_BreatheFire*); // server.dll:0x180e30 (319 B)
template void* ServerClassOpsG10::ClassOpsDispatch<CDAC_Ability_Medusa_StoneGaze>(int, CDAC_Ability_Medusa_StoneGaze*);              // server.dll:0x1851f0 (319 B)
template void* ServerClassOpsG10::ClassOpsDispatch<CDAC_Ability_Treant_LeechSeed>(int, CDAC_Ability_Treant_LeechSeed*);              // server.dll:0x185340 (319 B)
template void* ServerClassOpsG10::ClassOpsDispatch<CDAC_Ability_Lich_FrostShield>(int, CDAC_Ability_Lich_FrostShield*);              // server.dll:0x316520 (319 B)
template void* ServerClassOpsG10::ClassOpsDispatch<CFuncTimescale>(int, CFuncTimescale*);                                             // server.dll:0x846140 (221 B)
