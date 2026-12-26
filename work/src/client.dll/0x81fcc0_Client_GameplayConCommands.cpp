// src: str (8 Source 2 client gameplay/input/camera/VR-haptics/benchmark ConCommands in client.dll:0x81fcc0..0x86f290)
//      reads client_command_args.h, client_engine_concommands.h 100% read-only.
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_gameplay_concommands.h"

// client.dll:0x81fcc0 (190 B)
void ConCmd_convert_steamid(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() < 2) {
        Msg("need steamid\n");
    }
    uint32_t eUniverse = g_eCachedSteamUniverse;
    if (!eUniverse) {
        if (*SteamInternal_ContextInit(&g_SteamUtilsContextInitData)) {
            ISteamUtilsConnectedUniverse* pUtils = static_cast<ISteamUtilsConnectedUniverse*>(
                *SteamInternal_ContextInit(&g_SteamUtilsContextInitData));
            eUniverse = pUtils->GetConnectedUniverse();
            g_eCachedSteamUniverse = eUniverse;
        } else {
            eUniverse = g_eCachedSteamUniverse;
        }
    }
    CSteamIDArg steamID;
    steamID.SetFromString(args.Arg(1), eUniverse);
    const char* pszRendered = steamID.Render();
    Msg("SteamID %llu %s\n", steamID.m_steamid.m_unAll64Bits, pszRendered);
}

// client.dll:0x8278d0 (71 B)
void ConCmd_attack_up(const CCommandContext& ctx, const CCommand& args) {
    int32_t nSlot = ctx.m_nPlayerSlot;
    if (nSlot < 0) {
        nSlot = 0;
    }
    KeyButtonUp(ctx, nSlot, &g_KeyButtonAttack, args.Arg(1));
    g_nAttackKeyCounters[nSlot] = 0;
}

// client.dll:0x827920 (58 B)
void ConCmd_impulse(const CCommandContext& ctx, const CCommand& args) {
    int32_t nSlot = ctx.m_nPlayerSlot;
    if (nSlot < 0) {
        nSlot = 0;
    }
    g_nImpulseCommands[nSlot] = atoi(args.Arg(1));
}

// client.dll:0x82ad60 (228 B)
void ConCmd_camdistance_down() {
    if (g_bThirdPersonActive) {
        if (!g_CamMouseFlags.m_bDistanceMove) {
            g_CamMouseFlags.m_bMouseMove = true;
            g_CamMouseFlags.m_bDistanceMove = true;
            g_bCamMouseActive = true;
            int32_t x, y;
            g_pClientInputCursor->GetMousePosition(&x, &y, 0);
            Plat_ScreenToWindowCoords(g_pClientEngineCmdWin->GetMainWindow(), &x, &y);
            g_nCamRawMouseX = x;
            g_nCamRawMouseY = y;
            g_nCamScaledMouseX = static_cast<int32_t>(static_cast<float>(g_nCamRawMouseX) * GetClientHudScale(-1)->m_flScale);
            g_nCamScaledMouseY = static_cast<int32_t>(static_cast<float>(g_nCamRawMouseY) * GetClientHudScale(-1)->m_flScale);
        }
    } else {
        g_CamMouseFlags.m_bMouseMove = false;
        g_CamMouseFlags.m_bDistanceMove = false;
        g_bCamMouseActive = false;
    }
}

// client.dll:0x83a750 (144 B, 3 .pdata rows)
void ConCmd_vr_haptics_play_effect_number(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() > 1) {
        int32_t nIndex = atoi(args.m_ppArgv[1]);
        for (int32_t nHand = 0; nHand < 4; ++nHand) {
            if (nIndex >= 0 && nIndex < g_VRHapticEffects.Count()) {
                g_ControllerHapticsManager.PlayHapticEffect(nHand, g_VRHapticEffects[nIndex], 1.0f);
            }
        }
    } else {
        Msg("vr_haptics_play_effect_number requires index (vr_haptics_list_effects) \n");
    }
}

// client.dll:0x83a7e0 (187 B, 4 .pdata rows)
void ConCmd_vr_haptics_play_pulse(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() > 1) {
        int32_t nStrength = atoi(args.m_ppArgv[1]);
        float flDuration = -1.0f;
        if (args.ArgC() > 2) {
            flDuration = static_cast<float>(atof(args.m_ppArgv[2]));
        }
        for (int32_t nHand = 0; nHand < 4; ++nHand) {
            g_ControllerHapticsManager.PlayPulse(nHand, -1.0f, static_cast<float>(nStrength), flDuration);
        }
    } else {
        Msg("vr_haptics_play_pulse requires strength and optional duration \n");
    }
}

// client.dll:0x86f200 (138 B)
void ConCmd_perfvisualbenchmark(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    g_bPerfBenchmarkSavedDrawHud = (g_cDrawHudConVar.GetInt() != 0);
    g_cDrawHudConVar.SetValue(0);
    g_nPerfBenchmarkCurRun = 0;
    g_flPerfBenchmarkNextTime = *g_pPerfBenchmarkCurTime + 1.5f;
    g_bPerfBenchmarkFirstFrame = true;
    g_bPerfBenchmarkActive = true;
    g_pClientEngineCmdWin->ClientCmd("cancelselect");
    g_pClientEngineCmdWin->ClientCmd("host_timescale 0.0001");
}

// client.dll:0x86f290 (93 B)
void ConCmd_perfvisualbenchmark_abort(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    g_cDrawHudConVar.SetValue(static_cast<int32_t>(g_bPerfBenchmarkSavedDrawHud));
    g_bPerfBenchmarkActive = false;
    PerfVisualBenchmark_PrintResults(&g_PerfVisualBenchmark);
    g_pClientEngineCmdWin->ClientCmd("host_timescale 0");
    g_pClientEngineCmdWin->ClientCmd("toggleconsole");
}
