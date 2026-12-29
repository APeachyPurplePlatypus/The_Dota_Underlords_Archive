// src: RTTI (.?AVCBasePlayer@@, vtable slot 519 +0x1038); public Source SDK game/server/player.cpp CBasePlayer::PlayerRunCommand;
//      str "developer" (server.dll:0x64b70 -> 0x127dff0), "xc_crouch_debounce" (server.dll:0x7b980 -> 0x128a150).

#include "source2/tier1/convar.h"
#include "source2/server_curtime.h"
#include "source2/dac_player_move.h"

static constexpr uint32_t FL_FROZEN = (1u << 5); // public Source SDK shareddefs.h
static constexpr uint64_t IN_DUCK = (1ull << 2); // public Source SDK in_buttons.h

extern ConVar developer;          // src: str "developer" (server.dll:0x127dff0)
extern ConVar xc_crouch_debounce; // src: str "xc_crouch_debounce" (server.dll:0x128a150)
extern CDACPlayerMove g_PlayerMove; // src: RTTI .?AVCDACPlayerMove@@ (server.dll:0x11f10a0, vtable 0xe0a5c0)

static inline CPlayerMove* PlayerMove() { return &g_PlayerMove; }

// server.dll:0x8e5d90 (296 B)
void CBasePlayer::PlayerRunCommand(CUserCmd* ucmd, IMoveHelper* moveHelper) {
    m_touchedPhysObject = false;

    if (m_nSnapFixAngle == 0) {
        m_pl.v_angle = ucmd->viewangles;
    }

    if ((m_fFlags & FL_FROZEN) ||
        (!developer.GetInt() && gpGlobals->m_eLoadType == MapLoad_NewGame && CurTime() < 3.0f)) {
        ucmd->forwardmove = 0.0f;
        ucmd->sidemove = 0.0f;
        ucmd->upmove = 0.0f;
        ucmd->buttons = 0;
        ucmd->impulse = 0;
        ucmd->viewangles = m_pl.v_angle;
    } else if (m_bDuckToggled) {
        if (xc_crouch_debounce.GetInt()) {
            m_bDuckToggled = false;
            xc_crouch_debounce.SetValue(0);
        } else {
            ucmd->buttons |= IN_DUCK;
        }
    }

    PlayerMove()->RunCommand(this, ucmd, moveHelper);
}
