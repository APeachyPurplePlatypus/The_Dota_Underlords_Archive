#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/client_input_commands.h"
#include "source2/interfaces/iengineservicemgr.h"
#include "source2/interfaces/iinputsystem.h"
#include "source2/tier0_commandline.h"
#include "source2/tier0_memalloc.h"
#include <string.h>

extern Vector vec3_origin; // src: client.dll:0x111d0b0
extern QAngle vec3_angle;  // src: client.dll:0x111d0c0

// src: guess - tracked object defaults, client.dll:0x2fcc10
void UserCmdTrackedObject_t::Reset()
{
    m_vecPos00 = vec3_origin;
    m_ang0C = vec3_angle;
    m_vec18 = vec3_origin;
    m_vec24 = vec3_origin;
    m_ang30 = vec3_angle;
    m_n3C = 0;
    m_vec40 = vec3_origin;
    m_ang4C = vec3_angle;
    m_vec58 = vec3_origin;
    m_vec64 = vec3_origin;
    m_vec70 = vec3_origin;
    m_flValues7C[0] = 0.0f;
    m_flValues7C[1] = 0.0f;
    m_flValues7C[2] = 0.0f;
    m_flValues7C[3] = 0.0f;
    m_flValues7C[4] = 0.0f;
    m_flValues7C[5] = 0.0f;
    m_flValues7C[6] = 0.0f;
    m_flValues7C[7] = 0.0f;
    m_flValues7C[8] = 0.0f;
    m_flValues7C[9] = 0.0f;
    m_flValues7C[10] = 0.0f;
    m_flValues7C[11] = 0.0f;
    m_flValues7C[12] = 0.0f;
    m_flValues7C[13] = 0.0f;
    m_flValues7C[14] = 0.0f;
}

// src: public SDK in_mouse.cpp, inlined in client.dll:0x82a3c0
inline void CClientInput::InitMouse()
{
    // Windows returns two acceleration thresholds followed by the speed setting.
    constexpr int speed = 2;
    m_fMouseInitialized = false;
    m_fMouseActive = false;
    m_fMouseParmsValid = false;
    m_fRestoreSPI = false;
    memset(m_MouseParams, 0, sizeof(m_MouseParams));
    m_MouseParams[speed].value = 1;
    m_fMouseIntercepting = false;

    if (CommandLine()->FindParm("-nomouse"))
        return;

    m_flAccumulatedMouseX = m_flAccumulatedMouseY = 0;
    m_fMouseInitialized = true;
    m_fMouseParmsValid = false;
    if (!CommandLine()->FindParm("-useforcedmparms"))
        return;

    int params[3];
    m_fMouseParmsValid = g_pInputSystem->GetMouseParams(params, 3);
    for (int i = 0; i < 3; ++i)
        m_MouseParams[i].value = params[i];
    if (!m_fMouseParmsValid)
        return;

    if (CommandLine()->FindParm("-noforcemspd"))
        m_MouseParams[speed].value = m_MouseParams[speed].original;
    else
        m_MouseParams[speed].force = true;

    if (CommandLine()->FindParm("-noforcemaccel")) {
        m_MouseParams[0].value = m_MouseParams[0].original;
        m_MouseParams[1].value = m_MouseParams[1].original;
    } else {
        m_MouseParams[0].force = true;
        m_MouseParams[1].force = true;
    }
}

// src: RTTI CClientInput, client.dll:0x82a3c0
void CClientInput::Init()
{
    constexpr int MULTIPLAYER_BACKUP = 150;
    m_pInputContext = g_pEngineServiceMgr->GetEngineInputContext();
    m_pCommands = new CUserCmd[MULTIPLAYER_BACKUP];
    m_pVerifiedCommands = new CVerifiedUserCmd[MULTIPLAYER_BACKUP];

    InitMouse();

    constexpr const char* name = "in_jlook";
    const char* lookup = name;
    if (m_KeyList.FindKey(lookup) == m_KeyList.InvalidIndex()) {
        char* key = new char[strlen(name) + 1];
        strcpy(key, name);
        m_KeyList.InsertWithDupes(key, &in_jlook);
    }
    InitControllerCommands();
    m_bJoystickInitialized = false;
}
