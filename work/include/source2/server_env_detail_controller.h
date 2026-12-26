#pragma once
#include "server_entities.h"

// src: schema - server.dll CEnvDetailController derives directly from CBaseEntity.
class CEnvDetailController : public CBaseEntity {
public:
    ~CEnvDetailController() override;

    float m_flFadeStartDist;
    float m_flFadeEndDist;
};
static_assert(sizeof(CEnvDetailController) == 0x448, "server detail controller layout");

// src: guess - active controller pointer at server.dll:0x12b5808.
extern CEnvDetailController* g_pEnvDetailController;
