// src: RTTI (.?AVCLogicNavigation@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CLogicNavigation 0x450 [2 fields], base CLogicalEntity 0x440);
//      str ("navproperties_t").
// Schema class ops (ops 0, 2..6) for CLogicNavigation (server.dll:0x879ce0, 300 B).

#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

class CLogicNavigation : public CLogicalEntity, public IEntityListener {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void OnEntityCreated(CEntityInstance* pEntity) override;
    void OnEntitySpawned(CEntityInstance* pEntity) override;
    void OnEntityDeleted(CEntityInstance* pEntity) override;
    void OnEntityParentChanged(CEntityInstance* pEntity, CEntityInstance* pNewParent) override;
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope);

    bool m_isOn;           // +0x448
    int32_t m_navProperty; // +0x44c
};
static_assert(offsetof(CLogicNavigation, m_isOn) == 0x448, "CLogicNavigation::m_isOn");
static_assert(offsetof(CLogicNavigation, m_navProperty) == 0x44c, "CLogicNavigation::m_navProperty");
static_assert(sizeof(CLogicNavigation) == 0x450, "CLogicNavigation size");

inline void CLogicNavigation::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    SchemaClassFieldStorage<CLogicNavigation>::s_Fields[1].m_pSchemaType = pScope->FindType_DeclaredEnum("navproperties_t");
}

template void* SchemaVirtualClassOpsWithFieldTypes<CLogicNavigation>(int, void*, const void*);
