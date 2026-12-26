// The constructor of CAssetModifier and the 55 factories that create one asset modifier each, server.dll and client.dll.
// src: RTTI (.?AVCAssetModifier@@ and its 55 derived classes); strings "style", "criteria", "modifier", "asset",
//      "minimum_priority", "isbetween"; layout and keys: see econ_asset_modifier_types.h.
// Built as one /GL source: the link removes the constructor's second parameter, which it does not read.
// Helper names here are guesses unless they are public SDK names (V_isspace, V_isalnum, MakeStringToken).
// flags: --profile valve --toolset 14.29.30148 -- /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include
#include <string.h>
#include "source2/tier0_memalloc.h"
#include "source2/choreo_event_ops_g15.h"
#include "source2/econ_asset_modifier_factory.h"
#include "source2/econ_asset_modifier_types.h"
#include "source2/econ_style_index.h"
#include "source2/interfaces/istringtokensystem.h"
#include "source2/tier1/keyvalues.h"

extern "C" __declspec(dllimport) const char* _V_StringAfterPrefix(const char* pszText, const char* pszPrefix); // src: imp:tier0.dll!_V_StringAfterPrefix

inline bool V_isspace(int c) {
    switch (c) {
    case ' ': case '\t': case '\n': case '\v': case '\f': case '\r':
        return true;
    default:
        return false;
    }
}
static void SkipWhitespace(const char*& p) {
    while (V_isspace(*p))
        p++;
}
static bool ParseToken(const char*& p, const char* pszToken) {
    const char* pStart = p;
    SkipWhitespace(p);
    p = _V_StringAfterPrefix(p, pszToken);
    if (p)
        return true;
    p = pStart;
    return false;
}
inline bool V_isupper(unsigned char c) { return c >= 'A' && c <= 'Z'; }
inline bool V_islower(unsigned char c) { return c >= 'a' && c <= 'z'; }
inline bool V_isdigit(unsigned char c) { return c >= '0' && c <= '9'; }
inline bool V_isalpha(unsigned char c) { return V_isupper(c) || V_islower(c); }
inline bool V_isalnum(unsigned char c) { return V_isalpha(c) || V_isdigit(c); }
static bool ParseName(const char*& p, char* pName, int64_t nMaxLength) {
    SkipWhitespace(p);
    int64_t n = 0;
    while (V_isalnum(*p) || *p == '_') {
        pName[n++] = *p++;
        if (n == nMaxLength - 1)
            break;
    }
    pName[n] = 0;
    return n > 0;
}
static bool ParseInt(const char*& p, int& nValue) {
    const char* pStart = p;
    nValue = strtol(p, const_cast<char**>(&p), 10);
    return pStart != p;
}

// "isbetween(name, low, high) && isbetween(name, low, high, first bit, last bit) ..."
// server.dll:0x998bb0, client.dll:0x8e5030 (1,584 B): real neighbour, does not match yet, no row.
// Open: at each whitespace loop shipped copies the text pointer before it reads the character, this source reads first.
int CAssetModifier::ParseConditions(const char* pszText, AssetModifierCondition_t* pConditions, int nMaxConditions) {
    if (!pszText || !*pszText)
        return 0;
    int nCount = 0;
    const char* p = pszText;
    while (ParseToken(p, "isbetween")) {
        char szName[256];
        int nMin, nMax;
        if (!ParseToken(p, "(") || !ParseName(p, szName, sizeof(szName)) || !ParseToken(p, ",") || !ParseInt(p, nMin) || !ParseToken(p, ",") || !ParseInt(p, nMax))
            return 0;
        int nMask = -1;
        int nShift = 0;
        if (ParseToken(p, ",")) {
            int nLastBit;
            if (!ParseInt(p, nShift) || !ParseToken(p, ",") || !ParseInt(p, nLastBit))
                return 0;
            nMask = (1 << (nLastBit - nShift + 1)) - 1;
        }
        if (!ParseToken(p, ")"))
            return 0;
        pConditions[nCount++] = AssetModifierCondition_t(MakeStringToken(szName), nMin, nMax, nMask, nShift);
        if (nCount >= nMaxConditions || !ParseToken(p, "&&"))
            break;
    }
    return nCount;
}

// server.dll:0x998680, client.dll:0x8e4b00 (1,325 B). The factories below pass the second argument; the link removes it.
static const uint32_t STYLE_TOKEN = 0x9b3fbadf; // MakeStringToken("style")

