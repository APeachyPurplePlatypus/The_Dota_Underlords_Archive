#pragma once
// src: RTTI .?AVCPointEntityFinder@@; schema CPointEntityFinder (server.dll.json: sizeof 0x490, base CBaseEntity 0x440, 7 fields).
#include "source2/server_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

struct inputdata_t; // source2/variant.h

// src: public Source SDK game/server/point_entity_finder.cpp (csgo, swarm)
enum EntFinderMethod_t {
    ENT_FIND_METHOD_NEAREST = 0,
    ENT_FIND_METHOD_FARTHEST,
    ENT_FIND_METHOD_RANDOM,
};

class CPointEntityFinder : public CBaseEntity {
public:
    void Activate(int nActivateType); // server.dll:0x8fd990, slot 9
    void FindEntity();                            // expanded in InputFindEntity
    void FindByDistance();                        // server.dll:0x8fda80
    void FindByRandom();                          // server.dll:0x8fdff0
    void InputFindEntity(inputdata_t& inputdata); // server.dll:0x8fe300

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) { // expanded in server.dll:0x8fe470
        SchemaClassFieldStorage<CPointEntityFinder>::s_Fields[0].m_pSchemaType = pScope->FindType_DeclaredEnum("EntFinderMethod_t");
    }

    CBaseHandle m_hEntity;         // +0x440
    CUtlSymbolLarge m_iFilterName; // +0x448
    CBaseHandle m_hFilter;         // +0x450
    CUtlSymbolLarge m_iRefName;    // +0x458
    CBaseHandle m_hReference;      // +0x460
    int32_t m_FindMethod;          // +0x464
    CEntityOutput m_OnFoundEntity; // +0x468
};
static_assert(offsetof(CPointEntityFinder, m_hFilter) == 0x450, "CPointEntityFinder::m_hFilter");
static_assert(sizeof(CPointEntityFinder) == 0x490, "CPointEntityFinder size");
