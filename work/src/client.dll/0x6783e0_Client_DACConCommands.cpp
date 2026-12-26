// src: str (24 Underlords client DAC ConCommands in client.dll:0x161ed0..0x67b7a0, 26 .pdata rows / 2,553 B)
//      order_* (14), dac_iap_* (4), dac_reload_localization, dac_force_camera_type, dump_so_cache,
//      dac_test_prop_animation, dac_hud_reload, dac_debug_dispatch_event (3 chain rows).
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_dac_concommands.h"

static inline void DispatchSpoofOrder(const CCommand& args, uint32_t nMinArgc, uint32_t nExpectedParams, int nOrderType) {
    if (static_cast<uint32_t>(args.ArgC()) < nMinArgc) {
        Msg("Too few parameters provided. Expected at least %u parameters\n", nExpectedParams);
        return;
    }
    g_nSpoofOrderPlayerSlot = static_cast<uint8_t>(V_atoi(args.Arg(1)));
    IssueClientOrderFromArgs(nOrderType, args, 2);
    g_nSpoofOrderPlayerSlot = 0;
}

// client.dll:0x161ed0 (53 B)
void ConCmd_dac_reload_localization(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (g_pUIEngine) {
        g_pUIEngine->ReloadLocalization();
    }
    g_pClientLocalizeSystem->ReloadLocalizationFiles(2, 0);
}

// client.dll:0x63c520 (127 B)
void ConCmd_dac_force_camera_type(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() != 3) {
        ConMsg("Usage:  dac_force_camera_type < type: 0-Dashboard, 1-Game, 2-Tracking Combatants, 3-Traveling> <blendTime>\n");
        return;
    }
    int nCameraType = atoi(args.m_ppArgv[1]);
    float flBlendTime = static_cast<float>(V_atof(args.Arg(2)));
    ForceDACCameraType(GetDACCameraController(-1), nCameraType, flBlendTime);
}

// client.dll:0x64a690 (61 B)
void ConCmd_dump_so_cache(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() < 2) {
        Msg("Specify the SO cache type to dump the contents of\n");
        return;
    }
    DumpSOCacheByType(V_atoi(args.m_ppArgv[1]), "", true);
}

// client.dll:0x6783e0 (83 B)
void ConCmd_order_generic(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (static_cast<uint32_t>(args.ArgC()) < 2u) {
        Msg("Too few parameters provided. Expected at least %u parameters\n", 0);
        return;
    }
    int nOrder = V_atoi(args.Arg(1));
    IssueClientOrderFromArgs(nOrder, args, 2);
}

// client.dll:0x678440 (140 B)
void ConCmd_order_generic_spoof(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (static_cast<uint32_t>(args.ArgC()) < 3u) {
        Msg("Too few parameters provided. Expected at least %u parameters\n", 1);
        return;
    }
    g_nSpoofOrderPlayerSlot = static_cast<uint8_t>(V_atoi(args.Arg(1)));
    int nOrder = (static_cast<uint32_t>(args.ArgC()) > 2u) ? V_atoi(args.Arg(2)) : 0;
    IssueClientOrderFromArgs(nOrder, args, 3);
    g_nSpoofOrderPlayerSlot = 0;
}

// client.dll:0x678500 (101 B)
void ConCmd_order_sell_unit_spoof(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    DispatchSpoofOrder(args, 3u, 2u, 2);
}

// client.dll:0x6785a0 (102 B)
void ConCmd_order_move_unit_spoof(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    DispatchSpoofOrder(args, 5u, 4u, 3);
}

// client.dll:0x678640 (102 B)
void ConCmd_order_buy_xp_spoof(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    DispatchSpoofOrder(args, 2u, 1u, 4);
}

// client.dll:0x6786e0 (102 B)
void ConCmd_order_reroll_spoof(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    DispatchSpoofOrder(args, 2u, 1u, 5);
}

// client.dll:0x678780 (102 B)
void ConCmd_order_lock_shop_spoof(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    DispatchSpoofOrder(args, 3u, 2u, 6);
}

// client.dll:0x678820 (102 B)
void ConCmd_order_pause_game_spoof(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    DispatchSpoofOrder(args, 2u, 1u, 16);
}

// client.dll:0x6788c0 (102 B)
void ConCmd_order_resume_game_spoof(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    DispatchSpoofOrder(args, 2u, 1u, 17);
}

