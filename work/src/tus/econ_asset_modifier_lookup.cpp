// Lookups in the asset modifiers of an item definition by modifier class, one instance for each class.
// src: each function expands the type number of one class, the same static and the same per-class global as slot 2 (GetType) of the class.
// Link-time group: the per-class number is stored after the root of the map is loaded. Only a whole-program build knows that no pointer
// refers to that number, so the functions are linked beside GetType of their classes.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/econ_item_def.h"

int CActivityModifier::s_nType;
int CEntityModelModifier::s_nType;
int CMapModifier::s_nType;
int CModelModifier::s_nType;
int CParticleCreateModifier::s_nType;
int CParticleModifier::s_nType;
int CSkinChangeModifier::s_nType;
int CSoundModifier::s_nType;
int CWeatherModifier::s_nType;

IMPLEMENT_ASSET_MODIFIER_TYPE(CActivityModifier)
IMPLEMENT_ASSET_MODIFIER_TYPE(CEntityModelModifier)
IMPLEMENT_ASSET_MODIFIER_TYPE(CMapModifier)
IMPLEMENT_ASSET_MODIFIER_TYPE(CModelModifier)
IMPLEMENT_ASSET_MODIFIER_TYPE(CParticleCreateModifier)
IMPLEMENT_ASSET_MODIFIER_TYPE(CParticleModifier)
IMPLEMENT_ASSET_MODIFIER_TYPE(CSkinChangeModifier)
IMPLEMENT_ASSET_MODIFIER_TYPE(CSoundModifier)
IMPLEMENT_ASSET_MODIFIER_TYPE(CWeatherModifier)

// server.dll:0x9ad6b0, client.dll:0x905db0 (359 B)
const char* CEconItemDefinition::GetReplacementEntityModel(const char* pszModelName) const {
    const CAssetModifierContainer::ModifierList_t* pModifiers = m_pVisuals->m_AssetModifiers.GetModifiers<CEntityModelModifier>();
    if (pModifiers) {
        for (int i = 0; i < pModifiers->Count(); ++i) {
            const CAssetModifier* pModifier = pModifiers->IsValidIndex(i) ? pModifiers->Element(i) : nullptr;
            if (pModifier && pModifier->MatchesAssetName(pszModelName))
                return pModifier->m_sModifier.Get();
        }
    }
    return nullptr;
}

template const CModelModifier* GetFirstAssetModifier<CModelModifier>(const CEconItemDefinition*);           // client.dll:0x1ff400 (277 B)
template const CActivityModifier* GetFirstAssetModifier<CActivityModifier>(const CEconItemDefinition*);     // client.dll:0x1ff6b0 (277 B)
template const CSkinChangeModifier* GetFirstAssetModifier<CSkinChangeModifier>(const CEconItemDefinition*); // client.dll:0x1ff7d0 (277 B)
template const CMapModifier* GetFirstAssetModifier<CMapModifier>(const CEconItemDefinition*);               // client.dll:0x6ae360 (277 B)
template const CWeatherModifier* GetFirstAssetModifier<CWeatherModifier>(const CEconItemDefinition*);       // client.dll:0x6ae480 (277 B)

template const CSoundModifier* FindAssetModifier<CSoundModifier>(const CEconItemDefinition*, const char*);       // client.dll:0x18fc80 (387 B)
template const CParticleModifier* FindAssetModifier<CParticleModifier>(const CEconItemDefinition*, const char*); // server.dll:0x2d92b0 (387 B)

// client.dll:0x129330 and 0x1b7e90 (244 B)
template const CAssetModifierContainer::ModifierList_t* CAssetModifierContainer::GetModifiers<CParticleCreateModifier>() const;
template const CAssetModifierContainer::ModifierList_t* CAssetModifierContainer::GetModifiers<CParticleModifier>() const;
