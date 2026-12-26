// src: RTTI .?AVCGameRules@@ slot 151 (the derived rules classes have the same body); the cast target is .?AVCBasePlayer@@ (type descriptor passed at 0x85f1c1).
#include "../../include/source2/server_entities.h"

// server.dll:0x85f1b0 (41 B). guess: name
CBasePlayer* CGameRules::PlayerFromEntity(CBaseEntity* pEntity) {
    return dynamic_cast<CBasePlayer*>(pEntity);
}
