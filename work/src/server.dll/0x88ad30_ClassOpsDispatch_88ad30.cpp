// server.dll:0x88ad30: schema class ops (ops 0, 2..6) of CLogicBranchList
// src: schema class binding of the same name (its class ops member points here); members: work/schemas/server.dll.json; str "CLogicBranchList::LogicBranchListenerLastState_t"
#include "source2/entity_io_output.h"
#include "source2/server_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

class CLogicBranchList : public CLogicalEntity {
public:
    CLogicBranchList(); // called by ops 2 and 4
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)

    const char* m_nLogicBranchNames[16];       // +0x440
    CUtlVector<CBaseHandle> m_LogicBranchList; // +0x4c0
    int32_t m_eLastState;                      // +0x4d8 LogicBranchListenerLastState_t
    CEntityIOOutput m_OnAllTrue;               // +0x4e0
    CEntityIOOutput m_OnAllFalse;              // +0x508
    CEntityIOOutput m_OnMixed;                 // +0x530
};
static_assert(sizeof(CLogicBranchList) == 0x558, "CLogicBranchList size");

inline void CLogicBranchList::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<CLogicBranchList> Fields_t;
    Fields_t::s_Fields[2].m_pSchemaType = pScope->FindType_DeclaredEnum("CLogicBranchList::LogicBranchListenerLastState_t");
}

template void* SchemaVirtualClassOpsWithFieldTypes<CLogicBranchList>(int, void*, const void*);
