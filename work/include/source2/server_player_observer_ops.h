#pragma once
// Observer methods of CBasePlayer that server_entities.h does not declare.
// src: public Source SDK game/server/player.cpp.
#include "server_entities.h"

class CBasePlayerObserverOps : public CBasePlayer {
public:
    void StopObserverMode(); // server.dll:0x8e3570 (164 B, slot 458 of .?AVCBasePlayer@@)
};
static_assert(sizeof(CBasePlayerObserverOps) == sizeof(CBasePlayer), "CBasePlayerObserverOps adds no fields");
