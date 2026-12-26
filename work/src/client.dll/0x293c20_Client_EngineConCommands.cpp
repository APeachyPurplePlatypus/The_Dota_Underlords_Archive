// src: str (10 Source 2 client engine/camera/visibility/VR-haptics/voice
//           ConCommands & helpers in client.dll:0x293c20..0x8b7460 — 12 .pdata rows / 796 B)
//      reads concommand_base.h, tier1_containers.h, and client_entities.h 100% read-only.
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_engine_concommands.h"

// client.dll:0x293c20 (70 B)
void ConCmd_url_execute(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    const char* pszMatch = strstr(args.Arg(1), "//");
    if (pszMatch) {
        g_pClientURLHandler->ExecuteURL(pszMatch + 2);
    }
}

// client.dll:0x6ceda0 (78 B)
void ConCmd_toggle_dota_specific_culling(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    g_cDotaSpecificCulling.SetValue(g_cDotaSpecificCulling.GetInt() == 0 ? 1 : 0);
    Msg("r_DotaSpecificCulling is %s\n", g_cDotaSpecificCulling.GetInt() != 0 ? "true" : "false");
}

// client.dll:0x748ee0 (70 B)
void ConCmd_ar_fade_in(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() != 2) {
        Warning("usage - ar_fade_in <duration in seconds>\n\tSpecify negative seconds to keep faded out.\n");
        return;
    }
    Plat_FloatTime();
    V_atof(args.Arg(1));
}

// client.dll:0x7c5ee0 (80 B)
void ConCmd_cl_updatevisibility(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (!g_pClientEntityListForVis) {
        return;
    }
    CClientEntityIterator iter(nullptr, nullptr);
    for (C_BaseEntity* pEnt = iter.Next(); pEnt != nullptr; pEnt = iter.Next()) {
        pEnt->OnShadowEffectChanged();
    }
}

// client.dll:0x82aab0 (51 B)
void ConCmd_cam_command(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() < 2) {
        Msg("cam_command <0, 1, or 2>\n");
        return;
    }
    g_nThirdPersonCameraMode = V_atoi(args.m_ppArgv[1]);
}

// client.dll:0x82ab70 (89 B)
void ConCmd_firstperson(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    g_bThirdPersonActive = false;
    g_nThirdPersonCameraMode = 0;
    if (g_pCameraLocalPlayer) {
        g_pCameraLocalPlayer->SetThirdPersonMode(false);
    }
    g_cThirdPersonShoulder.SetValue(0);
    g_cCamIdealYawTarget.SetValue(g_cCamIdealYawDefaultSource.GetDefault());
}

// client.dll:0x82abd0 (96 B)
void ConCmd_thirdpersonshoulder(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (g_cThirdPersonShoulder.GetInt() != 0) {
        g_nThirdPersonCameraMode = 2;
        g_cThirdPersonShoulder.SetValue(0);
        g_cCamIdealYawTarget.SetValue(g_cCamIdealYawDefaultSource.GetDefault());
    } else {
        g_nThirdPersonCameraMode = 1;
        g_cThirdPersonShoulder.SetValue(1);
    }
}

// client.dll:0x83a510 (186 B, 3 .pdata rows)
void ConCmd_vr_haptics_list_effects(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (LoggingSystem_IsChannelEnabled(g_nClientGeneralLogChannel, static_cast<LoggingSeverity_t>(1))) {
        LoggingSystem_Log(g_nClientGeneralLogChannel, static_cast<LoggingSeverity_t>(1), "Found %d haptic effects\n", g_VRHapticEffects.Count());
    }
    for (int i = 0; i < g_VRHapticEffects.Count(); ++i) {
        if (LoggingSystem_IsChannelEnabled(g_nClientGeneralLogChannel, static_cast<LoggingSeverity_t>(1))) {
            LoggingSystem_Log(g_nClientGeneralLogChannel, static_cast<LoggingSeverity_t>(1), "\t%d: %s\n", i, g_VRHapticEffects[i]->m_Name.Get());
        }
    }
}

// client.dll:0x8adc70 (50 B)
void VoiceStatus_HandleReqStateMsg(CVoiceStatus* pStatus) {
    if (g_cVoiceStatusDebug.GetInt() != 0) {
        Msg("CVoiceStatus::HandleReqStateMsg\n");
    }
    VoiceStatus_UpdateServerState(pStatus, true);
}

// client.dll:0x8b7460 (26 B)
void ConCmd_video_mode_screenshots(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    HudTakeVideoModeScreenshots(GetClientHud(-1));
}
