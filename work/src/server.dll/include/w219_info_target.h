#pragma once
// src: RTTI CInfoTarget, CInfoParticleTarget; schema (work/schemas/server.dll.json: both 0x440, no own fields,
//      base CPointEntity). Spawn overrides at server.dll:0x3cc5f0 / 0x3cc9d0.
#include "../../../include/source2/server_multi_light_proxy.h"

class CInfoTarget : public CPointEntity {
public:
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x3cc5f0
};

class CInfoParticleTarget : public CPointEntity {
public:
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x3cc9d0
};
