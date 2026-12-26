// src: RTTI (.?AVCEntityIOOutput@@, .?AVCEventsSaveDataOps@@ in server.dll & client.dll);
//      str "Use"; imp tier0.dll!nexttoken, tier0.dll!V_atofloat32, tier0.dll!V_atoi;
//      public Source 2 SDK entity2/entityio.h CEntityIOOutput::ParseEventAction (called by CEventsSaveDataOps::Parse
//      server.dll:0xb34b10 / client.dll:0xa6b400);
//      verified against server.dll:0xb34fc0 (499 B, 5 chunks) & client.dll:0xa6b8b0 (499 B, 5 chunks).
// Canonical recipe: tier1 area (>= 0xb0fe80), 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_NEW
#include <string.h>
#include "source2/entity_io.h"

extern "C" __declspec(dllimport) const char* nexttoken(char* token, const char* str, char sep);
extern "C" __declspec(dllimport) float V_atofloat32(const char* str);
extern "C" __declspec(dllimport) int V_atoi(const char* str);

void CEntityIOOutput::ParseEventAction(const char* EventData)
{
    if (!EventData)
        return;

    EntityIOConnection_t* pConn = new EntityIOConnection_t;
    pConn->m_nTargetType = ENTITY_IO_TARGET_INVALID;
    pConn->m_hTarget = CBaseHandle();
    pConn->m_targetDesc = nullptr;
    pConn->m_targetInput = g_pEntitySystem->AllocPooledString(nullptr);
    pConn->m_valueOverride = nullptr;
    pConn->m_flDelay = 0.0f;
    pConn->m_nTimesToFire = -1;
    pConn->m_bMarkedForRemoval = false;

    pConn->m_pNext = m_pConnections;
    m_pConnections = pConn;
    pConn->m_nTargetType = ENTITY_IO_TARGET_ENTITYNAME_OR_CLASSNAME;

    char chDelim = 0x1b;
    if (!strchr(EventData, 0x1b))
        chDelim = ',';

    char szToken[256];
    const char* psz = nexttoken(szToken, EventData, chDelim);
    if (szToken[0] != '\0')
        pConn->m_targetDesc = g_pEntitySystem->AllocPooledString(szToken);

    psz = nexttoken(szToken, psz, chDelim);
    if (szToken[0] != '\0')
        pConn->m_targetInput = g_pEntitySystem->AllocPooledString(szToken);
    else
        pConn->m_targetInput = g_pEntitySystem->AllocPooledString("Use");

    psz = nexttoken(szToken, psz, chDelim);
    if (szToken[0] != '\0')
        pConn->m_valueOverride = g_pEntitySystem->AllocPooledString(szToken);

    psz = nexttoken(szToken, psz, chDelim);
    if (szToken[0] != '\0')
        pConn->m_flDelay = V_atofloat32(szToken);

    nexttoken(szToken, psz, chDelim);
    if (szToken[0] != '\0')
    {
        pConn->m_nTimesToFire = V_atoi(szToken);
        if (pConn->m_nTimesToFire == 0)
            pConn->m_nTimesToFire = -1;
    }
}
