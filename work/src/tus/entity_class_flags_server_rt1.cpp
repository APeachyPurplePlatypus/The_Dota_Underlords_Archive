// src: server.dll entity class flag registrations (21 dynamic initialisers of 31 B: `++g_nEntityGlobalInitializersRun;
//      GetEntityClass_<class>()->m_nFlags |= <flag>; <byte> = true`); the class is the one whose recorded getter each calls
//      (the getter names, alias classes included, are those of work/src/tus/server_entity_classes*.cpp).
// One line per registration; the comment gives the initialiser, its byte and the getter. Area game. Same form as
// entity_class_flags_server.cpp (these are the registrations outside that file's slice).
#include "source2/entity_class_flags.h"

namespace ServerEntityClassInit {
using namespace EntityClassInit;

// src: server.dll:0x5a320 (31 B) byte server.dll:0x1277bbb, getter server.dll:0x437fd0
DECLARE_ENTITY_CLASS(CDynamicPropAlias_dynamic_prop);
ENTITY_CLASS_FLAGS(CDynamicPropAlias_dynamic_prop, 0x2);
// src: server.dll:0x5a390 (31 B) byte server.dll:0x1278d6c, getter server.dll:0x4382a0
DECLARE_ENTITY_CLASS(CDynamicPropAlias_prop_dynamic_override);
ENTITY_CLASS_FLAGS(CDynamicPropAlias_prop_dynamic_override, 0x2);
// src: server.dll:0x66d20 (31 B) byte server.dll:0x127bf9b, getter server.dll:0x435910
DECLARE_ENTITY_CLASS(CServerOnlyEntity);
ENTITY_CLASS_FLAGS(CServerOnlyEntity, 0x1);
// src: server.dll:0x67340 (31 B) byte server.dll:0x127bf9d, getter server.dll:0x7e6ba0
DECLARE_ENTITY_CLASS(CBaseFlexAlias_funCBaseFlex);
ENTITY_CLASS_FLAGS(CBaseFlexAlias_funCBaseFlex, 0x2);
// src: server.dll:0x6d9e0 (31 B) byte server.dll:0x127d71f, getter server.dll:0x83cf70
DECLARE_ENTITY_CLASS(CGenericFlexCyclerAlias_cycler);
ENTITY_CLASS_FLAGS(CGenericFlexCyclerAlias_cycler, 0x2);
// src: server.dll:0x70ce0 (31 B) byte server.dll:0x127fa39, getter server.dll:0x875290
DECLARE_ENTITY_CLASS(CPointEntityAlias_water_lod_control);
ENTITY_CLASS_FLAGS(CPointEntityAlias_water_lod_control, 0x2);
// src: server.dll:0x70fd0 (31 B) byte server.dll:0x127fa3a, getter server.dll:0x876480
DECLARE_ENTITY_CLASS(CLightSpotAlias_light_glspot);
ENTITY_CLASS_FLAGS(CLightSpotAlias_light_glspot, 0x2);
// src: server.dll:0x796c0 (31 B) byte server.dll:0x127fa3f, getter server.dll:0x8a6dd0
DECLARE_ENTITY_CLASS(CPhysHingeAlias_phys_hinge_local);
ENTITY_CLASS_FLAGS(CPhysHingeAlias_phys_hinge_local, 0x2);
// src: server.dll:0x7a340 (31 B) byte server.dll:0x1282cea, getter server.dll:0x8bd360
DECLARE_ENTITY_CLASS(CRagdollPropAlias_physics_prop_ragdoll);
ENTITY_CLASS_FLAGS(CRagdollPropAlias_physics_prop_ragdoll, 0x2);
// src: server.dll:0x7b7b0 (31 B) byte server.dll:0x1282ced, getter server.dll:0x4458e0
DECLARE_ENTITY_CLASS(CBasePlayer);
ENTITY_CLASS_FLAGS(CBasePlayer, 0x4);
// src: server.dll:0x7c340 (31 B) byte server.dll:0x1283598, getter server.dll:0x443d00
DECLARE_ENTITY_CLASS(CPlayerResource);
ENTITY_CLASS_FLAGS(CPlayerResource, 0x4);
// src: server.dll:0x7f3f0 (31 B) byte server.dll:0x12859c8, getter server.dll:0x922c10
DECLARE_ENTITY_CLASS(CPhysicsPropAlias_physics_prop);
ENTITY_CLASS_FLAGS(CPhysicsPropAlias_physics_prop, 0x2);
// src: server.dll:0x80240 (31 B) byte server.dll:0x12859cb, getter server.dll:0x92ff80
DECLARE_ENTITY_CLASS(CRopeKeyframeAlias_move_rope);
ENTITY_CLASS_FLAGS(CRopeKeyframeAlias_move_rope, 0x2);
// src: server.dll:0x807a0 (31 B) byte server.dll:0x128604d, getter server.dll:0x936fe0
DECLARE_ENTITY_CLASS(CSceneEntityAlias_logic_choreographed_scene);
ENTITY_CLASS_FLAGS(CSceneEntityAlias_logic_choreographed_scene, 0x2);
// src: server.dll:0x82a50 (31 B) byte server.dll:0x128643f, getter server.dll:0x446c10
DECLARE_ENTITY_CLASS(CSoundEnt);
ENTITY_CLASS_FLAGS(CSoundEnt, 0x4);
// src: server.dll:0x83c60 (31 B) byte server.dll:0x128682c, getter server.dll:0x95a2d0
DECLARE_ENTITY_CLASS(CSoundEventEntityAlias_snd_event_point);
ENTITY_CLASS_FLAGS(CSoundEventEntityAlias_snd_event_point, 0x2);
// src: server.dll:0x840a0 (31 B) byte server.dll:0x128682d, getter server.dll:0x95d080
DECLARE_ENTITY_CLASS(CEnvSoundscapeProxyAlias_snd_soundscape_proxy);
ENTITY_CLASS_FLAGS(CEnvSoundscapeProxyAlias_snd_soundscape_proxy, 0x2);
// src: server.dll:0x84110 (31 B) byte server.dll:0x128682e, getter server.dll:0x95d720
DECLARE_ENTITY_CLASS(CEnvSoundscapeAlias_snd_soundscape);
ENTITY_CLASS_FLAGS(CEnvSoundscapeAlias_snd_soundscape, 0x2);
// src: server.dll:0x84180 (31 B) byte server.dll:0x128682f, getter server.dll:0x95ed00
DECLARE_ENTITY_CLASS(CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable);
ENTITY_CLASS_FLAGS(CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable, 0x2);
// src: server.dll:0x84690 (31 B) byte server.dll:0x1286fdb, getter server.dll:0x965b50
DECLARE_ENTITY_CLASS(CSpriteAlias_env_glow);
ENTITY_CLASS_FLAGS(CSpriteAlias_env_glow, 0x2);
// src: server.dll:0x84d10 (31 B) byte server.dll:0x1286fde, getter server.dll:0x447c10
DECLARE_ENTITY_CLASS(CTeam);
ENTITY_CLASS_FLAGS(CTeam, 0x4);

} // namespace ServerEntityClassInit
