// src: server.dll entity class flag registrations 0x52ea0, 0x64f50, 0x6f860 (see entity_class_flags_server_rt1.cpp).
// The class is the one whose getter each initialiser calls. Area game.
#include "source2/entity_class_flags.h"

namespace ServerEntityClassInit {
using namespace EntityClassInit;

// src: server.dll:0x52ea0 (31 B) byte server.dll:0x12779c4, getter server.dll:0x3bf410 (str
// "CTonemapController2Alias_env_tonemap_controller2")
DECLARE_ENTITY_CLASS(CTonemapController2Alias_env_tonemap_controller2);
ENTITY_CLASS_FLAGS(CTonemapController2Alias_env_tonemap_controller2, 0x2);
// src: server.dll:0x6f860 (31 B) byte server.dll:0x127eeb6, getter server.dll:0x3df760 (str "CGameRulesProxy")
DECLARE_ENTITY_CLASS(CGameRulesProxy);
ENTITY_CLASS_FLAGS(CGameRulesProxy, 0x4);
// src: server.dll:0x64f50 (41 B) byte server.dll:0x127ba19, getter server.dll:0x7960e0
DECLARE_ENTITY_CLASS(CWorld);
ENTITY_CLASS_FORCED_HANDLE(CWorld, 0x4, WORLD_ENTITY_HANDLE);

} // namespace ServerEntityClassInit
