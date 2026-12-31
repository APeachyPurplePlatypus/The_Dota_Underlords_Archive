#pragma once

#include "client_dac_input.h"
#include "usercmd.h"

// src: public SDK input.h, CInput::CVerifiedUserCmd
struct CVerifiedUserCmd {
    CUserCmd m_cmd;
    uint32_t m_crc;
};
static_assert(sizeof(CVerifiedUserCmd) == 0x350, "CVerifiedUserCmd size");

inline void CClientInput::ClearCommandBuffers() {
    m_KeyList.Reset();
    delete[] m_pCommands;
    m_pCommands = nullptr;
    delete[] m_pVerifiedCommands;
    m_pVerifiedCommands = nullptr;
}
