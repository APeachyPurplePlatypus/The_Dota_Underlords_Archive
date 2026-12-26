// src: RTTI .?AVC_EconWearable@@ (client.dll vtable 0xeb9518, slot 5); str "Attempted to find unknown particle system \"%s\"\n".
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_dac_wearable.h"
#include "../../include/source2/econ_item_view_styles.h"
#include "../server.dll/include/EntityPrecacheContext.h"

extern void Client_EntityInstanceBasePrecache(CEntityInstance* pSelf, CEntityPrecacheContext* pContext); // src: client.dll:0xa68790

// guess: name; reads the key as a 64-bit number, 0 without the key. The value is the address of the item to wear.
extern uint64_t GetEntityKeyValueUInt64(CEntityKeyValues* pKeyValues, CUtlStringToken nKey); // src: client.dll:0x6358c0
constexpr uint32_t KEY_ECON_ITEM_VIEW = 0x40d37573;                                          // guess: name of the hashed key

// client.dll:0x935760 (323 B)
void C_EconWearable::Precache(CEntityPrecacheContext* pContext) {
    Client_EntityInstanceBasePrecache(this, pContext);
    const char* pszEffect = GetParticleEffectName();
    if (pszEffect && pszEffect[0] != '\0') {
        IEntityResourceManifest* pManifest = pContext->m_pManifest;
        if (!pManifest) {
            pManifest = g_pEntitySystemManifest->m_pDefaultManifest;
        }
        if (!pManifest->IsSkippingPrecache()) {
            if (V_GetFileExtension(pszEffect) || V_GetFileExtension(pszEffect)) {
                pManifest->AddParticleSystem(pszEffect);
            } else {
                Warning("Attempted to find unknown particle system \"%s\"\n", pszEffect);
            }
        }
    }
    v216(); // slot 216 (+0x6c0)

    const CEconItemView* pItem = reinterpret_cast<const CEconItemView*>(GetEntityKeyValueUInt64(static_cast<CEntityKeyValues*>(pContext->m_pUnk00), {KEY_ECON_ITEM_VIEW}));
    if (pItem && pItem->m_bInitialized) {
        const CDACItemDefinition* pItemDef = pItem->GetStaticData();
        if (pItemDef && !pContext->m_pManifest->IsSkippingPrecache()) {
            pItemDef->Precache(pContext);
        }
        reinterpret_cast<CAttributeContainer*>(GetAttributeContainer())->SetItem(reinterpret_cast<const C_EconItemView*>(pItem));
    }
}
