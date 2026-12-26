#pragma once

#include "entity_common.h"

// src: RTTI - client.dll vtable 0xea4688, deleting destructor 0x5d8230.
class CSmokeFogOverlaySystem : public CAutoGameSystem {
public:
    void GameInit(const EventGameInit_t& msg) override; // 0x8c5f30
    void SetGameSystemGlobal(IGameSystem* pSystem) override; // 0x8c68a0
    void v37() override; // 0x8c6880
    ~CSmokeFogOverlaySystem() override;

private:
    // src: guess - widths from factory zeroing. Only +0x14 is explicitly reset
    // on construction, GameInit and client entity cleanup (0x81cc47).
    uint32_t m_unk10;
    uint32_t m_nOverlayState = 0;
    uint64_t m_unk18;
    uint64_t m_unk20;
};
static_assert(sizeof(CSmokeFogOverlaySystem) == 0x28, "smoke fog overlay size");
