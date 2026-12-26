#pragma once
// src: str ("order_generic" @ 0xe38148, "order_generic_spoof" @ 0xe38158, "order_sell_unit_spoof",
//           "order_move_unit_spoof", "order_buy_xp_spoof", "order_reroll_spoof", "order_lock_shop_spoof",
//           "order_pause_game_spoof", "order_resume_game_spoof", "order_dev_gold_spoof",
//           "order_dev_hero_spoof", "order_assign_equipment_item_spoof",
//           "order_select_item_reward_choice_spoof", "order_select_turbo_bucket_spoof",
//           "dac_iap_query_existing_purchases", "dac_iap_get_pricing", "dac_iap_purchase",
//           "dac_iap_consume", "dac_reload_localization", "dac_debug_dispatch_event",
//           "dac_force_camera_type", "Specify the SO cache type to dump the contents of\n",
//           "dac_test_prop_animation", "CDACClientUI::DestroyHUD()\n" in client.dll)
//      imp (tier0.dll!Msg, Warning, V_atoi, V_atof, ?ConMsg@@YAXPEBDZZ,
//           LoggingSystem_IsChannelEnabled, LoggingSystem_Log,
//           Plat_IAPSetHandler, Plat_IAPQueryExistingPurchases, Plat_IAPGetPricingAsync,
//           Plat_IAPPurchaseSku, Plat_IAPConsumePurchase)
// Canonical Source 2 Underlords client DAC ConCommand declarations
// (reads tier1_containers.h, entity2_variant_schema.h, panorama_event.h, panorama_panel2d.h 100% read-only).

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "client_command_args.h"
#include "tier1_containers.h"
#include "entity2_variant_schema.h"
#include "panorama_event.h"
#include "panorama_panel2d.h"

extern "C" {
__declspec(dllimport) void Msg(const char* pMsg, ...);
__declspec(dllimport) void Warning(const char* pMsg, ...);
__declspec(dllimport) int V_atoi(const char* pStr);
__declspec(dllimport) double V_atof(const char* pStr);
__declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);
__declspec(dllimport) void Plat_IAPSetHandler(void* pHandler);
__declspec(dllimport) void Plat_IAPQueryExistingPurchases();
__declspec(dllimport) void Plat_IAPGetPricingAsync(const char* pszSku);
__declspec(dllimport) void Plat_IAPPurchaseSku(const char* pszSku);
__declspec(dllimport) void Plat_IAPConsumePurchase(const char* pszToken);
}

__declspec(dllimport) void ConMsg(const char* pMsg, ...);

// RAII wrapper around frozen tier1_containers.h CUtlString (Set @ 0xbf7c40, Append @ 0xbf6b10, Purge @ 0xaf4d00)
class CScopedCommandString {
public:
    CUtlString m_Str;

    explicit CScopedCommandString(const char* pszValue) : m_Str(pszValue) {}
    const char* Get() const { return m_Str.Get(); }
    void Append(const char* pszSuffix); // src: client.dll:0xbf6b10
};
static_assert(sizeof(CScopedCommandString) == 0x08, "CScopedCommandString size");

// Order, camera & SO cache helpers
extern uint8_t g_nSpoofOrderPlayerSlot; // src: client.dll:0x1158bf0
extern void IssueClientOrderFromArgs(int nOrderType, const CCommand& args, int nFirstParamArg); // src: client.dll:0x6781e0
extern void DumpSOCacheByType(int nType, const char* pszFilter, bool bVerbose); // src: client.dll:0x64a350

class CDACCameraController;
extern CDACCameraController* GetDACCameraController(int nSplitSlot); // src: client.dll:0x638e30
extern void ForceDACCameraType(CDACCameraController* pCam, int nCameraType, float flBlendTime); // src: client.dll:0x63b600

// In-App Purchase handler singleton
class CDACIAPHandler;
extern CDACIAPHandler g_DACIAPHandler; // src: client.dll:0x107f810

// Client HUD reload & schema enum lookup
class IDACClientHUD {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Destroy(); // slot 4 (+0x20)
};
extern IDACClientHUD* g_pDACClientHUD;     // src: client.dll:0x10aed98
extern int32_t g_nDACClientLogChannel;     // src: client.dll:0x115ac8c
extern void DAC_CreateHUD();               // src: client.dll:0x67acd0

struct CSchemaEnumEntry {
    const char* m_pszName; // +0x00
    int32_t m_nValue;      // +0x08
};
static_assert(offsetof(CSchemaEnumEntry, m_nValue) == 0x08, "CSchemaEnumEntry::m_nValue");