// client.dll:0x678960 (102 B)
void ConCmd_order_dev_gold_spoof(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    DispatchSpoofOrder(args, 3u, 2u, 9);
}

// client.dll:0x678a00 (102 B)
void ConCmd_order_dev_hero_spoof(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    DispatchSpoofOrder(args, 4u, 3u, 12);
}

// client.dll:0x678aa0 (102 B)
void ConCmd_order_assign_equipment_item_spoof(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    DispatchSpoofOrder(args, 4u, 3u, 7);
}

// client.dll:0x678b40 (102 B)
void ConCmd_order_select_item_reward_choice_spoof(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    DispatchSpoofOrder(args, 4u, 3u, 8);
}

// client.dll:0x678be0 (102 B)
void ConCmd_order_select_turbo_bucket_spoof(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    DispatchSpoofOrder(args, 4u, 3u, 39);
}

// client.dll:0x67a090 (252 B)
void ConCmd_dac_test_prop_animation(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() < 2) {
        Warning("dac_test_prop_animation: requires activity to trigger.\n");
    }
    const char* pszName = args.Arg(1);
    CSchemaEnumEntry* pEntry = FindSchemaEnumEnumerator(
        g_pClientSchemaSystem->FindTypeScopeForModuleClient("client.dll")->FindDeclaredEnum("GameActivity_t"),
        pszName);
    if (!pEntry) {
        const char* pszFallback = args.Arg(1);
        pEntry = FindSchemaEnumEnumerator(
            g_pClientSchemaSystem->FindTypeScopeForModuleClient("client.dll")->FindDeclaredEnum("BaseActivity_t"),
            pszFallback);
        if (!pEntry) {
            Warning("Error starting activity '%s' - activity not found.\n", args.Arg(1));
            return;
        }
    }
    g_nTestPropActivity = pEntry->m_nValue;
}

// client.dll:0x67a480 (28 B)
void ConCmd_dac_iap_query_existing_purchases(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    Plat_IAPSetHandler(&g_DACIAPHandler);
    Plat_IAPQueryExistingPurchases();
}

// client.dll:0x67a4a0 (77 B)
void ConCmd_dac_iap_get_pricing(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() < 2) {
        Warning("dac_iap_get_pricing requires a sku\n");
        return;
    }
    Plat_IAPSetHandler(&g_DACIAPHandler);
    Plat_IAPGetPricingAsync(args.Arg(1));
}

// client.dll:0x67a4f0 (77 B)
void ConCmd_dac_iap_purchase(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() < 2) {
        Warning("dac_iap_purchase requires a sku\n");
        return;
    }
    Plat_IAPSetHandler(&g_DACIAPHandler);
    Plat_IAPPurchaseSku(args.Arg(1));
}

// client.dll:0x67a540 (77 B)
void ConCmd_dac_iap_consume(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() < 2) {
        Warning("dac_iap_consume requires a purchase token\n");
        return;
    }
    Plat_IAPSetHandler(&g_DACIAPHandler);
    Plat_IAPConsumePurchase(args.Arg(1));
}

// client.dll:0x67b730 (102 B)
void ConCmd_dac_hud_reload(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    (void)args;
    if (g_pDACClientHUD) {
        if (LoggingSystem_IsChannelEnabled(g_nDACClientLogChannel, static_cast<LoggingSeverity_t>(1))) {
            LoggingSystem_Log(g_nDACClientLogChannel, static_cast<LoggingSeverity_t>(1), "CDACClientUI::DestroyHUD()\n");
        }
        if (g_pDACClientHUD) {
            g_pDACClientHUD->Destroy();
            g_pDACClientHUD = nullptr;
        }
        DAC_CreateHUD();
    }
}

// client.dll:0x67b7a0 (253 B, 3 .pdata rows)
void ConCmd_dac_debug_dispatch_event(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (args.ArgC() < 2) {
        ConMsg("Usage:  dac_debug_dispatch_event eventName\n");
        return;
    }
    const char* pszEnd = nullptr;
    CScopedCommandString strEvent(args.ArgS());
    if (!strstr(strEvent.Get(), "(") && !strstr(strEvent.Get(), ")")) {
        strEvent.Append("()");
    }
    panorama::IUIEvent* pEvent = g_pUIEngine->CreateEventFromString(nullptr, strEvent.Get(), &pszEnd);
    if (pEvent) {
        g_pUIEngine->DispatchEvent(pEvent);
    }
}
