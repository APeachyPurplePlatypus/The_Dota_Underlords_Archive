#pragma once
// src: RTTI (.?AVCInfoIntermission@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CInfoIntermission 0x440 [0 fields]);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CInfoIntermission engine header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

class CEntityKeyValues;

extern QAngle vec3_angle;                    // src: server.dll:0x12557b0

bool Server_IntermissionKVHasKey(const CEntityKeyValues* pKV, uint32_t nKeyHash); // src: server.dll:0xb38060
void Server_IntermissionKVRemoveKey(CEntityKeyValues* pKV, uint32_t nKeyHash);    // src: server.dll:0xb38390
void Server_IntermissionSetAbsAngles(CGameSceneNode* pNode, const QAngle& ang);   // src: server.dll:0x7598b0

// ---- CInfoIntermission (schema server.dll.json: sizeof 0x440, 0 fields, inherits CBaseEntity) ----
class CInfoIntermission : public CBaseEntity {
public:
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x86eaf0 (325 B)
    void Think() override;             // server.dll:0x86ec40 (208 B, slot 123)
};
static_assert(sizeof(CInfoIntermission) == 0x440, "CInfoIntermission size");
