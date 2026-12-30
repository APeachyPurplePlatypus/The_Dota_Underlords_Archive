// src: RTTI (.?AVCEntFireOutputAutoCompletionFunctor@@ in server.dll, vtable 0xefe400 slot 1);
//      str "Couldn't find entity named '%s'.\n", "Couldn't find output named '%s' on entity '%s'.\n";
//      imp (tier0.dll!Warning, tier0.dll!g_pMemAlloc).
//      server.dll:0x7dc8a0 (470 B, 3-chunk: 0x7dc8a0 + 0x7dc9af + 0x7dca24).

#include "source2/entity_instance_iter.h"
#include "source2/entity_io_output.h"
#include "source2/variant.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

// src: RTTI .?AVCEntFireOutputAutoCompletionFunctor@@ (base .?AVCEntFireAutoCompletionFunctor@@)
class CEntFireOutputAutoCompletionFunctor {
public:
    // src: guess - virtual slot 1 override of CEntFireAutoCompletionFunctor::FireTarget for ent_fire_output
    virtual void CommandCallback() {}
    virtual void FireEntityOutput(const char* pszEntityName, const char* pszOutputName, CVariant value,
                                  float flDelay, CEntityInstance* pActivator, CEntityInstance* pCaller);
};

void CEntFireOutputAutoCompletionFunctor::FireEntityOutput(const char* pszEntityName, const char* pszOutputName,
                                                           CVariant value, float flDelay,
                                                           CEntityInstance* pActivator, CEntityInstance* pCaller) {
    CEntityInstance* pEntity = nullptr;
    if (pszEntityName && pszEntityName[0] != '\0') {
        EntityInstanceByNameIter_t iter(pszEntityName, nullptr, nullptr, nullptr, nullptr, ENTITY_ITER_OVER_ACTIVE);
        iter.SetWorldGroupId(0);
        pEntity = iter.First();
    }

    if (!pEntity) {
        Warning("Couldn't find entity named '%s'.\n", pszEntityName);
        return;
    }

    CUtlVector<CEntityIOOutput*> outputs;
    pEntity->m_pEntity->FindOutputs(pszOutputName, &outputs);
    if (outputs.Count() <= 0) {
        Warning("Couldn't find output named '%s' on entity '%s'.\n", pszOutputName, pszEntityName);
        return;
    }

    for (int i = 0; i < outputs.Count(); ++i) {
        outputs[i]->FireOutputInternal(pActivator, pCaller, &value, flDelay);
    }
}
