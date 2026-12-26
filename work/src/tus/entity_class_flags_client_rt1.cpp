// src: client.dll entity class flag registrations (5 dynamic initialisers of 31 B: `++g_nEntityGlobalInitializersRun;
//      GetEntityClass_<class>()->m_nFlags |= <flag>; <byte> = true`); the class is the one whose recorded getter each calls
//      (the getter names, alias classes included, are those of work/src/tus/client_entity_classes*.cpp).
// One line per registration; the comment gives the initialiser, its byte and the getter. Area game. Same form as
// entity_class_flags_client.cpp (these are the registrations outside that file's slice).
#include "source2/entity_class_flags.h"

namespace ClientEntityClassInit {
using namespace EntityClassInit;

// src: client.dll:0x235f0 (31 B) byte client.dll:0x114a569, getter client.dll:0x27e380
DECLARE_ENTITY_CLASS(C_TonemapController2Alias_env_tonemap_controller2);
ENTITY_CLASS_FLAGS(C_TonemapController2Alias_env_tonemap_controller2, 0x2);
// src: client.dll:0x2c6f0 (31 B) byte client.dll:0x114cccc, getter client.dll:0x30dd60
DECLARE_ENTITY_CLASS(C_DynamicPropAlias_dynamic_prop);
ENTITY_CLASS_FLAGS(C_DynamicPropAlias_dynamic_prop, 0x2);
// src: client.dll:0x2c760 (31 B) byte client.dll:0x114cccd, getter client.dll:0x30e0c0
DECLARE_ENTITY_CLASS(C_DynamicPropAlias_prop_dynamic_override);
ENTITY_CLASS_FLAGS(C_DynamicPropAlias_prop_dynamic_override, 0x2);
// src: client.dll:0x4d030 (31 B) byte client.dll:0x115c55c, getter client.dll:0x84c090
DECLARE_ENTITY_CLASS(C_GenericFlexCyclerAlias_cycler);
ENTITY_CLASS_FLAGS(C_GenericFlexCyclerAlias_cycler, 0x2);
// src: client.dll:0x4e1d0 (31 B) byte client.dll:0x115c55d, getter client.dll:0x29a540
DECLARE_ENTITY_CLASS(C_GameRulesProxy);
ENTITY_CLASS_FLAGS(C_GameRulesProxy, 0x4);

} // namespace ClientEntityClassInit
