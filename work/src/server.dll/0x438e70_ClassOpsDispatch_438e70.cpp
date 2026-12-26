// server.dll:0x438e70: schema class ops (ops 0, 2..6) of CEntityDissolve
// src: schema class binding of the same name (its class ops member points here); members: work/schemas/server.dll.json; str "EntityDisolveType_t"
#include "source2/server_entities.h"
#include "source2/schemasystem/schema_class_binding.h"

class CEntityDissolve : public CBaseModelEntity {
public:
    CEntityDissolve(); // called by ops 2 and 4
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)

    float m_flStartTime;          // +0x638
    float m_flFadeInStart;        // +0x63c
    float m_flFadeInLength;       // +0x640
    float m_flFadeOutModelStart;  // +0x644
    float m_flFadeOutModelLength; // +0x648
    float m_flFadeOutStart;       // +0x64c
    float m_flFadeOutLength;      // +0x650
    int32_t m_nDissolveType;      // +0x654 EntityDisolveType_t
    Vector m_vDissolverOrigin;    // +0x658
    int32_t m_nMagnitude;         // +0x664
};
static_assert(sizeof(CEntityDissolve) == 0x668, "CEntityDissolve size");

inline void CEntityDissolve::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<CEntityDissolve> Fields_t;
    Fields_t::s_Fields[7].m_pSchemaType = pScope->FindType_DeclaredEnum("EntityDisolveType_t");
}

template void* SchemaVirtualClassOpsWithFieldTypes<CEntityDissolve>(int, void*, const void*);
