// src: RTTI (.?AVCEntFireOutputAutoCompletionFunctor@@ in server.dll);
//      calls GetEntityOutputDescs (server.dll:0xb15660);
//      server.dll:0x7dca90 (413 B, 6-chunk CHAININFO).
// Canonical recipe: game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

#include "source2/entity2_stack_annotation.h"
#include "source2/entity_script_component.h"
#include "source2/server_entity_component.h"

extern void GetEntityOutputDescs(const CEntityIdentity* identity, CUtlVector<EntityIOOutputDesc_t*>* outputs); // src: server.dll:0xb15660

class CEntFireOutputAutoCompletionFunctor { // src: RTTI (.?AVCEntFireOutputAutoCompletionFunctor@@)
public:
    virtual ~CEntFireOutputAutoCompletionFunctor() = default;
    // src: guess - server.dll:0x7dca90 (413 B, 6 chunks); collects output names from an entity for ent_fire autocomplete
    virtual void CollectOutputs(CEntityInstance* pEntity, CUtlVector<const char*>& outNames);
};

void CEntFireOutputAutoCompletionFunctor::CollectOutputs(CEntityInstance* pEntity, CUtlVector<const char*>& outNames) {
    CUtlVector<EntityIOOutputDesc_t*> outputs;
    GetEntityOutputDescs(pEntity->m_pEntity, &outputs);
    int nCount = outputs.Count();
    for (int i = 0; i < nCount; ++i) {
        outNames.AddToTail(outputs[i]->m_pName);
    }
}
