// src: client.dll entity class flag registrations (15 dynamic initialisers of 31 / 34 B: `++g_nEntityGlobalInitializersRun;
//      GetEntityClass_<class>()->m_nFlags |= <flag>; <byte> = true`); the class is the one whose recorded getter each calls.
// One line per registration; the comment gives the initialiser, its byte and the getter. Area game.
#include "source2/entity_class_flags.h"

namespace ClientEntityClassInit {
using namespace EntityClassInit;

// src: client.dll:0x23eb0 (31 B) byte client.dll:0x114a56c, getter client.dll:0x286d80
DECLARE_ENTITY_CLASS(C_FogController);
ENTITY_CLASS_FLAGS(C_FogController, 0x10);
// src: client.dll:0x2ec20 (31 B) byte client.dll:0x1151a3e, getter client.dll:0x5c4590
DECLARE_ENTITY_CLASS(C_EnvDeferredLightClientOnly);
ENTITY_CLASS_FLAGS(C_EnvDeferredLightClientOnly, 0x10);
// src: client.dll:0x2ef70 (31 B) byte client.dll:0x1151a3f, getter client.dll:0x5cabf0
DECLARE_ENTITY_CLASS(C_GlobalLight);
ENTITY_CLASS_FLAGS(C_GlobalLight, 0x10);
// src: client.dll:0x31200 (31 B) byte client.dll:0x1151f9c, getter client.dll:0x607eb0
DECLARE_ENTITY_CLASS(C_DAC_Banner);
ENTITY_CLASS_FLAGS(C_DAC_Banner, 0x10);
// src: client.dll:0x31300 (31 B) byte client.dll:0x1151f9d, getter client.dll:0x60a7d0
DECLARE_ENTITY_CLASS(C_DACBoardBuddy);
ENTITY_CLASS_FLAGS(C_DACBoardBuddy, 0x10);
// src: client.dll:0x31d10 (31 B) byte client.dll:0x1151f9e, getter client.dll:0x61bef0
DECLARE_ENTITY_CLASS(C_DACMapProp);
ENTITY_CLASS_FLAGS(C_DACMapProp, 0x10);
// src: client.dll:0x32350 (31 B) byte client.dll:0x1151f9f, getter client.dll:0x62d5e0
DECLARE_ENTITY_CLASS(C_DAC_Reward_Preview);
ENTITY_CLASS_FLAGS(C_DAC_Reward_Preview, 0x10);
// src: client.dll:0x323c0 (31 B) byte client.dll:0x1152808, getter client.dll:0x62f040
DECLARE_ENTITY_CLASS(C_DacShadowmapBoundary);
ENTITY_CLASS_FLAGS(C_DacShadowmapBoundary, 0x10);
// src: client.dll:0x325f0 (31 B) byte client.dll:0x1152809, getter client.dll:0x61f1c0
DECLARE_ENTITY_CLASS(C_DAC_Underlord);
ENTITY_CLASS_FLAGS(C_DAC_Underlord, 0x10);
// src: client.dll:0x329b0 (31 B) byte client.dll:0x115280b, getter client.dll:0x632920
DECLARE_ENTITY_CLASS(CDACWorldParticleSystem);
ENTITY_CLASS_FLAGS(CDACWorldParticleSystem, 0x10);
// src: client.dll:0x44680 (31 B) byte client.dll:0x115911a, getter client.dll:0x306ea0
DECLARE_ENTITY_CLASS(C_DynamicPropClientside);
ENTITY_CLASS_FLAGS(C_DynamicPropClientside, 0x10);
// src: client.dll:0x45a20 (31 B) byte client.dll:0x115ab49, getter client.dll:0x3086f0
DECLARE_ENTITY_CLASS(C_TintController);
ENTITY_CLASS_FLAGS(C_TintController, 0x10);
// src: client.dll:0x5adc0 (31 B) byte client.dll:0x115fbea, getter client.dll:0x303a80
DECLARE_ENTITY_CLASS(C_EnvWindClientside);
ENTITY_CLASS_FLAGS(C_EnvWindClientside, 0x10);
// src: client.dll:0x62550 (31 B) byte client.dll:0x116163b, getter client.dll:0x9824e0
DECLARE_ENTITY_CLASS(C_DOTA_LightInfo);
ENTITY_CLASS_FLAGS(C_DOTA_LightInfo, 0x10);
// src: client.dll:0x245c0 (34 B) byte client.dll:0x114abe8, getter client.dll:0x28c6d0
DECLARE_ENTITY_CLASS(CInfoWorldLayer);
ENTITY_CLASS_FLAGS(CInfoWorldLayer, 0x80);

} // namespace ClientEntityClassInit