CAssetModifier::CAssetModifier(KeyValues* pKV, KeyValues*, bool bParseCriteria, int nMinPriority)
    : m_pConditions(nullptr), m_pKV(pKV->MakeCopy()), m_nMinPriority(nMinPriority) {
    if (!m_pKV)
        return;
    if (bParseCriteria) {
        int nCount = 0;
        AssetModifierCondition_t conditions[128];
        style_index_t unStyle = m_pKV->GetInt("style", INVALID_STYLE_INDEX);
        if (INVALID_STYLE_INDEX != unStyle)
            conditions[nCount++] = AssetModifierCondition_t(STYLE_TOKEN, unStyle, unStyle);
        const char* pszCriteria = m_pKV->GetString("criteria", nullptr);
        if (pszCriteria)
            nCount += ParseConditions(pszCriteria, &conditions[nCount], 128 - nCount);
        if (nCount > 0) {
            size_t nConditionsSize = nCount * sizeof(AssetModifierCondition_t);
            m_pConditions = (AssetModifierConditionList_t*)g_pMemAlloc->Alloc(sizeof(int) + nConditionsSize);
            m_pConditions->m_nCount = nCount;
            memcpy(m_pConditions->m_Conditions, conditions, nConditionsSize);
        }
    }
    m_sModifier = m_pKV->GetString("modifier", nullptr);
    m_sAsset = m_pKV->GetString("asset", nullptr);
    if (m_pKV->GetInt("minimum_priority"))
        m_nMinPriority = INT16_MIN;
}

template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CDefaultIdleExpresionModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CColorCorrectionMaterialOverrideModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CWaterMaterialOverrideModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CSkinChangeModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CNPCMaterialOverrideModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CNamedValueModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CArcanaLevelModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CTerrainParticleEffectModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CWeatherEffectModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CMapModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CAdditionalWearableModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CPortraitModifier_Game>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CEntityHealthBarModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CHealthBarModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CPetModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CStrangeControlPointModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CCursorPackModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CBuffModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CPortraitBackgroundMapModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CPortraitBackgroundParticleModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CPortraitBackgroundCameraModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CPortraitBackgroundLightModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CPortraitBackgroundModelModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CModelModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CWeatherModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CSoundscapeModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CHexModelModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CCustomKillEffectModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CResponseCriteriaModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CVersusScreenModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CLoadingScreenModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CHeroModelChangeModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CCourierFlyingModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CCourierModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CAbilityIconModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CInventoryIconModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CIconModifier_HeroMinimap>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CIconModifier_Hero>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CIconModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CEntityScaleModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CEntityClientsideModelModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CEntityModelModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CParticleCombined>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CParticleControlPointModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CParticleSnapshotModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CParticleCreateModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CParticleModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CChatWheelModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CSpeechModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CSoundModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CAbilityNameModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CHudSkinModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CAnnouncerPreviewModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CAnnouncerModifier>(KeyValues*, KeyValues*, bool, int);
template __declspec(dllexport) CAssetModifier* CreateAssetModifier<CActivityModifier>(KeyValues*, KeyValues*, bool, int);

// CChoreoEvent::AddTrack, server.dll:0xb037f0, client.dll:0xa386b0 (491 B): real neighbour, does not match yet, no row.
// It is the other shipped caller of the array constructor helper (server.dll:0x9bb80), which the constructor above expands
// for its 128 conditions. Open: shipped calls the helper for the inner array m_EdgeInfo[2], this source expands it.
// src: public Source SDK 2013 game/shared/choreoevent.cpp
CFlexAnimationTrack::CFlexAnimationTrack(CChoreoEventController* pEvent) : m_flMin(0.0f), m_flMax(0.0f) {
    m_Curves[0].m_pAccessor = this;
    m_Curves[1].m_pAccessor = this;
    m_pEvent = pEvent;
    m_bActive = false;
    m_bCombo = false;
    m_bServerSide = false;
    m_nFlexControllerIndexRaw[0] = m_nFlexControllerIndexRaw[1] = -1;
    m_nFlexControllerIndex[0] = m_nFlexControllerIndex[1] = -1;
    m_Curves[1].SetEdgeInfo(true, 0, 0.5f, true);
    m_Curves[1].SetEdgeInfo(false, 0, 0.5f, true);
}

CFlexAnimationTrack* CChoreoEventController::AddTrack(const char* pszControllerName) {
    CFlexAnimationTrack* pTrack = new CFlexAnimationTrack(this);
    pTrack->m_sName = pszControllerName;
    m_FlexAnimationTracks.AddToTail(pTrack);
    return pTrack;
}
