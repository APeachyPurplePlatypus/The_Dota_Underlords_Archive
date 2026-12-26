// src: str "CParticleSystem" (class registration strings), "Particle System" / "CParticleSystem" (script description);
//      disasm server.dll:0x440b00 (834 B, 3 chunks), 0x05c720 (21 B).
// Entity class registration of CParticleSystem in the shared-header form (source2/entity_class_init.h). The getter takes
// its own script description, whose builder (no bound functions; out-of-line copy
// server.dll:0x441020, recorded from its own source) is expanded in it, so the getter stays out of line behind the
// 21-byte dynamic initialiser of its cache pointer.
#include "source2/entity_class_init.h"
#include "source2/vscript/ivscript.h"

class CBaseModelEntity;
class CParticleSystem;

// src: str "Particle System"; base description getter server.dll:0x42eef0 (CBaseModelEntity)
BEGIN_SCRIPTDESC(CParticleSystem, CBaseModelEntity, "Particle System")
END_SCRIPTDESC()

namespace ServerEntityClassInit {
using namespace EntityClassInit;

// src: server.dll:0x0a3bd0 (class info getter of CBaseEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CBaseEntity);

extern datamap_t g_CBaseModelEntity_DataMap; // src: server.dll:0x11664d0
extern datamap_t g_CBaseModelEntity_PredMap; // src: server.dll:0x117cac0
// src: str "basemodelentity" / "CBaseModelEntity"; static at server.dll:0x1298aa8
IMPLEMENT_ENTITY_CLASS_INFO(CBaseModelEntity, CBaseEntity, "basemodelentity", "CBaseModelEntity",
                            &g_CBaseModelEntity_DataMap, &g_CBaseModelEntity_PredMap);

extern datamap_t g_CParticleSystem_DataMap; // src: server.dll:0x1169700
extern datamap_t g_CParticleSystem_PredMap; // src: server.dll:0x1181548
// src: str "info_particle_system" / "CParticleSystem"; static at server.dll:0x12ae018
IMPLEMENT_ENTITY_CLASS_INFO(CParticleSystem, CBaseModelEntity, "info_particle_system", "CParticleSystem",
                            &g_CParticleSystem_DataMap, &g_CParticleSystem_PredMap);

// src: server.dll:0x440b00 (834 B) str "CParticleSystem"; cache pointer server.dll:0x127a758, initialiser server.dll:0x05c720 (21 B)
DECLARE_ENTITY_CLASS(CParticleSystem);
IMPLEMENT_ENTITY_CLASS(CParticleSystem, CParticleSystem);
} // namespace ServerEntityClassInit
