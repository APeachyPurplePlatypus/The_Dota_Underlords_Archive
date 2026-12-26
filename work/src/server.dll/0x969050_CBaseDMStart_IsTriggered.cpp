// src: RTTI .?AVCBaseDMStart@@ slot 100; str "Master was null or not a master!\n"; public Source SDK game/server/subs.cpp
//      CBaseDMStart::IsTriggered and game/server/util.cpp UTIL_IsMasterTriggered.
#include "source2/server_util_master.h"

// ---- CBaseDMStart (schema server.dll.json: sizeof 0x448, base CPointEntity 0x440) ----
class CBaseDMStart : public CPointEntity {
public:
    bool IsTriggered(CBaseEntity* pActivator) override; // server.dll:0x969050

    CUtlSymbolLarge m_Master; // +0x440
};
static_assert(sizeof(CBaseDMStart) == 0x448, "CBaseDMStart size");

// server.dll:0x969050 (171 B)
bool CBaseDMStart::IsTriggered(CBaseEntity* pActivator) {
    return UTIL_IsMasterTriggered(m_Master, pActivator);
}
