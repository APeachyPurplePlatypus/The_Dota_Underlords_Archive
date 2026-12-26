#pragma once
// src: RTTI .?AV?$CUtlVectorDataOps@V?$CUtlVector@VCEntityIndex@@V?$CUtlMemory@VCEntityIndex@@H@@@@$04@@ (client.dll: the
//      class name and that it is a class); mac552 signatures taking `CEntityIndex` by value
//      ("void *CreateClientSideOfNetworkedEntity(CEntityClass *, CEntityIndex, int, SpawnGroupHandle_t, bool)").
// Public Source 2 entity2/entityidentity.h shape: one int, converting constructor, Get().
// Type shape matters: client.dll:0x73c720 (CLoopModeGame::OnPreDataUpdate) gets its register choice only when the
// index reaches the entity lookup as this one-member class by value.

class CEntityIndex {
public:
    // src: guess - server.dll:0x8693a6 defaults the entity key to -1 in NewNode.
    CEntityIndex() : m_Data(-1) {}
    CEntityIndex(int nIndex) : m_Data(nIndex) {}
    int Get() const { return m_Data; }

    int m_Data;
};
static_assert(sizeof(CEntityIndex) == 4, "CEntityIndex size");
