// src: RTTI .?AVCEconItemDescription@@, str "CEconItemDescription::Generate_ItemDesc()" @ 0xeb08f0 (client.dll:0x8ea180, 360 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
__declspec(dllimport) char* _V_strncat(char* pDest, const char* pSrc, size_t destBufferSize, int maxCharsToCopy);
}

class CVProfile {
public:
    __declspec(dllimport) void EnterScope(const char* pszName, int detailLevel, const char* pBudgetGroupName, bool bAssertAccounted, int budgetFlags);
    __declspec(dllimport) void ExitScope();

    uint8_t m_bField00[0x1020];
    int32_t m_nEnabled; // +0x1020
};
extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile;

extern uint32_t g_unDefaultDescSortKey; // src: client.dll:0xeade10

struct CEconItemDefDesc_8ea180 {
    uint8_t m_bField00[0x58];
    const char* m_pszDescToken; // +0x58
};

class IEconItemView_8ea180 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual CEconItemDefDesc_8ea180* GetStaticData(); // slot 11 (+0x58)
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual const char* GetCustomDesc();              // slot 21 (+0xa8)
};

class CEconItemDescription_8ea180 {
public:
    virtual ~CEconItemDescription_8ea180() {}
    virtual void v01();
    virtual void v02();
    virtual void AddLine(const char* pszText, uint32_t eColor, uint32_t nFlags, const char* pszMeta, uint32_t unSortKey); // slot 3 (+0x18)
    virtual void v04();
    virtual void AddLocalizedString(const void* pLoc, const char* pszToken, uint32_t eColor, uint32_t nFlags, const char* pszMeta, uint32_t unSortKey); // slot 5 (+0x28)

    // src: str "CEconItemDescription::Generate_ItemDesc()" (client.dll:0x8ea180, 360 B)
    void Generate_ItemDesc(const void* pLoc, IEconItemView_8ea180* pItem);
};

void CEconItemDescription_8ea180::Generate_ItemDesc(const void* pLoc, IEconItemView_8ea180* pItem) {
    bool bVProf = (g_VProfCurrentProfile.m_nEnabled != 0);
    if (bVProf) {
        g_VProfCurrentProfile.EnterScope("CEconItemDescription::Generate_ItemDesc()", 0, "Econ Description", false, 4);
    }

    const char* pszCustomDesc = pItem->GetCustomDesc();
    if (pszCustomDesc && pszCustomDesc[0] != '\0') {
        char szDesc[88];
        _V_strncpy(szDesc, "''", sizeof(szDesc));
        _V_strncat(szDesc, pszCustomDesc, sizeof(szDesc), -1);
        _V_strncat(szDesc, "''", sizeof(szDesc), -1);
        AddLine(szDesc, 1u, 0x404u, nullptr, g_unDefaultDescSortKey);
    } else {
        CEconItemDefDesc_8ea180* pDef = pItem->GetStaticData();
        if (pDef && pDef->m_pszDescToken) {
            AddLocalizedString(pLoc, pDef->m_pszDescToken, 1u, 4u, nullptr, g_unDefaultDescSortKey);
        }
    }

    if (bVProf) {
        g_VProfCurrentProfile.ExitScope();
    }
}
