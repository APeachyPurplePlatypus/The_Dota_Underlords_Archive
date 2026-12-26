// src: RTTI .?AVCBeam@@ slot 86 (CBaseEntity body); Source SDK game/server/baseentity.cpp AddContext(const char*).
#include "source2/server_entities.h"

const char* SplitContext(const char* raw, char* key, int keylen, char* value, int valuelen, float* duration, const char* entireContext); // src: server.dll:0xbd6b00
void Server_EntityAddContext(CBaseEntity* pEntity, const char* pszName, const char* pszValue, float flDuration);                       // src: server.dll:0x7ddde0 (Source SDK AddContext(name, value, duration))

inline float CurTime() {
    if (!gpGlobals)
        return 0.0f;
    return gpGlobals->GetCurTime();
}

// server.dll:0x7ddcd0 (268 B)
void CBaseEntity::AddContext(const char* contextName) {
    char key[128];
    char value[128];
    float duration;

    const char* p = contextName;
    while (p) {
        duration = 0.0f;
        p = SplitContext(p, key, sizeof(key), value, sizeof(value), &duration, contextName);
        if (duration)
            duration += CurTime();
        Server_EntityAddContext(this, key, value, duration);
    }
}
