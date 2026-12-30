// src: RTTI (.?AVC_HLTVCamera@@ in client.dll:0x865390, vtable 0xe8bb70 slot 1);
//      public Source SDK 2013 hltvcamera.cpp C_HLTVCamera::FireGameEvent (1,121 B, 9 chunks).

#include <string.h>

#include "source2/client_gamemovement.h"
#include "source2/client_hltv_camera.h"
#include "source2/interfaces/ivengineclient2.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy
}

extern float AngleNormalize(float angle); // src: client.dll:0xad5880
extern bool g_bClientIsHLTV;              // src: client.dll:0x118e821
extern ConVar spec_autodirector;          // src: client.dll:0x1172e40 (m_pParent @ 0x1172e78)

static inline void NormalizeAngles(QAngle& angles) {
    angles.x = AngleNormalize(angles.x);
    angles.y = AngleNormalize(angles.y);
    angles.z = AngleNormalize(angles.z);
}

static inline void SetCameraAngleLocal(C_HLTVCamera* pCam, const QAngle& targetAngle) {
    pCam->m_aCamAngle = targetAngle;
    NormalizeAngles(pCam->m_aCamAngle);
    pCam->m_flLastAngleUpdateTime = gpGlobals->m_flRealTime;
}

static const int OBS_MODE_FIXED = 3;
static const int OBS_MODE_IN_EYE = 4;
static const int OBS_MODE_CHASE = 5;
static const int OBS_MODE_ROAMING = 6;

void C_HLTVCamera::FireGameEvent(IGameEvent* event) {
    if (!g_bClientIsHLTV) {
        return;
    }

    const char* type = event->GetName();

    if (strcmp("hltv_title", type) == 0) {
        _V_strncpy(m_szTitleText, event->GetString("text"), sizeof(m_szTitleText));
        return;
    }

    if (!spec_autodirector.GetInt()) {
        bool bNoOverride = g_pTVTransmitAllConVar
            ? (static_cast<ConVar*>(g_pTVTransmitAllConVar)->GetInt() == 0)
            : !g_pEngineClient->IsConnected();
        if (!bNoOverride) {
            return;
        }
    }

    if (strcmp("hltv_cameraman", type) == 0) {
        Reset();
        m_nCameraMode = OBS_MODE_ROAMING;
        m_iCameraMan = event->GetInt("index");
        return;
    }

    if (strcmp("hltv_fixed", type) == 0) {
        m_iCameraMan = 0;

        m_vCamOrigin.x = static_cast<float>(event->GetInt("posx"));
        m_vCamOrigin.y = static_cast<float>(event->GetInt("posy"));
        m_vCamOrigin.z = static_cast<float>(event->GetInt("posz"));

        QAngle angle;
        angle.x = static_cast<float>(event->GetInt("theta"));
        angle.y = static_cast<float>(event->GetInt("phi"));
        angle.z = 0.0f;

        if (m_nCameraMode != OBS_MODE_FIXED) {
            SetMode(OBS_MODE_FIXED);
            SetCameraAngleLocal(this, angle);
            m_flFOV = event->GetFloat("fov", 90.0f);
        }

        SetPrimaryTarget(event->GetInt("target"));

        if (m_iTraget1 == 0) {
            SetCameraAngleLocal(this, angle);
        }
        return;
    }

    if (strcmp("hltv_chase", type) == 0) {
        bool bInEye = event->GetBool("ineye");
        bool bIsInChase = (m_nCameraMode == OBS_MODE_IN_EYE || m_nCameraMode == OBS_MODE_CHASE);

        if (spec_autodirector.GetInt() || !bIsInChase) {
            SetMode(bInEye ? OBS_MODE_IN_EYE : OBS_MODE_CHASE);
        }

        m_iCameraMan = 0;
        m_iTraget2 = event->GetInt("target2");
        m_flDistance = event->GetFloat("distance", m_flDistance);
        m_flOffset = event->GetFloat("offset", m_flOffset);
        m_flTheta = event->GetFloat("theta", m_flTheta);
        m_flPhi = event->GetFloat("phi", m_flPhi);
        m_flFOV = event->GetFloat("fov", 90.0f);
        m_flInertia = event->GetFloat("inertia", 30.0f) / 10.0f;
        if (m_flInertia <= 0.0f) {
            m_flInertia = 3.0f;
        }
        SetPrimaryTarget(event->GetInt("target1"));
        return;
    }

    if (strcmp("hltv_versioninfo", type) == 0) {
        m_nVersion = event->GetInt("version");
        return;
    }
}
