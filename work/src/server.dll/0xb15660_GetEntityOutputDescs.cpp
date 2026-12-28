#include "source2/entity_script_component.h"
#include "source2/server_entity_component.h"

using EntityOutputList = CUtlVector<EntityIOOutputDesc_t*>;
using ClassOutputList = CUtlVector<EntityClassInit::EntOutput_t*>;

static CScriptComponent* FindOutputComponent(const CEntityIdentity* identity) {
    auto* instance = reinterpret_cast<uint8_t*>(identity->m_pInstance);
    if (!instance)
        return nullptr;

    const uint16_t componentOffset = EntityComponentOffset(identity, g_nOutputComponentSlot);
    if (componentOffset == INVALID_COMPONENT_OFFSET)
        return nullptr;

    return *reinterpret_cast<CScriptComponent**>(instance + componentOffset);
}

// src: guess - server.dll 0xb15660, called from 0x7dcaf8.
void GetEntityOutputDescs(const CEntityIdentity* identity, EntityOutputList* outputs) {
    const auto* entityClass = static_cast<const CEntityClass*>(identity->m_pClass);
    // The caller reads the name at offset zero through both descriptor layouts (0x7dcb96).
    auto& classOutputs = *reinterpret_cast<ClassOutputList*>(outputs);
    CEntityClass_GetAllOutputs(entityClass, classOutputs);
    if (auto* component = FindOutputComponent(identity))
        component->GetOutputDescs(outputs);
}
