// server.dll:0xb70c0: schema class ops (ops 0..6) of CDAC_BuffParticle
// src: schema class binding of the same name (its class ops member points here); members: work/schemas/server.dll.json; str "ParticleIndex_t"
#include "source2/server_dac_particlemgr.h"
#include "source2/tier0_memalloc.h"
#include "source2/schemasystem/schema_class_binding.h"
#include "source2/dac_buff_particle.h"

inline void CDAC_BuffParticle::Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
    typedef SchemaClassFieldStorage<CDAC_BuffParticle> Fields_t;
    Fields_t::s_Fields[0].m_pSchemaType = pScope->FindType_DeclaredClass("ParticleIndex_t");
}

template void* SchemaClassBindingOpsWithFieldTypes<CDAC_BuffParticle>(int, void*, const void*);
