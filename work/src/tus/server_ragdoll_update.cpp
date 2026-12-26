// src: RTTI .?AVCRagdoll@@ (server.dll); link-time group: gpGlobals is read before the float stores, see server_gpglobals.h
#include "source2/server_entities.h"
#include "include/server_gpglobals.h"

static inline float CurTime()
{
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

static inline float RenderTime()
{
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetRenderTime();
}

#include "include/ragdoll_update.h"
