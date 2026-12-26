// src: str "maxLevelToBuy" / "personalityGroup" / "underlords" / "keywords" / "talents" / "names" / "description" (host.dll:0x1ba470, 1757 B)
// src: guess - loads a DAC bot personality definition from KeyValues3
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

extern "C" __declspec(dllimport) double __cdecl V_atofloat64(const char* pszString);
extern int LookupUnitKeyword(const char* pszName);

struct CKV3MemberName {
    uint32_t m_nHash;
    const char* m_pszName;

    CKV3MemberName(uint32_t nHash, const char* pszName) : m_nHash(nHash), m_pszName(pszName) {}
};

struct KeyValues3 {
    uint64_t m_bStandalone : 1;
    uint64_t m_bHasMeta : 1;
    uint64_t m_nTypeEx : 8;
    uint64_t m_nFlags : 16;
    uint64_t m_nClusterIndex : 6;
    uint64_t m_nArraySubType : 5;
    uint64_t m_nHighRest : 27;
    union {
        bool m_bValue;
        int64_t m_nInt64;
        double m_flDouble;
        uint64_t m_nValue;
        char m_szShortString[8];
    };

    uint8_t GetType() const { return static_cast<uint8_t>(m_nTypeEx & 0x0f); }
    const char* GetString(const char* pszDefault = "") const;
    int GetArrayLength() const;
    KeyValues3* GetArrayElement(int nIndex);
    KeyValues3* FindMember(const CKV3MemberName& name, int* pHint);
    bool GetMemberBool(const CKV3MemberName& name, bool bDefault);
    int GetMemberInt(const CKV3MemberName& name, int nDefault);
    const char* GetMemberString(const CKV3MemberName& name, const char* pszDefault);

    KeyValues3* FindMember(uint32_t nHash, const char* pszName) {
        int nHint = -1;
        return FindMember(CKV3MemberName(nHash, pszName), &nHint);
    }

    int GetInt(int nDefault = 0) const {
        uint8_t eType = GetType();
        if (eType == 2) {
            return static_cast<int>(m_bValue);
        }
        if (eType == 3) {
            return static_cast<int>(static_cast<int32_t>(m_nInt64));
        }
        if (eType == 4) {
            return static_cast<int>(static_cast<uint32_t>(m_nValue));
        }
        if (eType == 5) {
            return static_cast<int>(m_flDouble);
        }
        if (eType == 6) {
            return static_cast<int>(V_atofloat64(GetString("")));
        }
        return nDefault;
    }
};
static_assert(sizeof(KeyValues3) == 0x10, "KeyValues3 size");

class IDACDefLoaderContext {
public:
    virtual const char* GetName() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void SetID(int64_t nID) = 0;
};

struct DACBotPersonalityDef_t {
    void* m_vtable;                         // +0x00
    int32_t m_nID;                          // +0x08
    int32_t m_nPersonalityGroup;            // +0x0c
    const char* m_pszName;                  // +0x10
    bool m_bIsStub;                         // +0x18
    bool m_bIsStreetfight;                  // +0x19
    CUtlVector<uint8_t> m_vecUnderlords;    // +0x20
    bool m_bSellObsolete;                   // +0x38
    int32_t m_nMaxLevelToBuy;               // +0x3c
    int32_t m_nMaxTierForLevel3;            // +0x40
    CUtlVector<int32_t> m_vecUnused0;       // +0x48
    CUtlVector<int32_t> m_vecKeywords;      // +0x60
    CUtlVector<const char*> m_vecTalents;   // +0x78
    CUtlVector<const char*> m_vecNames;     // +0x90
    int64_t m_nReserved0;                   // +0xa8
    int64_t m_nReserved1;                   // +0xb0
    int64_t m_nReserved2;                   // +0xb8
    int64_t m_nReserved3;                   // +0xc0
    int64_t m_nReserved4;                   // +0xc8
    int64_t m_nReserved5;                   // +0xd0
    int64_t m_nReserved6;                   // +0xd8
    int64_t m_nReserved7;                   // +0xe0
    CUtlString m_strDescription;            // +0xe8
    KeyValues3* m_pKV;                      // +0xf0

