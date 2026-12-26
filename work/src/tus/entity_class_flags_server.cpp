// src: server.dll entity class flag registrations (3 dynamic initialisers of 31 / 34 B: `++g_nEntityGlobalInitializersRun;
//      GetEntityClass_<class>()->m_nFlags |= <flag>; <byte> = true`); the class is the one whose recorded getter each calls.
// One line per registration; the comment gives the initialiser, its byte and the getter. Area game.
#include "source2/entity_class_flags.h"

namespace ServerEntityClassInit {
using namespace EntityClassInit;

// src: server.dll:0x53780 (31 B) byte server.dll:0x12779c7, getter server.dll:0x3d5a00
DECLARE_ENTITY_CLASS(CFogController);
ENTITY_CLASS_FLAGS(CFogController, 0x10);
// src: server.dll:0x53e70 (34 B) byte server.dll:0x1277b83, getter server.dll:0x3cd3b0
DECLARE_ENTITY_CLASS(CInfoWorldLayer);
ENTITY_CLASS_FLAGS(CInfoWorldLayer, 0x80);
// src: server.dll:0x7d320 (34 B) byte server.dll:0x128359c, getter server.dll:0x444460
DECLARE_ENTITY_CLASS(CPointTemplate);
ENTITY_CLASS_FLAGS(CPointTemplate, 0x80);

} // namespace ServerEntityClassInit
