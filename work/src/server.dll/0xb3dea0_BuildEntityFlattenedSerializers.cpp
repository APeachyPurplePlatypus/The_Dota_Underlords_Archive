// The flattened serializers of all networked entity classes, built in one call of the networking library.
// src: RTTI CNetworkSerializerBindingBuildFilter; g_pFlattenedSerializers slot 0; called by the entity system between the logs
//      "EntitySystem - Entity Networking - start" and "- finish" (server.dll:0x76d2c0).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/entity_class_init.h"
#include "source2/interfaces/iflattenedserializers.h"
#include "source2/network_serializer_build_filter.h"
#include "source2/tier1/utlvector.h"

class CEntitySystem;

// server.dll:0xb33670 (12 B): the first member of the schema binding of the class. guess: name
void* GetEntityClassSchemaInfo(const CEntityClass* pClass);

// guess: type and member names. One class for IFlattenedSerializers::BuildFlattenedSerializers (0x20 bytes)
struct FlattenedSerializerRequest_t {
    void* m_pSchemaClass = nullptr;                          // +0x00
    INetworkSerializerBindingBuildFilter* m_pFilter = nullptr; // +0x08
    void* m_pResult = nullptr;                               // +0x10 where the serializer is stored
    bool m_bRequired = false;                                // +0x18
    bool m_bUnknown19 = false;                               // +0x19
};
static_assert(sizeof(FlattenedSerializerRequest_t) == 0x20, "FlattenedSerializerRequest_t size");

// server.dll:0xb3dea0 (676 B). guess: name and parameter names; the entity system is not used
void BuildEntityFlattenedSerializers(CEntitySystem*, int32_t nBuildMode, const CUtlVector<CEntityClass*>& classes) {
    if (!g_pFlattenedSerializers)
        return;

    CUtlVector<FlattenedSerializerRequest_t> requests;
    requests.EnsureCapacity(classes.Count());
    for (int i = 0; i < classes.Count(); ++i) {
        CEntityClass* pClass = classes[i];
        if (pClass->m_SubTableTail.m_pSecond)
            continue;
        void* pSchemaClass = GetEntityClassSchemaInfo(pClass);
        if (!pSchemaClass)
            continue;
        int nRequest = requests.AddToTail();
        requests[nRequest].m_pSchemaClass = pSchemaClass;
        requests[nRequest].m_pFilter = new CNetworkSerializerBindingBuildFilter(pClass);
        requests[nRequest].m_pResult = &pClass->m_SubTableTail;
        requests[nRequest].m_bRequired = nBuildMode == 0;
    }

    g_pFlattenedSerializers->BuildFlattenedSerializers(requests.Base(), requests.Count());
    for (int i = 0; i < requests.Count(); ++i)
        delete requests[i].m_pFilter;
}