    bool LoadFromKV3(KeyValues3* pKV, IDACDefLoaderContext* pCtx);
};
static_assert(offsetof(DACBotPersonalityDef_t, m_vecUnderlords) == 0x20, "m_vecUnderlords");
static_assert(offsetof(DACBotPersonalityDef_t, m_vecKeywords) == 0x60, "m_vecKeywords");
static_assert(offsetof(DACBotPersonalityDef_t, m_vecTalents) == 0x78, "m_vecTalents");
static_assert(offsetof(DACBotPersonalityDef_t, m_vecNames) == 0x90, "m_vecNames");
static_assert(offsetof(DACBotPersonalityDef_t, m_strDescription) == 0xe8, "m_strDescription");
static_assert(offsetof(DACBotPersonalityDef_t, m_pKV) == 0xf0, "m_pKV");

bool DACBotPersonalityDef_t::LoadFromKV3(KeyValues3* pKV, IDACDefLoaderContext* pCtx) {
    m_pszName = pCtx->GetName();
    m_nID = pKV->GetMemberInt(CKV3MemberName(0x18be5e5fu, "id"), 0);
    pCtx->SetID(m_nID);
    m_pKV = pKV;

    m_nMaxLevelToBuy = pKV->GetMemberInt(CKV3MemberName(0xbcd2a935u, "maxLevelToBuy"), m_nMaxLevelToBuy);
    m_nMaxTierForLevel3 = pKV->GetMemberInt(CKV3MemberName(0xed88b26du, "maxTierForLevel3"), m_nMaxTierForLevel3);
    m_nPersonalityGroup = pKV->GetMemberInt(CKV3MemberName(0xce34588du, "personalityGroup"), m_nPersonalityGroup);
    m_bSellObsolete = pKV->GetMemberBool(CKV3MemberName(0xd6775487u, "sellObsolete"), m_bSellObsolete);
    m_bIsStub = pKV->GetMemberBool(CKV3MemberName(0x09956fdeu, "isStub"), m_bIsStub);
    m_bIsStreetfight = pKV->GetMemberBool(CKV3MemberName(0x697303d7u, "isStreetfight"), m_bIsStreetfight);

    KeyValues3* pUnderlords = pKV->FindMember(0x41eea3c9u, "underlords");
    if (pUnderlords) {
        for (int i = 0; i < pUnderlords->GetArrayLength(); ++i) {
            uint8_t nUnderlord = static_cast<uint8_t>(pUnderlords->GetArrayElement(i)->GetInt(0));
            m_vecUnderlords.AddToTail(nUnderlord);
        }
    }

    KeyValues3* pKeywords = pKV->FindMember(0x8c188240u, "keywords");
    if (pKeywords) {
        for (int i = 0; i < pKeywords->GetArrayLength(); ++i) {
            int nKeyword = LookupUnitKeyword(pKeywords->GetArrayElement(i)->GetString(""));
            m_vecKeywords.AddToTail(nKeyword);
        }
    }

    KeyValues3* pTalents = pKV->FindMember(0x511acb38u, "talents");
    if (pTalents) {
        for (int i = 0; i < pTalents->GetArrayLength(); ++i) {
            m_vecTalents.AddToTail(pTalents->GetArrayElement(i)->GetString(""));
        }
    }

    KeyValues3* pNames = pKV->FindMember(0x06ec1c0du, "names");
    if (pNames) {
        for (int i = 0; i < pNames->GetArrayLength(); ++i) {
            m_vecNames.AddToTail(pNames->GetArrayElement(i)->GetString(""));
        }
    }

    m_strDescription = pKV->GetMemberString(CKV3MemberName(0x9d7a9548u, "description"), "UNKNOWN");
    return true;
}
