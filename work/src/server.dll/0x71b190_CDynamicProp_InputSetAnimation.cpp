// src: input table of CDynamicProp (0x717da0: "InputSetAnimation"); public Source SDK game/server/props.cpp (CDynamicProp::InputSetAnimation);
//      str "l4d_airport05_runway", "logic_relay", "airliner".
#define GAME_DLL
#include "source2/server_devtest.h"
#include "source2/entity_io.h"
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"
#include "source2/server_curtime.h"
#include "source2/studio_hdr.h"

#include <string.h>

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pszLeft, const char* pszRight);

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_flCreateTime)

static inline const char* GetClassname(const CEntityInstance* pEntity) {
    const char* pszClassname = pEntity->m_pEntity->m_designerName;
    return pszClassname ? pszClassname : "";
}

// server.dll:0x71b190 (361 B)
void CDynamicProp::InputSetAnimation(inputdata_t& inputdata)
{
    PropSetAnim(InputValueString(inputdata.value));

    // The plane of this map is started by a relay; its age counts from the start of the animation.
    if (V_stricmp_fast(gpGlobals->m_pszMapName, "l4d_airport05_runway") == 0 && inputdata.pCaller &&
        V_stricmp_fast(GetClassname(inputdata.pCaller), "logic_relay") == 0) {
        CStudioHdr* pStudioHdr = static_cast<CStudioHdr*>(GetModelPtr());
        if (pStudioHdr) {
            const char* pszModelName = pStudioHdr->pszName();
            if (strstr(pszModelName, "airliner")) {
                SetNetworkVar<CBaseEntity_NetworkVar_m_flCreateTime>(m_flCreateTime, CurTime());
            }
        }
    }
}
