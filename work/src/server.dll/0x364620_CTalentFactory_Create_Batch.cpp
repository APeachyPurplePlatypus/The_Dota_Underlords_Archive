// src: RTTI|schema (`work/schemas/server.dll.json`, `work/include/source2/server_dac_talent.h`;
//                   11 x 112 B `CTalentFactory<T>::Create` factories in server.dll + `CBloodPriceTalent` @ 0x3667b0 + `CDAC_Talent` @ 0x3674a0:
//                   `CHobgenFirebombTalent` @ 0x364620, `CRandomManaStartCombatTalent` @ 0x3658a0,
//                   `CDeepCutsTalent` @ 0x365ad0, `CBloodPriceTalent` @ 0x3667b0,
//                   `CMartyrsBoonTalent` @ 0x366aa0, `CGiveItemTalent` @ 0x366c50,
//                   `CRecruiterTalent` @ 0x367180, `CSmugglerTalent` @ 0x3671f0,
//                   `CCheapSmugglerTalent` @ 0x367260, `CHigherClassOfCriminalTalent` @ 0x3672d0,
//                   `CCheapHigherClassOfCriminalTalent` @ 0x367340,
//                   `CCheapFriendsAndFamilyDiscountTalent2` @ 0x3673b0,
//                   `CDAC_Talent` @ 0x3674a0)
// Recipe: game area, --toolset 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include <new>

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/tier1/utlstring.h"
#include "../../include/source2/tier1/utlvector.h"

class KeyValues;
namespace DACTalentDetail { struct CTalentDefInfo; }

class CDAC_Talent {
public:
    virtual ~CDAC_Talent();

    struct TalentAutoApply_t {
        int32_t m_nAutoApplyTeam = 3;                  // +0x08 (default 3)
        bool m_bAffectsRandomUnit = false;             // +0x0c
        bool m_bAutoApplyModifier = false;             // +0x0d
        bool m_bApplyAfterKeywords = true;             // +0x0e (default true)
        bool m_bAffectsUnderlord = false;              // +0x0f
    } m_AutoApply;
    CUtlString m_strAutoApplyModifierName;             // +0x10
    CUtlVector<int32_t> m_vecAffectedKeywords;         // +0x18
    CUtlVector<int32_t> m_vecAffectedEntIndices;       // +0x30
    uint8_t m_nPlayerSlot;                             // +0x48
    int32_t m_nTeam;                                   // +0x4c
    bool m_bForceActive;                               // +0x50
    uint32_t m_uItemDef;                               // +0x54
    KeyValues* m_pTalentKV;                            // +0x58
    DACTalentDetail::CTalentDefInfo* m_pDef;           // +0x60

    CDAC_Talent()
        : m_nPlayerSlot(0),
          m_uItemDef(0),
          m_pTalentKV(nullptr),
          m_pDef(nullptr) {
        m_bForceActive = false;
    }
};
static_assert(offsetof(CDAC_Talent, m_strAutoApplyModifierName) == 0x10, "CDAC_Talent::m_strAutoApplyModifierName");
static_assert(offsetof(CDAC_Talent, m_vecAffectedKeywords) == 0x18, "CDAC_Talent::m_vecAffectedKeywords");
static_assert(offsetof(CDAC_Talent, m_vecAffectedEntIndices) == 0x30, "CDAC_Talent::m_vecAffectedEntIndices");
static_assert(offsetof(CDAC_Talent, m_nPlayerSlot) == 0x48, "CDAC_Talent::m_nPlayerSlot");
static_assert(offsetof(CDAC_Talent, m_nTeam) == 0x4c, "CDAC_Talent::m_nTeam");
static_assert(offsetof(CDAC_Talent, m_bForceActive) == 0x50, "CDAC_Talent::m_bForceActive");
static_assert(offsetof(CDAC_Talent, m_uItemDef) == 0x54, "CDAC_Talent::m_uItemDef");
static_assert(offsetof(CDAC_Talent, m_pTalentKV) == 0x58, "CDAC_Talent::m_pTalentKV");
static_assert(offsetof(CDAC_Talent, m_pDef) == 0x60, "CDAC_Talent::m_pDef");
static_assert(sizeof(CDAC_Talent) == 0x68, "CDAC_Talent");

class CHobgenFirebombTalent : public CDAC_Talent {
public:
    ~CHobgenFirebombTalent() override;
};
class CRandomManaStartCombatTalent : public CDAC_Talent {
public:
    ~CRandomManaStartCombatTalent() override;
};
class CDeepCutsTalent : public CDAC_Talent {
public:
    ~CDeepCutsTalent() override;
};
class CBloodPriceTalent : public CDAC_Talent {
public:
    int32_t m_nHealthCost; // +0x68
    int32_t m_nReserved;   // +0x6c
    ~CBloodPriceTalent() override;
};
static_assert(sizeof(CBloodPriceTalent) == 0x70, "CBloodPriceTalent");
class CMartyrsBoonTalent : public CDAC_Talent {
public:
    ~CMartyrsBoonTalent() override;
};
class CGiveItemTalent : public CDAC_Talent {
public:
    ~CGiveItemTalent() override;
};
class CRecruiterTalent : public CDAC_Talent {
public:
    ~CRecruiterTalent() override;
};
class CSmugglerTalent : public CDAC_Talent {
public:
    ~CSmugglerTalent() override;
};
class CCheapSmugglerTalent : public CDAC_Talent {
public:
    ~CCheapSmugglerTalent() override;
};
class CHigherClassOfCriminalTalent : public CDAC_Talent {
public:
    ~CHigherClassOfCriminalTalent() override;
};
class CCheapHigherClassOfCriminalTalent : public CDAC_Talent {
public:
    ~CCheapHigherClassOfCriminalTalent() override;
};
class CCheapFriendsAndFamilyDiscountTalent2 : public CDAC_Talent {
public:
    ~CCheapFriendsAndFamilyDiscountTalent2() override;
};

template <typename T>
class CTalentFactory {
public:
    virtual CDAC_Talent* Create() {
        void* pMem = g_pMemAlloc->Alloc(sizeof(T));
        return pMem ? ::new (pMem) T : nullptr;
    }
};

template class CTalentFactory<CHobgenFirebombTalent>;
template class CTalentFactory<CRandomManaStartCombatTalent>;
template class CTalentFactory<CDeepCutsTalent>;
template class CTalentFactory<CBloodPriceTalent>;
template class CTalentFactory<CMartyrsBoonTalent>;
template class CTalentFactory<CGiveItemTalent>;
template class CTalentFactory<CRecruiterTalent>;
template class CTalentFactory<CSmugglerTalent>;
template class CTalentFactory<CCheapSmugglerTalent>;
template class CTalentFactory<CHigherClassOfCriminalTalent>;
template class CTalentFactory<CCheapHigherClassOfCriminalTalent>;
template class CTalentFactory<CCheapFriendsAndFamilyDiscountTalent2>;
template class CTalentFactory<CDAC_Talent>;