class IClientSchemaTypeScope {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void* FindDeclaredEnum(const char* pszEnumName); // slot 3 (+0x18)
};

class IClientSchemaSystemQuery : public ISchemaSystem {
public:
    virtual IClientSchemaTypeScope* FindTypeScopeForModuleClient(const char* pszModule) = 0; // slot 13 (+0x68)
};
extern IClientSchemaSystemQuery* g_pClientSchemaSystem; // src: client.dll:0x111bc50
extern CSchemaEnumEntry* FindSchemaEnumEnumerator(void* pEnumInfo, const char* pszName); // src: client.dll:0xbf5a10
extern int32_t g_nTestPropActivity; // src: client.dll:0x115a924

// Panorama engine: ::g_pUIEngine (panorama/iuiengine.h): DispatchEvent slot 50, CreateEventFromString slot 138,
// ReloadLocalization slot 161 (formerly the IClientUIEngineCmds stand-in).
class IClientLocalizeSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68();
    virtual void ReloadLocalizationFiles(int32_t nMode, int32_t nFlags); // slot 69 (+0x228)
};

extern IClientLocalizeSystem* g_pClientLocalizeSystem;   // src: client.dll:0x111bbe8

// 24 DAC Client ConCommand callbacks
void ConCmd_dac_reload_localization(const CCommandContext& ctx, const CCommand& args);                // src: client.dll:0x161ed0
void ConCmd_dac_force_camera_type(const CCommandContext& ctx, const CCommand& args);                  // src: client.dll:0x63c520
void ConCmd_dump_so_cache(const CCommandContext& ctx, const CCommand& args);                          // src: client.dll:0x64a690
void ConCmd_order_generic(const CCommandContext& ctx, const CCommand& args);                          // src: client.dll:0x6783e0
void ConCmd_order_generic_spoof(const CCommandContext& ctx, const CCommand& args);                    // src: client.dll:0x678440
void ConCmd_order_sell_unit_spoof(const CCommandContext& ctx, const CCommand& args);                  // src: client.dll:0x678500
void ConCmd_order_move_unit_spoof(const CCommandContext& ctx, const CCommand& args);                  // src: client.dll:0x6785a0
void ConCmd_order_buy_xp_spoof(const CCommandContext& ctx, const CCommand& args);                     // src: client.dll:0x678640
void ConCmd_order_reroll_spoof(const CCommandContext& ctx, const CCommand& args);                     // src: client.dll:0x6786e0
void ConCmd_order_lock_shop_spoof(const CCommandContext& ctx, const CCommand& args);                  // src: client.dll:0x678780
void ConCmd_order_pause_game_spoof(const CCommandContext& ctx, const CCommand& args);                 // src: client.dll:0x678820
void ConCmd_order_resume_game_spoof(const CCommandContext& ctx, const CCommand& args);                // src: client.dll:0x6788c0
void ConCmd_order_dev_gold_spoof(const CCommandContext& ctx, const CCommand& args);                   // src: client.dll:0x678960
void ConCmd_order_dev_hero_spoof(const CCommandContext& ctx, const CCommand& args);                   // src: client.dll:0x678a00
void ConCmd_order_assign_equipment_item_spoof(const CCommandContext& ctx, const CCommand& args);      // src: client.dll:0x678aa0
void ConCmd_order_select_item_reward_choice_spoof(const CCommandContext& ctx, const CCommand& args);  // src: client.dll:0x678b40
void ConCmd_order_select_turbo_bucket_spoof(const CCommandContext& ctx, const CCommand& args);        // src: client.dll:0x678be0
void ConCmd_dac_test_prop_animation(const CCommandContext& ctx, const CCommand& args);                // src: client.dll:0x67a090
void ConCmd_dac_iap_query_existing_purchases(const CCommandContext& ctx, const CCommand& args);       // src: client.dll:0x67a480
void ConCmd_dac_iap_get_pricing(const CCommandContext& ctx, const CCommand& args);                    // src: client.dll:0x67a4a0
void ConCmd_dac_iap_purchase(const CCommandContext& ctx, const CCommand& args);                       // src: client.dll:0x67a4f0
void ConCmd_dac_iap_consume(const CCommandContext& ctx, const CCommand& args);                        // src: client.dll:0x67a540
void ConCmd_dac_hud_reload(const CCommandContext& ctx, const CCommand& args);                         // src: client.dll:0x67b730
void ConCmd_dac_debug_dispatch_event(const CCommandContext& ctx, const CCommand& args);               // src: client.dll:0x67b7a0
