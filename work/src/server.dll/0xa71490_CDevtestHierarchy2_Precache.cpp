// src: RTTI (.?AVCDevtestHierarchy2@@ in server.dll, COL off=0x0);
//      str ("Attempted to find unknown particle system \"%s\"\n",
//           "models/survivors/survivor_gambler.vmdl",
//           "models/w_models/weapons/w_desert_rifle.vmdl");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
// Reconstructed CDevtestHierarchy2::Precache (server.dll:0xa71490, chained, 213 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /d2OptimizeMagicStatics-`).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_entities.h"
#include "include/EntityPrecacheContext.h"

class CDevtestHierarchy2 : public CBaseAnimating {
public:
    virtual void Dh232(); virtual void Dh233(); virtual void Dh234(); virtual void Dh235(); virtual void Dh236();
    virtual void Dh237(); virtual void Dh238(); virtual void Dh239(); virtual void Dh240(); virtual void Dh241();
    virtual void Dh242(); virtual void Dh243(); virtual void Dh244(); virtual void Dh245(); virtual void Dh246();
    virtual void Dh247(); virtual void Dh248(); virtual void Dh249(); virtual void Dh250(); virtual void Dh251();
    virtual void Dh252();
    virtual const char* GetParticleEffectName(); // slot 253 (+0x7e8)

    void Precache(CEntityPrecacheContext* pContext);
};

extern void Server_EntityInstanceBasePrecache(CEntityInstance* pSelf, CEntityPrecacheContext* pContext); // src: server.dll:0xb19690

void CDevtestHierarchy2::Precache(CEntityPrecacheContext* pContext) {
    Server_EntityInstanceBasePrecache(this, pContext);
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
    AnimSlot220();
    PrecacheModelResource("models/survivors/survivor_gambler.vmdl", pContext->m_pManifest);
    PrecacheModelResource("models/w_models/weapons/w_desert_rifle.vmdl", pContext->m_pManifest);
}
