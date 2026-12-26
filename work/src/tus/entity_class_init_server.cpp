// src: str (all 620 authentic server.dll CEntityClass static registration initializers & getters,
//      553..702 B = 399,307 B; per-instance .rdata designer/class/base/description strings).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, /d2OptimizeMagicStatics-).

#include "source2/entity_class_init.h"

namespace ServerEntityClassInit {
using namespace EntityClassInit;

extern CEntityClass* g_pCache_InitEntityClass_CPointClientUIWorldPanel;
void InitEntityClass_CPointClientUIWorldPanel() { // src: server.dll:0x0019d0 (587 B) "CPointClientUIWorldPanel"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPointClientUIWorldPanel;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_clientui_world_panel", "CPointClientUIWorldPanel", "CPointClientUIWorldPanel", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPointClientUIWorldPanel = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPointClientUIWorldPanel = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability;
void InitEntityClass_CDAC_Ability() { // src: server.dll:0x0027a0 (587 B) "CDAC_Ability"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_NPC;
void InitEntityClass_CDAC_NPC() { // src: server.dll:0x002e50 (587 B) "CDAC_NPC"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_NPC;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "dac_npc", "CDAC_NPC", "CDAC_NPC", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_NPC = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_NPC = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDACPlayer;
void InitEntityClass_CDACPlayer() { // src: server.dll:0x0030d0 (587 B) "CDACPlayer"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDACPlayer;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "player", "CDACPlayer", "CDACPlayer", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDACPlayer = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDACPlayer = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Underlord_Thinker;
void InitEntityClass_CDAC_Underlord_Thinker() { // src: server.dll:0x003350 (587 B) "CDAC_Underlord_Thinker"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Underlord_Thinker;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "dac_underlord_thinker", "CDAC_Underlord_Thinker", "CDAC_Underlord_Thinker", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Underlord_Thinker = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Underlord_Thinker = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Lich_ChainFrost_3star;
void InitEntityClass_CDAC_Ability_Lich_ChainFrost_3star() { // src: server.dll:0x013a60 (587 B) "CDAC_Ability_Lich_ChainFrost_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Lich_ChainFrost_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "lich_3star", "CDAC_Ability_Lich_ChainFrost_3star", "CDAC_Ability_Lich_ChainFrost_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Lich_ChainFrost_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Lich_ChainFrost_3star = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_WildAlliance_WrathOfNature;
void InitEntityClass_CDAC_Ability_WildAlliance_WrathOfNature() { // src: server.dll:0x013ce0 (587 B) "CDAC_Ability_WildAlliance_WrathOfNature"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_WildAlliance_WrathOfNature;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "wild_alliance_wrath_of_nature", "CDAC_Ability_WildAlliance_WrathOfNature", "CDAC_Ability_WildAlliance_WrathOfNature", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_WildAlliance_WrathOfNature = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_WildAlliance_WrathOfNature = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Aegis;
void InitEntityClass_CDAC_Item_Aegis() { // src: server.dll:0x017090 (587 B) "CDAC_Item_Aegis"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Aegis;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "aegis_new", "CDAC_Item_Aegis", "CDAC_Item_Aegis", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Aegis = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Aegis = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_AeonDisk;
void InitEntityClass_CDAC_Item_AeonDisk() { // src: server.dll:0x0174f0 (587 B) "CDAC_Item_AeonDisk"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_AeonDisk;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "aeon_disk", "CDAC_Item_AeonDisk", "CDAC_Item_AeonDisk", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_AeonDisk = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_AeonDisk = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_ArcaneBoots;
void InitEntityClass_CDAC_Item_ArcaneBoots() { // src: server.dll:0x017950 (587 B) "CDAC_Item_ArcaneBoots"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_ArcaneBoots;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "arcane_boots_new", "CDAC_Item_ArcaneBoots", "CDAC_Item_ArcaneBoots", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_ArcaneBoots = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_ArcaneBoots = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Armlet;
void InitEntityClass_CDAC_Item_Armlet() { // src: server.dll:0x017cc0 (587 B) "CDAC_Item_Armlet"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Armlet;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "armlet", "CDAC_Item_Armlet", "CDAC_Item_Armlet", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Armlet = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Armlet = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_CraniumBasher;
void InitEntityClass_CDAC_Item_CraniumBasher() { // src: server.dll:0x018580 (587 B) "CDAC_Item_CraniumBasher"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_CraniumBasher;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "basher_new", "CDAC_Item_CraniumBasher", "CDAC_Item_CraniumBasher", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_CraniumBasher = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_CraniumBasher = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_BattleFury;
void InitEntityClass_CDAC_Item_BattleFury() { // src: server.dll:0x0188f0 (587 B) "CDAC_Item_BattleFury"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_BattleFury;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "battle_fury_new", "CDAC_Item_BattleFury", "CDAC_Item_BattleFury", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_BattleFury = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_BattleFury = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_BigTimeContract;
void InitEntityClass_CDAC_Item_BigTimeContract() { // src: server.dll:0x018c60 (587 B) "CDAC_Item_BigTimeContract"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_BigTimeContract;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "big_time_contract", "CDAC_Item_BigTimeContract", "CDAC_Item_BigTimeContract", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_BigTimeContract = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_BigTimeContract = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Black_King_Bar;
void InitEntityClass_CDAC_Item_Black_King_Bar() { // src: server.dll:0x0190c0 (587 B) "CDAC_Item_Black_King_Bar"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Black_King_Bar;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "black_king_bar_new", "CDAC_Item_Black_King_Bar", "CDAC_Item_Black_King_Bar", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Black_King_Bar = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Black_King_Bar = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_BladeMail;
void InitEntityClass_CDAC_Item_BladeMail() { // src: server.dll:0x019430 (587 B) "CDAC_Item_BladeMail"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_BladeMail;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "blade_mail_new", "CDAC_Item_BladeMail", "CDAC_Item_BladeMail", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_BladeMail = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_BladeMail = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_BlinkDagger;
void InitEntityClass_CDAC_Item_BlinkDagger() { // src: server.dll:0x0197a0 (587 B) "CDAC_Item_BlinkDagger"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_BlinkDagger;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "blink_dagger_new", "CDAC_Item_BlinkDagger", "CDAC_Item_BlinkDagger", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_BlinkDagger = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_BlinkDagger = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Bloodthorn;
void InitEntityClass_CDAC_Item_Bloodthorn() { // src: server.dll:0x019c00 (587 B) "CDAC_Item_Bloodthorn"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Bloodthorn;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "bloodthorn_new", "CDAC_Item_Bloodthorn", "CDAC_Item_Bloodthorn", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Bloodthorn = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Bloodthorn = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_BruteHat;
void InitEntityClass_CDAC_Item_BruteHat() { // src: server.dll:0x019f70 (587 B) "CDAC_Item_BruteHat"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_BruteHat;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "brute_hat", "CDAC_Item_BruteHat", "CDAC_Item_BruteHat", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_BruteHat = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_BruteHat = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Butterfly;
void InitEntityClass_CDAC_Item_Butterfly() { // src: server.dll:0x01a2e0 (587 B) "CDAC_Item_Butterfly"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Butterfly;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "butterfly", "CDAC_Item_Butterfly", "CDAC_Item_Butterfly", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Butterfly = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Butterfly = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_ChainMail;
void InitEntityClass_CDAC_Item_ChainMail() { // src: server.dll:0x01a830 (587 B) "CDAC_Item_ChainMail"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_ChainMail;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "chainmail_new", "CDAC_Item_ChainMail", "CDAC_Item_ChainMail", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_ChainMail = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_ChainMail = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_ClaymoreOld;
void InitEntityClass_CDAC_Item_ClaymoreOld() { // src: server.dll:0x01ff50 (587 B) "CDAC_Item_ClaymoreOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_ClaymoreOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "claymore", "CDAC_Item_ClaymoreOld", "CDAC_Item_ClaymoreOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_ClaymoreOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_ClaymoreOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_BloodboundHat;
void InitEntityClass_CDAC_Item_BloodboundHat() { // src: server.dll:0x0201d0 (587 B) "CDAC_Item_BloodboundHat"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_BloodboundHat;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "bloodbound_hat", "CDAC_Item_BloodboundHat", "CDAC_Item_BloodboundHat", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_BloodboundHat = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_BloodboundHat = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_VoidStoneOld;
void InitEntityClass_CDAC_Item_VoidStoneOld() { // src: server.dll:0x020450 (587 B) "CDAC_Item_VoidStoneOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_VoidStoneOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "void_stone", "CDAC_Item_VoidStoneOld", "CDAC_Item_VoidStoneOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_VoidStoneOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_VoidStoneOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_ManaSponge;
void InitEntityClass_CDAC_Item_ManaSponge() { // src: server.dll:0x0206d0 (587 B) "CDAC_Item_ManaSponge"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_ManaSponge;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "mana_sponge", "CDAC_Item_ManaSponge", "CDAC_Item_ManaSponge", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_ManaSponge = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_ManaSponge = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_TranquilBoots;
void InitEntityClass_CDAC_Item_TranquilBoots() { // src: server.dll:0x020950 (587 B) "CDAC_Item_TranquilBoots"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_TranquilBoots;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "tranquil_boots", "CDAC_Item_TranquilBoots", "CDAC_Item_TranquilBoots", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_TranquilBoots = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_TranquilBoots = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_OctarineFragment;
void InitEntityClass_CDAC_Item_OctarineFragment() { // src: server.dll:0x020bd0 (587 B) "CDAC_Item_OctarineFragment"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_OctarineFragment;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "octarine_fragment", "CDAC_Item_OctarineFragment", "CDAC_Item_OctarineFragment", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_OctarineFragment = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_OctarineFragment = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_VitalityBoosterOld;
void InitEntityClass_CDAC_Item_VitalityBoosterOld() { // src: server.dll:0x020e50 (587 B) "CDAC_Item_VitalityBoosterOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_VitalityBoosterOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "vitality_booster", "CDAC_Item_VitalityBoosterOld", "CDAC_Item_VitalityBoosterOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_VitalityBoosterOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_VitalityBoosterOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Cloak;
void InitEntityClass_CDAC_Item_Cloak() { // src: server.dll:0x0210d0 (587 B) "CDAC_Item_Cloak"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Cloak;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "cloak", "CDAC_Item_Cloak", "CDAC_Item_Cloak", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Cloak = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Cloak = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_BlinkDaggerOld;
void InitEntityClass_CDAC_Item_BlinkDaggerOld() { // src: server.dll:0x021350 (587 B) "CDAC_Item_BlinkDaggerOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_BlinkDaggerOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "blink_dagger", "CDAC_Item_BlinkDaggerOld", "CDAC_Item_BlinkDaggerOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_BlinkDaggerOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_BlinkDaggerOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_MaskOfMadnessOld;
void InitEntityClass_CDAC_Item_MaskOfMadnessOld() { // src: server.dll:0x0215d0 (587 B) "CDAC_Item_MaskOfMadnessOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_MaskOfMadnessOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "mask_of_madness", "CDAC_Item_MaskOfMadnessOld", "CDAC_Item_MaskOfMadnessOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_MaskOfMadnessOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_MaskOfMadnessOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_BladeMailOld;
void InitEntityClass_CDAC_Item_BladeMailOld() { // src: server.dll:0x021850 (587 B) "CDAC_Item_BladeMailOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_BladeMailOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "blade_mail", "CDAC_Item_BladeMailOld", "CDAC_Item_BladeMailOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_BladeMailOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_BladeMailOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_BattleFuryOLD;
void InitEntityClass_CDAC_Item_BattleFuryOLD() { // src: server.dll:0x021ad0 (587 B) "CDAC_Item_BattleFuryOLD"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_BattleFuryOLD;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "battle_fury", "CDAC_Item_BattleFuryOLD", "CDAC_Item_BattleFuryOLD", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_BattleFuryOLD = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_BattleFuryOLD = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_DagonOLD;
void InitEntityClass_CDAC_Item_DagonOLD() { // src: server.dll:0x021d50 (587 B) "CDAC_Item_DagonOLD"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_DagonOLD;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "dagon", "CDAC_Item_DagonOLD", "CDAC_Item_DagonOLD", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_DagonOLD = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_DagonOLD = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_SacredRelic;
void InitEntityClass_CDAC_Item_SacredRelic() { // src: server.dll:0x021fd0 (587 B) "CDAC_Item_SacredRelic"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_SacredRelic;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "sacred_relic", "CDAC_Item_SacredRelic", "CDAC_Item_SacredRelic", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_SacredRelic = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_SacredRelic = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_MaelstromOld;
void InitEntityClass_CDAC_Item_MaelstromOld() { // src: server.dll:0x022250 (587 B) "CDAC_Item_MaelstromOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_MaelstromOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "maelstrom", "CDAC_Item_MaelstromOld", "CDAC_Item_MaelstromOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_MaelstromOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_MaelstromOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_RefresherOrbOLD;
void InitEntityClass_CDAC_Item_RefresherOrbOLD() { // src: server.dll:0x0224d0 (587 B) "CDAC_Item_RefresherOrbOLD"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_RefresherOrbOLD;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "refresher_orb", "CDAC_Item_RefresherOrbOLD", "CDAC_Item_RefresherOrbOLD", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_RefresherOrbOLD = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_RefresherOrbOLD = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_HeartOfTarrasqueOld;
void InitEntityClass_CDAC_Item_HeartOfTarrasqueOld() { // src: server.dll:0x022750 (587 B) "CDAC_Item_HeartOfTarrasqueOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_HeartOfTarrasqueOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "heart_of_tarrasque", "CDAC_Item_HeartOfTarrasqueOld", "CDAC_Item_HeartOfTarrasqueOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_HeartOfTarrasqueOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_HeartOfTarrasqueOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_DivineRapierOld;
void InitEntityClass_CDAC_Item_DivineRapierOld() { // src: server.dll:0x0229d0 (587 B) "CDAC_Item_DivineRapierOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_DivineRapierOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "divine_rapier", "CDAC_Item_DivineRapierOld", "CDAC_Item_DivineRapierOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_DivineRapierOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_DivineRapierOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_AssaultCuirass;
void InitEntityClass_CDAC_Item_AssaultCuirass() { // src: server.dll:0x022c50 (587 B) "CDAC_Item_AssaultCuirass"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_AssaultCuirass;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "assault_cuirass", "CDAC_Item_AssaultCuirass", "CDAC_Item_AssaultCuirass", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_AssaultCuirass = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_AssaultCuirass = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Black_King_BarOLD;
void InitEntityClass_CDAC_Item_Black_King_BarOLD() { // src: server.dll:0x022ed0 (587 B) "CDAC_Item_Black_King_BarOLD"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Black_King_BarOLD;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "black_king_bar", "CDAC_Item_Black_King_BarOLD", "CDAC_Item_Black_King_BarOLD", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Black_King_BarOLD = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Black_King_BarOLD = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_MekansmOld;
void InitEntityClass_CDAC_Item_MekansmOld() { // src: server.dll:0x023150 (587 B) "CDAC_Item_MekansmOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_MekansmOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "mekansm", "CDAC_Item_MekansmOld", "CDAC_Item_MekansmOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_MekansmOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_MekansmOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_ArcaneBootsOld;
void InitEntityClass_CDAC_Item_ArcaneBootsOld() { // src: server.dll:0x0233d0 (587 B) "CDAC_Item_ArcaneBootsOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_ArcaneBootsOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "arcane_boots", "CDAC_Item_ArcaneBootsOld", "CDAC_Item_ArcaneBootsOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_ArcaneBootsOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_ArcaneBootsOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Daedalus;
void InitEntityClass_CDAC_Item_Daedalus() { // src: server.dll:0x023650 (587 B) "CDAC_Item_Daedalus"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Daedalus;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "daedalus", "CDAC_Item_Daedalus", "CDAC_Item_Daedalus", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Daedalus = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Daedalus = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_RadianceOld;
void InitEntityClass_CDAC_Item_RadianceOld() { // src: server.dll:0x0238d0 (587 B) "CDAC_Item_RadianceOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_RadianceOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "radiance", "CDAC_Item_RadianceOld", "CDAC_Item_RadianceOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_RadianceOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_RadianceOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_SkadiOLD;
void InitEntityClass_CDAC_Item_SkadiOLD() { // src: server.dll:0x023b50 (587 B) "CDAC_Item_SkadiOLD"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_SkadiOLD;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "skadi", "CDAC_Item_SkadiOLD", "CDAC_Item_SkadiOLD", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_SkadiOLD = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_SkadiOLD = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Never_Die_Hat;
void InitEntityClass_CDAC_Item_Never_Die_Hat() { // src: server.dll:0x023dd0 (587 B) "CDAC_Item_Never_Die_Hat"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Never_Die_Hat;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "never_die_hat", "CDAC_Item_Never_Die_Hat", "CDAC_Item_Never_Die_Hat", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Never_Die_Hat = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Never_Die_Hat = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_GoldOnLastHitHat;
void InitEntityClass_CDAC_Item_GoldOnLastHitHat() { // src: server.dll:0x024050 (587 B) "CDAC_Item_GoldOnLastHitHat"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_GoldOnLastHitHat;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "gold_on_last_hit_hat", "CDAC_Item_GoldOnLastHitHat", "CDAC_Item_GoldOnLastHitHat", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_GoldOnLastHitHat = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_GoldOnLastHitHat = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Final_Flash_Hat;
void InitEntityClass_CDAC_Item_Final_Flash_Hat() { // src: server.dll:0x0242d0 (587 B) "CDAC_Item_Final_Flash_Hat"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Final_Flash_Hat;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "final_flash_hat", "CDAC_Item_Final_Flash_Hat", "CDAC_Item_Final_Flash_Hat", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Final_Flash_Hat = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Final_Flash_Hat = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_ChainMail_Old;
void InitEntityClass_CDAC_Item_ChainMail_Old() { // src: server.dll:0x024550 (587 B) "CDAC_Item_ChainMail_Old"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_ChainMail_Old;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "chainmail", "CDAC_Item_ChainMail_Old", "CDAC_Item_ChainMail_Old", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_ChainMail_Old = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_ChainMail_Old = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_GlovesOfHasteOld;
void InitEntityClass_CDAC_Item_GlovesOfHasteOld() { // src: server.dll:0x0247d0 (587 B) "CDAC_Item_GlovesOfHasteOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_GlovesOfHasteOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "gloves_of_haste", "CDAC_Item_GlovesOfHasteOld", "CDAC_Item_GlovesOfHasteOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_GlovesOfHasteOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_GlovesOfHasteOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_MoonShardOLD;
void InitEntityClass_CDAC_Item_MoonShardOLD() { // src: server.dll:0x024a50 (587 B) "CDAC_Item_MoonShardOLD"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_MoonShardOLD;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "moon_shard", "CDAC_Item_MoonShardOLD", "CDAC_Item_MoonShardOLD", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_MoonShardOLD = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_MoonShardOLD = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_BlightStone;
void InitEntityClass_CDAC_Item_BlightStone() { // src: server.dll:0x024cd0 (587 B) "CDAC_Item_BlightStone"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_BlightStone;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "blight_stone", "CDAC_Item_BlightStone", "CDAC_Item_BlightStone", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_BlightStone = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_BlightStone = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Shivas_Guard_Old;
void InitEntityClass_CDAC_Item_Shivas_Guard_Old() { // src: server.dll:0x024f50 (587 B) "CDAC_Item_Shivas_Guard_Old"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Shivas_Guard_Old;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "shivas_guard", "CDAC_Item_Shivas_Guard_Old", "CDAC_Item_Shivas_Guard_Old", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Shivas_Guard_Old = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Shivas_Guard_Old = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Hood_Of_DefianceOld;
void InitEntityClass_CDAC_Item_Hood_Of_DefianceOld() { // src: server.dll:0x0251d0 (587 B) "CDAC_Item_Hood_Of_DefianceOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Hood_Of_DefianceOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "hood_of_defiance", "CDAC_Item_Hood_Of_DefianceOld", "CDAC_Item_Hood_Of_DefianceOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Hood_Of_DefianceOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Hood_Of_DefianceOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Vanguard_Old;
void InitEntityClass_CDAC_Item_Vanguard_Old() { // src: server.dll:0x025450 (587 B) "CDAC_Item_Vanguard_Old"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Vanguard_Old;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "vanguard", "CDAC_Item_Vanguard_Old", "CDAC_Item_Vanguard_Old", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Vanguard_Old = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Vanguard_Old = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_CraniumBasherOld;
void InitEntityClass_CDAC_Item_CraniumBasherOld() { // src: server.dll:0x0256d0 (587 B) "CDAC_Item_CraniumBasherOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_CraniumBasherOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "basher", "CDAC_Item_CraniumBasherOld", "CDAC_Item_CraniumBasherOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_CraniumBasherOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_CraniumBasherOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_BloodthornOld;
void InitEntityClass_CDAC_Item_BloodthornOld() { // src: server.dll:0x025950 (587 B) "CDAC_Item_BloodthornOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_BloodthornOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "bloodthorn", "CDAC_Item_BloodthornOld", "CDAC_Item_BloodthornOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_BloodthornOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_BloodthornOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_PipeOLD;
void InitEntityClass_CDAC_Item_PipeOLD() { // src: server.dll:0x025bd0 (587 B) "CDAC_Item_PipeOLD"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_PipeOLD;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "pipe", "CDAC_Item_PipeOLD", "CDAC_Item_PipeOLD", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_PipeOLD = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_PipeOLD = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_SheepStickOLD;
void InitEntityClass_CDAC_Item_SheepStickOLD() { // src: server.dll:0x025e50 (587 B) "CDAC_Item_SheepStickOLD"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_SheepStickOLD;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "sheepstick", "CDAC_Item_SheepStickOLD", "CDAC_Item_SheepStickOLD", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_SheepStickOLD = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_SheepStickOLD = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_ForceStaffOld;
void InitEntityClass_CDAC_Item_ForceStaffOld() { // src: server.dll:0x0260d0 (587 B) "CDAC_Item_ForceStaffOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_ForceStaffOld;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "force_staff", "CDAC_Item_ForceStaffOld", "CDAC_Item_ForceStaffOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_ForceStaffOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_ForceStaffOld = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_TestSwarm;
void InitEntityClass_CDAC_Item_TestSwarm() { // src: server.dll:0x026490 (587 B) "CDAC_Item_TestSwarm"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_TestSwarm;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "test_swarm", "CDAC_Item_TestSwarm", "CDAC_Item_TestSwarm", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_TestSwarm = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_TestSwarm = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_HypeBreaker;
void InitEntityClass_CDAC_Item_HypeBreaker() { // src: server.dll:0x026710 (587 B) "CDAC_Item_HypeBreaker"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_HypeBreaker;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "hype_breaker", "CDAC_Item_HypeBreaker", "CDAC_Item_HypeBreaker", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_HypeBreaker = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_HypeBreaker = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_HypeHarvester;
void InitEntityClass_CDAC_Item_HypeHarvester() { // src: server.dll:0x026990 (587 B) "CDAC_Item_HypeHarvester"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_HypeHarvester;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "hype_harvester", "CDAC_Item_HypeHarvester", "CDAC_Item_HypeHarvester", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_HypeHarvester = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_HypeHarvester = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Claymore;
void InitEntityClass_CDAC_Item_Claymore() { // src: server.dll:0x026d00 (587 B) "CDAC_Item_Claymore"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Claymore;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "claymore_new", "CDAC_Item_Claymore", "CDAC_Item_Claymore", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Claymore = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Claymore = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_CraggyCoat;
void InitEntityClass_CDAC_Item_CraggyCoat() { // src: server.dll:0x027070 (587 B) "CDAC_Item_CraggyCoat"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_CraggyCoat;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "craggy_coat", "CDAC_Item_CraggyCoat", "CDAC_Item_CraggyCoat", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_CraggyCoat = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_CraggyCoat = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Crystalis;
void InitEntityClass_CDAC_Item_Crystalis() { // src: server.dll:0x0273e0 (587 B) "CDAC_Item_Crystalis"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Crystalis;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "crystalis", "CDAC_Item_Crystalis", "CDAC_Item_Crystalis", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Crystalis = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Crystalis = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Dagon;
void InitEntityClass_CDAC_Item_Dagon() { // src: server.dll:0x027660 (587 B) "CDAC_Item_Dagon"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Dagon;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "dagon_new", "CDAC_Item_Dagon", "CDAC_Item_Dagon", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Dagon = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Dagon = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_DemonHat;
void InitEntityClass_CDAC_Item_DemonHat() { // src: server.dll:0x0279d0 (587 B) "CDAC_Item_DemonHat"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_DemonHat;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "demon_hat", "CDAC_Item_DemonHat", "CDAC_Item_DemonHat", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_DemonHat = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_DemonHat = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Desolator;
void InitEntityClass_CDAC_Item_Desolator() { // src: server.dll:0x027e30 (587 B) "CDAC_Item_Desolator"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Desolator;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "desolator", "CDAC_Item_Desolator", "CDAC_Item_Desolator", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Desolator = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Desolator = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_DiffusalBlade;
void InitEntityClass_CDAC_Item_DiffusalBlade() { // src: server.dll:0x028290 (587 B) "CDAC_Item_DiffusalBlade"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_DiffusalBlade;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "diffusal_blade", "CDAC_Item_DiffusalBlade", "CDAC_Item_DiffusalBlade", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_DiffusalBlade = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_DiffusalBlade = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_DivineRapier;
void InitEntityClass_CDAC_Item_DivineRapier() { // src: server.dll:0x028600 (587 B) "CDAC_Item_DivineRapier"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_DivineRapier;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "divine_rapier_new", "CDAC_Item_DivineRapier", "CDAC_Item_DivineRapier", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_DivineRapier = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_DivineRapier = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_DragonLance;
void InitEntityClass_CDAC_Item_DragonLance() { // src: server.dll:0x028970 (587 B) "CDAC_Item_DragonLance"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_DragonLance;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "dragon_lance", "CDAC_Item_DragonLance", "CDAC_Item_DragonLance", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_DragonLance = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_DragonLance = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_DwarfHat;
void InitEntityClass_CDAC_Item_DwarfHat() { // src: server.dll:0x028ce0 (587 B) "CDAC_Item_DwarfHat"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_DwarfHat;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "dwarf_hat", "CDAC_Item_DwarfHat", "CDAC_Item_DwarfHat", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_DwarfHat = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_DwarfHat = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Eul;
void InitEntityClass_CDAC_Item_Eul() { // src: server.dll:0x029230 (587 B) "CDAC_Item_Eul"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Eul;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "eul", "CDAC_Item_Eul", "CDAC_Item_Eul", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Eul = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Eul = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_ForceStaff;
void InitEntityClass_CDAC_Item_ForceStaff() { // src: server.dll:0x029780 (587 B) "CDAC_Item_ForceStaff"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_ForceStaff;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "force_staff_new", "CDAC_Item_ForceStaff", "CDAC_Item_ForceStaff", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_ForceStaff = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_ForceStaff = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_GlovesOfHaste;
void InitEntityClass_CDAC_Item_GlovesOfHaste() { // src: server.dll:0x029af0 (587 B) "CDAC_Item_GlovesOfHaste"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_GlovesOfHaste;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "gloves_of_haste_new", "CDAC_Item_GlovesOfHaste", "CDAC_Item_GlovesOfHaste", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_GlovesOfHaste = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_GlovesOfHaste = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Hand_Of_Midas;
void InitEntityClass_CDAC_Item_Hand_Of_Midas() { // src: server.dll:0x029e60 (587 B) "CDAC_Item_Hand_Of_Midas"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Hand_Of_Midas;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "hand_of_midas", "CDAC_Item_Hand_Of_Midas", "CDAC_Item_Hand_Of_Midas", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Hand_Of_Midas = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Hand_Of_Midas = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Headdress;
void InitEntityClass_CDAC_Item_Headdress() { // src: server.dll:0x02a4a0 (587 B) "CDAC_Item_Headdress"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Headdress;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "headdress", "CDAC_Item_Headdress", "CDAC_Item_Headdress", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Headdress = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Headdress = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Headdress_Rot1;
void InitEntityClass_CDAC_Item_Headdress_Rot1() { // src: server.dll:0x02a720 (587 B) "CDAC_Item_Headdress_Rot1"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Headdress_Rot1;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "headdress_rot1", "CDAC_Item_Headdress_Rot1", "CDAC_Item_Headdress_Rot1", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Headdress_Rot1 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Headdress_Rot1 = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_HeartOfTarrasque;
void InitEntityClass_CDAC_Item_HeartOfTarrasque() { // src: server.dll:0x02adb0 (587 B) "CDAC_Item_HeartOfTarrasque"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_HeartOfTarrasque;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "heart_of_tarrasque_new", "CDAC_Item_HeartOfTarrasque", "CDAC_Item_HeartOfTarrasque", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_HeartOfTarrasque = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_HeartOfTarrasque = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_HeavensHalberd;
void InitEntityClass_CDAC_Item_HeavensHalberd() { // src: server.dll:0x02b210 (587 B) "CDAC_Item_HeavensHalberd"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_HeavensHalberd;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "heavens_halberd", "CDAC_Item_HeavensHalberd", "CDAC_Item_HeavensHalberd", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_HeavensHalberd = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_HeavensHalberd = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Hood_Of_Defiance;
void InitEntityClass_CDAC_Item_Hood_Of_Defiance() { // src: server.dll:0x02b850 (587 B) "CDAC_Item_Hood_Of_Defiance"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Hood_Of_Defiance;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "hood_of_defiance_new", "CDAC_Item_Hood_Of_Defiance", "CDAC_Item_Hood_Of_Defiance", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Hood_Of_Defiance = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Hood_Of_Defiance = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Hood_Of_Defiance_Rot1;
void InitEntityClass_CDAC_Item_Hood_Of_Defiance_Rot1() { // src: server.dll:0x02bad0 (587 B) "CDAC_Item_Hood_Of_Defiance_Rot1"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Hood_Of_Defiance_Rot1;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "hood_of_defiance_rot1", "CDAC_Item_Hood_Of_Defiance_Rot1", "CDAC_Item_Hood_Of_Defiance_Rot1", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Hood_Of_Defiance_Rot1 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Hood_Of_Defiance_Rot1 = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_HornOfTheAlpha;
void InitEntityClass_CDAC_Item_HornOfTheAlpha() { // src: server.dll:0x02bf30 (587 B) "CDAC_Item_HornOfTheAlpha"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_HornOfTheAlpha;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "horn_of_the_alpha", "CDAC_Item_HornOfTheAlpha", "CDAC_Item_HornOfTheAlpha", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_HornOfTheAlpha = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_HornOfTheAlpha = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_HuntingHat;
void InitEntityClass_CDAC_Item_HuntingHat() { // src: server.dll:0x02c2a0 (587 B) "CDAC_Item_HuntingHat"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_HuntingHat;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "hunting_hat", "CDAC_Item_HuntingHat", "CDAC_Item_HuntingHat", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_HuntingHat = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_HuntingHat = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Kaya;
void InitEntityClass_CDAC_Item_Kaya() { // src: server.dll:0x02c660 (587 B) "CDAC_Item_Kaya"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Kaya;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "kaya", "CDAC_Item_Kaya", "CDAC_Item_Kaya", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Kaya = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Kaya = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Maelstrom;
void InitEntityClass_CDAC_Item_Maelstrom() { // src: server.dll:0x02cbb0 (587 B) "CDAC_Item_Maelstrom"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Maelstrom;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "maelstrom_new", "CDAC_Item_Maelstrom", "CDAC_Item_Maelstrom", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Maelstrom = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Maelstrom = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Maelstrom_Rot1;
void InitEntityClass_CDAC_Item_Maelstrom_Rot1() { // src: server.dll:0x02ce30 (587 B) "CDAC_Item_Maelstrom_Rot1"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Maelstrom_Rot1;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "maelstrom_rot1", "CDAC_Item_Maelstrom_Rot1", "CDAC_Item_Maelstrom_Rot1", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Maelstrom_Rot1 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Maelstrom_Rot1 = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_MaskOfDeath;
void InitEntityClass_CDAC_Item_MaskOfDeath() { // src: server.dll:0x02d4c0 (587 B) "CDAC_Item_MaskOfDeath"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_MaskOfDeath;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "mask_of_death", "CDAC_Item_MaskOfDeath", "CDAC_Item_MaskOfDeath", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_MaskOfDeath = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_MaskOfDeath = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_MaskOfMadness;
void InitEntityClass_CDAC_Item_MaskOfMadness() { // src: server.dll:0x02d830 (587 B) "CDAC_Item_MaskOfMadness"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_MaskOfMadness;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "mask_of_madness_new", "CDAC_Item_MaskOfMadness", "CDAC_Item_MaskOfMadness", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_MaskOfMadness = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_MaskOfMadness = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Mekansm;
void InitEntityClass_CDAC_Item_Mekansm() { // src: server.dll:0x02dc90 (587 B) "CDAC_Item_Mekansm"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Mekansm;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "mekansm_new", "CDAC_Item_Mekansm", "CDAC_Item_Mekansm", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Mekansm = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Mekansm = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_MonkeyKingBar;
void InitEntityClass_CDAC_Item_MonkeyKingBar() { // src: server.dll:0x02e000 (587 B) "CDAC_Item_MonkeyKingBar"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_MonkeyKingBar;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "monkey_king_bar", "CDAC_Item_MonkeyKingBar", "CDAC_Item_MonkeyKingBar", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_MonkeyKingBar = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_MonkeyKingBar = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_MoonShard;
void InitEntityClass_CDAC_Item_MoonShard() { // src: server.dll:0x02e370 (587 B) "CDAC_Item_MoonShard"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_MoonShard;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "moon_shard_new", "CDAC_Item_MoonShard", "CDAC_Item_MoonShard", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_MoonShard = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_MoonShard = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Necronomicon;
void InitEntityClass_CDAC_Item_Necronomicon() { // src: server.dll:0x02e7d0 (587 B) "CDAC_Item_Necronomicon"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Necronomicon;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "necronomicon", "CDAC_Item_Necronomicon", "CDAC_Item_Necronomicon", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Necronomicon = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Necronomicon = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_OctarineEssence;
void InitEntityClass_CDAC_Item_OctarineEssence() { // src: server.dll:0x02ec30 (587 B) "CDAC_Item_OctarineEssence"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_OctarineEssence;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "octarine_essence", "CDAC_Item_OctarineEssence", "CDAC_Item_OctarineEssence", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_OctarineEssence = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_OctarineEssence = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_OrbOfVenom;
void InitEntityClass_CDAC_Item_OrbOfVenom() { // src: server.dll:0x02f090 (587 B) "CDAC_Item_OrbOfVenom"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_OrbOfVenom;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "orb_of_venom", "CDAC_Item_OrbOfVenom", "CDAC_Item_OrbOfVenom", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_OrbOfVenom = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_OrbOfVenom = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_PaladinSword;
void InitEntityClass_CDAC_Item_PaladinSword() { // src: server.dll:0x02f4f0 (587 B) "CDAC_Item_PaladinSword"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_PaladinSword;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "paladin_sword", "CDAC_Item_PaladinSword", "CDAC_Item_PaladinSword", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_PaladinSword = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_PaladinSword = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Pipe;
void InitEntityClass_CDAC_Item_Pipe() { // src: server.dll:0x02f950 (587 B) "CDAC_Item_Pipe"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Pipe;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "pipe_new", "CDAC_Item_Pipe", "CDAC_Item_Pipe", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Pipe = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Pipe = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_PoisonerHat;
void InitEntityClass_CDAC_Item_PoisonerHat() { // src: server.dll:0x02fcc0 (587 B) "CDAC_Item_PoisonerHat"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_PoisonerHat;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "poisoner_hat", "CDAC_Item_PoisonerHat", "CDAC_Item_PoisonerHat", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_PoisonerHat = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_PoisonerHat = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_QuellingBlade;
void InitEntityClass_CDAC_Item_QuellingBlade() { // src: server.dll:0x030030 (587 B) "CDAC_Item_QuellingBlade"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_QuellingBlade;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "quelling_blade", "CDAC_Item_QuellingBlade", "CDAC_Item_QuellingBlade", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_QuellingBlade = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_QuellingBlade = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Radiance;
void InitEntityClass_CDAC_Item_Radiance() { // src: server.dll:0x030490 (587 B) "CDAC_Item_Radiance"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Radiance;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "radiance_new", "CDAC_Item_Radiance", "CDAC_Item_Radiance", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Radiance = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Radiance = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_RefresherOrb;
void InitEntityClass_CDAC_Item_RefresherOrb() { // src: server.dll:0x030800 (587 B) "CDAC_Item_RefresherOrb"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_RefresherOrb;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "refresher_orb_new", "CDAC_Item_RefresherOrb", "CDAC_Item_RefresherOrb", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_RefresherOrb = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_RefresherOrb = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Satanic;
void InitEntityClass_CDAC_Item_Satanic() { // src: server.dll:0x030c60 (587 B) "CDAC_Item_Satanic"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Satanic;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "satanic", "CDAC_Item_Satanic", "CDAC_Item_Satanic", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Satanic = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Satanic = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_SheepStick;
void InitEntityClass_CDAC_Item_SheepStick() { // src: server.dll:0x0311b0 (587 B) "CDAC_Item_SheepStick"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_SheepStick;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "sheepstick_new", "CDAC_Item_SheepStick", "CDAC_Item_SheepStick", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_SheepStick = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_SheepStick = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_ShivasGuard;
void InitEntityClass_CDAC_Item_ShivasGuard() { // src: server.dll:0x0317f0 (587 B) "CDAC_Item_ShivasGuard"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_ShivasGuard;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "shivas_guard_new", "CDAC_Item_ShivasGuard", "CDAC_Item_ShivasGuard", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_ShivasGuard = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_ShivasGuard = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_SilverEdge;
void InitEntityClass_CDAC_Item_SilverEdge() { // src: server.dll:0x031c50 (587 B) "CDAC_Item_SilverEdge"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_SilverEdge;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "silver_edge", "CDAC_Item_SilverEdge", "CDAC_Item_SilverEdge", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_SilverEdge = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_SilverEdge = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Skadi;
void InitEntityClass_CDAC_Item_Skadi() { // src: server.dll:0x0321a0 (587 B) "CDAC_Item_Skadi"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Skadi;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "skadi_new", "CDAC_Item_Skadi", "CDAC_Item_Skadi", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Skadi = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Skadi = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_StonehallCloak;
void InitEntityClass_CDAC_Item_StonehallCloak() { // src: server.dll:0x032510 (587 B) "CDAC_Item_StonehallCloak"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_StonehallCloak;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "stonehall_cloak", "CDAC_Item_StonehallCloak", "CDAC_Item_StonehallCloak", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_StonehallCloak = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_StonehallCloak = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_StonehallPike;
void InitEntityClass_CDAC_Item_StonehallPike() { // src: server.dll:0x032880 (587 B) "CDAC_Item_StonehallPike"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_StonehallPike;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "stonehall_pike", "CDAC_Item_StonehallPike", "CDAC_Item_StonehallPike", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_StonehallPike = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_StonehallPike = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_SwordsmanHat;
void InitEntityClass_CDAC_Item_SwordsmanHat() { // src: server.dll:0x032bf0 (587 B) "CDAC_Item_SwordsmanHat"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_SwordsmanHat;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "swordsman_hat", "CDAC_Item_SwordsmanHat", "CDAC_Item_SwordsmanHat", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_SwordsmanHat = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_SwordsmanHat = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Talisman_of_Evasion;
void InitEntityClass_CDAC_Item_Talisman_of_Evasion() { // src: server.dll:0x033050 (587 B) "CDAC_Item_Talisman_of_Evasion"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Talisman_of_Evasion;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "talisman_of_evasion", "CDAC_Item_Talisman_of_Evasion", "CDAC_Item_Talisman_of_Evasion", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Talisman_of_Evasion = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Talisman_of_Evasion = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_TankBuster;
void InitEntityClass_CDAC_Item_TankBuster() { // src: server.dll:0x0333c0 (587 B) "CDAC_Item_TankBuster"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_TankBuster;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "tank_buster", "CDAC_Item_TankBuster", "CDAC_Item_TankBuster", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_TankBuster = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_TankBuster = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_Vanguard;
void InitEntityClass_CDAC_Item_Vanguard() { // src: server.dll:0x033d70 (587 B) "CDAC_Item_Vanguard"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_Vanguard;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "vanguard_new", "CDAC_Item_Vanguard", "CDAC_Item_Vanguard", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_Vanguard = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_Vanguard = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_VestureOfTheTyrant;
void InitEntityClass_CDAC_Item_VestureOfTheTyrant() { // src: server.dll:0x0342c0 (587 B) "CDAC_Item_VestureOfTheTyrant"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_VestureOfTheTyrant;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "vesture_of_the_tyrant", "CDAC_Item_VestureOfTheTyrant", "CDAC_Item_VestureOfTheTyrant", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_VestureOfTheTyrant = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_VestureOfTheTyrant = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_VitalityBooster;
void InitEntityClass_CDAC_Item_VitalityBooster() { // src: server.dll:0x034720 (587 B) "CDAC_Item_VitalityBooster"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_VitalityBooster;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "vitality_booster_new", "CDAC_Item_VitalityBooster", "CDAC_Item_VitalityBooster", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_VitalityBooster = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_VitalityBooster = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_VitalityBooster_Rot1;
void InitEntityClass_CDAC_Item_VitalityBooster_Rot1() { // src: server.dll:0x0349a0 (587 B) "CDAC_Item_VitalityBooster_Rot1"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_VitalityBooster_Rot1;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "vitality_booster_rot1", "CDAC_Item_VitalityBooster_Rot1", "CDAC_Item_VitalityBooster_Rot1", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_VitalityBooster_Rot1 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_VitalityBooster_Rot1 = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_VladmirsOffering;
void InitEntityClass_CDAC_Item_VladmirsOffering() { // src: server.dll:0x034e00 (587 B) "CDAC_Item_VladmirsOffering"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_VladmirsOffering;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "vladmirs_offering", "CDAC_Item_VladmirsOffering", "CDAC_Item_VladmirsOffering", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_VladmirsOffering = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_VladmirsOffering = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_VoidStone;
void InitEntityClass_CDAC_Item_VoidStone() { // src: server.dll:0x035170 (587 B) "CDAC_Item_VoidStone"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_VoidStone;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "void_stone_new", "CDAC_Item_VoidStone", "CDAC_Item_VoidStone", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_VoidStone = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_VoidStone = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_WitlessShako;
void InitEntityClass_CDAC_Item_WitlessShako() { // src: server.dll:0x0354e0 (587 B) "CDAC_Item_WitlessShako"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_WitlessShako;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "witless_shako", "CDAC_Item_WitlessShako", "CDAC_Item_WitlessShako", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_WitlessShako = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_WitlessShako = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Item_AnessixsGift;
void InitEntityClass_CDAC_Item_AnessixsGift() { // src: server.dll:0x045a00 (587 B) "CDAC_Item_AnessixsGift"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Item_AnessixsGift;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "anessixs_gift", "CDAC_Item_AnessixsGift", "CDAC_Item_AnessixsGift", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Item_AnessixsGift = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Item_AnessixsGift = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Anessix_PurePain;
void InitEntityClass_CDAC_Ability_Anessix_PurePain() { // src: server.dll:0x048570 (587 B) "CDAC_Ability_Anessix_PurePain"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Anessix_PurePain;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "anessix_pure_pain", "CDAC_Ability_Anessix_PurePain", "CDAC_Ability_Anessix_PurePain", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Anessix_PurePain = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Anessix_PurePain = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Anessix_MartyrsBoon;
void InitEntityClass_CDAC_Ability_Anessix_MartyrsBoon() { // src: server.dll:0x0487f0 (587 B) "CDAC_Ability_Anessix_MartyrsBoon"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Anessix_MartyrsBoon;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "anessix_martyrs_boon", "CDAC_Ability_Anessix_MartyrsBoon", "CDAC_Ability_Anessix_MartyrsBoon", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Anessix_MartyrsBoon = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Anessix_MartyrsBoon = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Anessix_Enthrall;
void InitEntityClass_CDAC_Ability_Anessix_Enthrall() { // src: server.dll:0x048a70 (587 B) "CDAC_Ability_Anessix_Enthrall"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Anessix_Enthrall;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "anessix_enthrall", "CDAC_Ability_Anessix_Enthrall", "CDAC_Ability_Anessix_Enthrall", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Anessix_Enthrall = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Anessix_Enthrall = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Anessix_SummonGolem;
void InitEntityClass_CDAC_Ability_Anessix_SummonGolem() { // src: server.dll:0x048cf0 (587 B) "CDAC_Ability_Anessix_SummonGolem"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Anessix_SummonGolem;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "anessix_summon_golem", "CDAC_Ability_Anessix_SummonGolem", "CDAC_Ability_Anessix_SummonGolem", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Anessix_SummonGolem = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Anessix_SummonGolem = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Enno_PoisonSpin;
void InitEntityClass_CDAC_Ability_Enno_PoisonSpin() { // src: server.dll:0x04ac80 (587 B) "CDAC_Ability_Enno_PoisonSpin"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Enno_PoisonSpin;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "enno_poison_spin", "CDAC_Ability_Enno_PoisonSpin", "CDAC_Ability_Enno_PoisonSpin", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Enno_PoisonSpin = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Enno_PoisonSpin = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Enno_EscapeArtist;
void InitEntityClass_CDAC_Ability_Enno_EscapeArtist() { // src: server.dll:0x04af00 (587 B) "CDAC_Ability_Enno_EscapeArtist"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Enno_EscapeArtist;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "enno_escape_artist", "CDAC_Ability_Enno_EscapeArtist", "CDAC_Ability_Enno_EscapeArtist", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Enno_EscapeArtist = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Enno_EscapeArtist = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Enno_Steal;
void InitEntityClass_CDAC_Ability_Enno_Steal() { // src: server.dll:0x04b180 (587 B) "CDAC_Ability_Enno_Steal"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Enno_Steal;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "enno_steal", "CDAC_Ability_Enno_Steal", "CDAC_Ability_Enno_Steal", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Enno_Steal = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Enno_Steal = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Enno_AirBrawl;
void InitEntityClass_CDAC_Ability_Enno_AirBrawl() { // src: server.dll:0x04b400 (587 B) "CDAC_Ability_Enno_AirBrawl"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Enno_AirBrawl;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "enno_airbrawl", "CDAC_Ability_Enno_AirBrawl", "CDAC_Ability_Enno_AirBrawl", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Enno_AirBrawl = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Enno_AirBrawl = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Hobgen_Explosivo;
void InitEntityClass_CDAC_Ability_Hobgen_Explosivo() { // src: server.dll:0x04e010 (587 B) "CDAC_Ability_Hobgen_Explosivo"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Hobgen_Explosivo;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "hobgen_explosivo", "CDAC_Ability_Hobgen_Explosivo", "CDAC_Ability_Hobgen_Explosivo", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Hobgen_Explosivo = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Hobgen_Explosivo = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Hobgen_Supercharged;
void InitEntityClass_CDAC_Ability_Hobgen_Supercharged() { // src: server.dll:0x04e290 (587 B) "CDAC_Ability_Hobgen_Supercharged"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Hobgen_Supercharged;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "hobgen_supercharged", "CDAC_Ability_Hobgen_Supercharged", "CDAC_Ability_Hobgen_Supercharged", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Hobgen_Supercharged = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Hobgen_Supercharged = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Hobgen_LetsGoCrazy;
void InitEntityClass_CDAC_Ability_Hobgen_LetsGoCrazy() { // src: server.dll:0x04e510 (587 B) "CDAC_Ability_Hobgen_LetsGoCrazy"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Hobgen_LetsGoCrazy;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "hobgen_letsgocrazy", "CDAC_Ability_Hobgen_LetsGoCrazy", "CDAC_Ability_Hobgen_LetsGoCrazy", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Hobgen_LetsGoCrazy = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Hobgen_LetsGoCrazy = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Hobgen_AirStrike;
void InitEntityClass_CDAC_Ability_Hobgen_AirStrike() { // src: server.dll:0x04e790 (587 B) "CDAC_Ability_Hobgen_AirStrike"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Hobgen_AirStrike;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "hobgen_airstrike", "CDAC_Ability_Hobgen_AirStrike", "CDAC_Ability_Hobgen_AirStrike", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Hobgen_AirStrike = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Hobgen_AirStrike = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Jull_Beeftron;
void InitEntityClass_CDAC_Ability_Jull_Beeftron() { // src: server.dll:0x0504a0 (587 B) "CDAC_Ability_Jull_Beeftron"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Jull_Beeftron;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "jull_beeftron", "CDAC_Ability_Jull_Beeftron", "CDAC_Ability_Jull_Beeftron", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Jull_Beeftron = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Jull_Beeftron = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Jull_Punchtron;
void InitEntityClass_CDAC_Ability_Jull_Punchtron() { // src: server.dll:0x050720 (587 B) "CDAC_Ability_Jull_Punchtron"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Jull_Punchtron;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "jull_punchtron", "CDAC_Ability_Jull_Punchtron", "CDAC_Ability_Jull_Punchtron", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Jull_Punchtron = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Jull_Punchtron = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Jull_BarrelsOfFun;
void InitEntityClass_CDAC_Ability_Jull_BarrelsOfFun() { // src: server.dll:0x0509a0 (587 B) "CDAC_Ability_Jull_BarrelsOfFun"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Jull_BarrelsOfFun;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "jull_barrelsoffun", "CDAC_Ability_Jull_BarrelsOfFun", "CDAC_Ability_Jull_BarrelsOfFun", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Jull_BarrelsOfFun = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Jull_BarrelsOfFun = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDAC_Ability_Jull_HappyHour;
void InitEntityClass_CDAC_Ability_Jull_HappyHour() { // src: server.dll:0x050c20 (587 B) "CDAC_Ability_Jull_HappyHour"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDAC_Ability_Jull_HappyHour;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "jull_happyhour", "CDAC_Ability_Jull_HappyHour", "CDAC_Ability_Jull_HappyHour", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDAC_Ability_Jull_HappyHour = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDAC_Ability_Jull_HappyHour = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CEnvClock;
void InitEntityClass_CEnvClock() { // src: server.dll:0x051bb0 (587 B) "CEnvClock"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CEnvClock;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_clock", "CEnvClock", "CEnvClock", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CEnvClock = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CEnvClock = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CEnvCubemapFog;
void InitEntityClass_CEnvCubemapFog() { // src: server.dll:0x0521b0 (587 B) "CEnvCubemapFog"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CEnvCubemapFog;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_cubemap_fog", "CEnvCubemapFog", "CEnvCubemapFog", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CEnvCubemapFog = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CEnvCubemapFog = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CTonemapController2;
void InitEntityClass_CTonemapController2() { // src: server.dll:0x052ec0 (594 B) "CTonemapController2"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CTonemapController2;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_tonemap_controller", "CTonemapController2", "Entity for controlling tonemap values from the map.", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CTonemapController2 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CTonemapController2 = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CEnvVolumetricFogController;
void InitEntityClass_CEnvVolumetricFogController() { // src: server.dll:0x0531e0 (587 B) "CEnvVolumetricFogController"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CEnvVolumetricFogController;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_volumetric_fog_controller", "CEnvVolumetricFogController", "CEnvVolumetricFogController", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CEnvVolumetricFogController = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CEnvVolumetricFogController = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CEnvVolumetricFogVolume;
void InitEntityClass_CEnvVolumetricFogVolume() { // src: server.dll:0x0534d0 (587 B) "CEnvVolumetricFogVolume"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CEnvVolumetricFogVolume;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_volumetric_fog_volume", "CEnvVolumetricFogVolume", "CEnvVolumetricFogVolume", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CEnvVolumetricFogVolume = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CEnvVolumetricFogVolume = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CInfoVisibilityBox;
void InitEntityClass_CInfoVisibilityBox() { // src: server.dll:0x053b90 (587 B) "CInfoVisibilityBox"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CInfoVisibilityBox;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "info_visibility_box", "CInfoVisibilityBox", "CInfoVisibilityBox", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CInfoVisibilityBox = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CInfoVisibilityBox = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLightSpotEntity;
void InitEntityClass_CLightSpotEntity() { // src: server.dll:0x054360 (594 B) "CLightSpotEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLightSpotEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "light_spot", "CLightSpotEntity", "A spot light entity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLightSpotEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLightSpotEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLightOrthoEntity;
void InitEntityClass_CLightOrthoEntity() { // src: server.dll:0x0545c0 (594 B) "CLightOrthoEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLightOrthoEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "light_ortho", "CLightOrthoEntity", "An orthographic spot light entity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLightOrthoEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLightOrthoEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLightDirectionalEntity;
void InitEntityClass_CLightDirectionalEntity() { // src: server.dll:0x054820 (594 B) "CLightDirectionalEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLightDirectionalEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "light_directional", "CLightDirectionalEntity", "A directional light entity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLightDirectionalEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLightDirectionalEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CMultiLightProxy;
void InitEntityClass_CMultiLightProxy() { // src: server.dll:0x054aa0 (587 B) "CMultiLightProxy"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CMultiLightProxy;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_multilight_proxy", "CMultiLightProxy", "CMultiLightProxy", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CMultiLightProxy = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CMultiLightProxy = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPointCamera;
void InitEntityClass_CPointCamera() { // src: server.dll:0x054dc0 (587 B) "CPointCamera"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPointCamera;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_camera", "CPointCamera", "CPointCamera", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPointCamera = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPointCamera = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CBaseCombatWeapon;
void InitEntityClass_CBaseCombatWeapon() { // src: server.dll:0x055520 (580 B) "CBaseCombatWeapon"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CBaseCombatWeapon;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "CBaseCombatWeapon", "CBaseCombatWeapon", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CBaseCombatWeapon = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CBaseCombatWeapon = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CEnvDetailController;
void InitEntityClass_CEnvDetailController() { // src: server.dll:0x055980 (587 B) "CEnvDetailController"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CEnvDetailController;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_detail_controller", "CEnvDetailController", "CEnvDetailController", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CEnvDetailController = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CEnvDetailController = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPoseController;
void InitEntityClass_CPoseController() { // src: server.dll:0x055c50 (587 B) "CPoseController"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPoseController;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_posecontroller", "CPoseController", "CPoseController", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPoseController = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPoseController = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CSpriteOriented;
void InitEntityClass_CSpriteOriented() { // src: server.dll:0x056060 (587 B) "CSpriteOriented"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CSpriteOriented;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_sprite_oriented", "CSpriteOriented", "CSpriteOriented", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CSpriteOriented = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CSpriteOriented = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CBaseCombatCharacter;
void InitEntityClass_CBaseCombatCharacter() { // src: server.dll:0x058a00 (580 B) "CBaseCombatCharacter"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CBaseCombatCharacter;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "CBaseCombatCharacter", "CBaseCombatCharacter", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CBaseCombatCharacter = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CBaseCombatCharacter = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CBaseMultiplayerPlayer;
void InitEntityClass_CBaseMultiplayerPlayer() { // src: server.dll:0x0595c0 (580 B) "CBaseMultiplayerPlayer"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CBaseMultiplayerPlayer;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "CBaseMultiplayerPlayer", "CBaseMultiplayerPlayer", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CBaseMultiplayerPlayer = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CBaseMultiplayerPlayer = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CBaseProp;
void InitEntityClass_CBaseProp() { // src: server.dll:0x059840 (580 B) "CBaseProp"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CBaseProp;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "CBaseProp", "CBaseProp", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CBaseProp = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CBaseProp = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CColorCorrection;
void InitEntityClass_CColorCorrection() { // src: server.dll:0x059e10 (587 B) "CColorCorrection"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CColorCorrection;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "color_correction", "CColorCorrection", "CColorCorrection", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CColorCorrection = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CColorCorrection = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDynamicProp;
void InitEntityClass_CDynamicProp() { // src: server.dll:0x05a080 (587 B) "CDynamicProp"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDynamicProp;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "prop_dynamic", "CDynamicProp", "CDynamicProp", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDynamicProp = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDynamicProp = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CEnvProjectedTexture;
void InitEntityClass_CEnvProjectedTexture() { // src: server.dll:0x05a460 (587 B) "CEnvProjectedTexture"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CEnvProjectedTexture;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_projectedtexture", "CEnvProjectedTexture", "CEnvProjectedTexture", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CEnvProjectedTexture = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CEnvProjectedTexture = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CBaseFilter;
void InitEntityClass_CBaseFilter() { // src: server.dll:0x05a6f0 (587 B) "CBaseFilter"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CBaseFilter;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "filter_base", "CBaseFilter", "CBaseFilter", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CBaseFilter = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CBaseFilter = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CFlexCycler;
void InitEntityClass_CFlexCycler() { // src: server.dll:0x05a9c0 (580 B) "CFlexCycler"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CFlexCycler;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "CFlexCycler", "CFlexCycler", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CFlexCycler = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CFlexCycler = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CFuncAreaPortalWindow;
void InitEntityClass_CFuncAreaPortalWindow() { // src: server.dll:0x05af90 (587 B) "CFuncAreaPortalWindow"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CFuncAreaPortalWindow;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "func_areaportalwindow", "CFuncAreaPortalWindow", "CFuncAreaPortalWindow", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CFuncAreaPortalWindow = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CFuncAreaPortalWindow = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CItem;
void InitEntityClass_CItem() { // src: server.dll:0x05b470 (580 B) "CItem"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CItem;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "CItem", "CItem", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CItem = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CItem = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicBranch;
void InitEntityClass_CLogicBranch() { // src: server.dll:0x05b880 (587 B) "CLogicBranch"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicBranch;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_branch", "CLogicBranch", "CLogicBranch", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicBranch = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicBranch = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicRelay;
void InitEntityClass_CLogicRelay() { // src: server.dll:0x05bad0 (587 B) "CLogicRelay"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicRelay;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_relay", "CLogicRelay", "CLogicRelay", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicRelay = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicRelay = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CMarkupVolumeTagged;
void InitEntityClass_CMarkupVolumeTagged() { // src: server.dll:0x05bee0 (587 B) "CMarkupVolumeTagged"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CMarkupVolumeTagged;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "markup_volume_tagged", "CMarkupVolumeTagged", "CMarkupVolumeTagged", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CMarkupVolumeTagged = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CMarkupVolumeTagged = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CParticleLight;
void InitEntityClass_CParticleLight() { // src: server.dll:0x05c4b0 (587 B) "CParticleLight"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CParticleLight;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_particlelight", "CParticleLight", "CParticleLight", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CParticleLight = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CParticleLight = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPathParticleRope;
void InitEntityClass_CPathParticleRope() { // src: server.dll:0x05c760 (587 B) "CPathParticleRope"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPathParticleRope;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "path_particle_rope", "CPathParticleRope", "CPathParticleRope", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPathParticleRope = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPathParticleRope = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CRagdollProp;
void InitEntityClass_CRagdollProp() { // src: server.dll:0x05c9b0 (587 B) "CRagdollProp"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CRagdollProp;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "prop_ragdoll", "CRagdollProp", "CRagdollProp", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CRagdollProp = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CRagdollProp = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPhysBox;
void InitEntityClass_CPhysBox() { // src: server.dll:0x05cc00 (587 B) "CPhysBox"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPhysBox;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "func_physbox", "CPhysBox", "CPhysBox", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPhysBox = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPhysBox = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPhysMagnet;
void InitEntityClass_CPhysMagnet() { // src: server.dll:0x05ce90 (587 B) "CPhysMagnet"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPhysMagnet;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "phys_magnet", "CPhysMagnet", "CPhysMagnet", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPhysMagnet = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPhysMagnet = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPointPrefab;
void InitEntityClass_CPointPrefab() { // src: server.dll:0x05d1c0 (587 B) "CPointPrefab"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPointPrefab;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_prefab", "CPointPrefab", "CPointPrefab", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPointPrefab = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPointPrefab = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPostProcessController;
void InitEntityClass_CPostProcessController() { // src: server.dll:0x05d430 (587 B) "CPostProcessController"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPostProcessController;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "postprocess_controller", "CPostProcessController", "CPostProcessController", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPostProcessController = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPostProcessController = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPhysicsProp;
void InitEntityClass_CPhysicsProp() { // src: server.dll:0x05d680 (594 B) "CPhysicsProp"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPhysicsProp;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "prop_physics", "CPhysicsProp", "Physics Prop", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPhysicsProp = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPhysicsProp = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CSkyboxReference;
void InitEntityClass_CSkyboxReference() { // src: server.dll:0x05daa0 (587 B) "CSkyboxReference"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CSkyboxReference;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "skybox_reference", "CSkyboxReference", "CSkyboxReference", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CSkyboxReference = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CSkyboxReference = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CSkyCamera;
void InitEntityClass_CSkyCamera() { // src: server.dll:0x05dcf0 (587 B) "CSkyCamera"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CSkyCamera;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "sky_camera", "CSkyCamera", "CSkyCamera", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CSkyCamera = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CSkyCamera = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CEnvSoundscapeProxy;
void InitEntityClass_CEnvSoundscapeProxy() { // src: server.dll:0x05e120 (587 B) "CEnvSoundscapeProxy"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CEnvSoundscapeProxy;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_soundscape_proxy", "CEnvSoundscapeProxy", "CEnvSoundscapeProxy", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CEnvSoundscapeProxy = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CEnvSoundscapeProxy = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CEnvSoundscapeTriggerable;
void InitEntityClass_CEnvSoundscapeTriggerable() { // src: server.dll:0x05e370 (587 B) "CEnvSoundscapeTriggerable"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CEnvSoundscapeTriggerable;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_soundscape_triggerable", "CEnvSoundscapeTriggerable", "CEnvSoundscapeTriggerable", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CEnvSoundscapeTriggerable = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CEnvSoundscapeTriggerable = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CBaseTrigger;
void InitEntityClass_CBaseTrigger() { // src: server.dll:0x05e630 (587 B) "CBaseTrigger"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CBaseTrigger;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CBaseTrigger = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CBaseTrigger = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CTriggerHurtGhost;
void InitEntityClass_CTriggerHurtGhost() { // src: server.dll:0x05ec20 (587 B) "CTriggerHurtGhost"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CTriggerHurtGhost;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "trigger_hurt_ghost", "CTriggerHurtGhost", "CTriggerHurtGhost", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CTriggerHurtGhost = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CTriggerHurtGhost = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CTriggerCamera;
void InitEntityClass_CTriggerCamera() { // src: server.dll:0x05eec0 (587 B) "CTriggerCamera"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CTriggerCamera;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_viewcontrol", "CTriggerCamera", "CTriggerCamera", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CTriggerCamera = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CTriggerCamera = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CInfoDynamicShadowHintBox;
void InitEntityClass_CInfoDynamicShadowHintBox() { // src: server.dll:0x05f330 (587 B) "CInfoDynamicShadowHintBox"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CInfoDynamicShadowHintBox;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "info_dynamic_shadow_hint_box", "CInfoDynamicShadowHintBox", "CInfoDynamicShadowHintBox", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CInfoDynamicShadowHintBox = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CInfoDynamicShadowHintBox = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CFlexExpresser;
void InitEntityClass_CFlexExpresser() { // src: server.dll:0x05fa80 (587 B) "CFlexExpresser"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CFlexExpresser;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "prop_talker", "CFlexExpresser", "CFlexExpresser", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CFlexExpresser = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CFlexExpresser = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CFogVolume;
void InitEntityClass_CFogVolume() { // src: server.dll:0x05fd30 (587 B) "CFogVolume"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CFogVolume;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "fog_volume", "CFogVolume", "CFogVolume", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CFogVolume = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CFogVolume = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CGameGibManager;
void InitEntityClass_CGameGibManager() { // src: server.dll:0x0608d0 (587 B) "CGameGibManager"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CGameGibManager;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "game_gib_manager", "CGameGibManager", "CGameGibManager", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CGameGibManager = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CGameGibManager = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CBaseVRHandAttachment;
void InitEntityClass_CBaseVRHandAttachment() { // src: server.dll:0x065d10 (587 B) "CBaseVRHandAttachment"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CBaseVRHandAttachment;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "base_vr_hand_attachment", "CBaseVRHandAttachment", "CBaseVRHandAttachment", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CBaseVRHandAttachment = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CBaseVRHandAttachment = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CFuncWallToggle;
void InitEntityClass_CFuncWallToggle() { // src: server.dll:0x067fd0 (587 B) "CFuncWallToggle"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CFuncWallToggle;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "func_wall_toggle", "CFuncWallToggle", "CFuncWallToggle", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CFuncWallToggle = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CFuncWallToggle = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CFuncConveyor;
void InitEntityClass_CFuncConveyor() { // src: server.dll:0x068240 (587 B) "CFuncConveyor"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CFuncConveyor;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "func_conveyor", "CFuncConveyor", "CFuncConveyor", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CFuncConveyor = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CFuncConveyor = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPointCommentaryNode;
void InitEntityClass_CPointCommentaryNode() { // src: server.dll:0x069870 (587 B) "CPointCommentaryNode"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPointCommentaryNode;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_commentary_node", "CPointCommentaryNode", "CPointCommentaryNode", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPointCommentaryNode = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPointCommentaryNode = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CCommentaryViewPosition;
void InitEntityClass_CCommentaryViewPosition() { // src: server.dll:0x069ac0 (587 B) "CCommentaryViewPosition"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CCommentaryViewPosition;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_commentary_viewpoint", "CCommentaryViewPosition", "CCommentaryViewPosition", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CCommentaryViewPosition = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CCommentaryViewPosition = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CCommentaryAuto;
void InitEntityClass_CCommentaryAuto() { // src: server.dll:0x069d40 (587 B) "CCommentaryAuto"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CCommentaryAuto;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "commentary_auto", "CCommentaryAuto", "CCommentaryAuto", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CCommentaryAuto = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CCommentaryAuto = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CHapticRelay;
void InitEntityClass_CHapticRelay() { // src: server.dll:0x06a570 (587 B) "CHapticRelay"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CHapticRelay;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "haptic_relay", "CHapticRelay", "CHapticRelay", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CHapticRelay = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CHapticRelay = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDebugHistory;
void InitEntityClass_CDebugHistory() { // src: server.dll:0x06aee0 (587 B) "CDebugHistory"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDebugHistory;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_debughistory", "CDebugHistory", "CDebugHistory", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDebugHistory = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDebugHistory = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CEnvBeam;
void InitEntityClass_CEnvBeam() { // src: server.dll:0x06bc40 (587 B) "CEnvBeam"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CEnvBeam;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_beam", "CEnvBeam", "CEnvBeam", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CEnvBeam = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CEnvBeam = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CEnvFade;
void InitEntityClass_CEnvFade() { // src: server.dll:0x06bf40 (587 B) "CEnvFade"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CEnvFade;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_fade", "CEnvFade", "CEnvFade", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CEnvFade = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CEnvFade = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CEnvExplosion;
void InitEntityClass_CEnvExplosion() { // src: server.dll:0x06c5c0 (587 B) "CEnvExplosion"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CEnvExplosion;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_explosion", "CEnvExplosion", "CEnvExplosion", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CEnvExplosion = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CEnvExplosion = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CAreaPortal;
void InitEntityClass_CAreaPortal() { // src: server.dll:0x06da90 (587 B) "CAreaPortal"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CAreaPortal;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "func_areaportal", "CAreaPortal", "CAreaPortal", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CAreaPortal = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CAreaPortal = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPushable;
void InitEntityClass_CPushable() { // src: server.dll:0x06e040 (587 B) "CPushable"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPushable;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "func_pushable", "CPushable", "CPushable", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPushable = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPushable = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CFuncTimescale;
void InitEntityClass_CFuncTimescale() { // src: server.dll:0x06e800 (587 B) "CFuncTimescale"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CFuncTimescale;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "func_timescale", "CFuncTimescale", "CFuncTimescale", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CFuncTimescale = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CFuncTimescale = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CGameUI;
void InitEntityClass_CGameUI() { // src: server.dll:0x06ef40 (587 B) "CGameUI"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CGameUI;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "game_ui", "CGameUI", "CGameUI", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CGameUI = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CGameUI = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CGameWeaponManager;
void InitEntityClass_CGameWeaponManager() { // src: server.dll:0x06fba0 (587 B) "CGameWeaponManager"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CGameWeaponManager;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "game_weapon_manager", "CGameWeaponManager", "CGameWeaponManager", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CGameWeaponManager = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CGameWeaponManager = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CGunTarget;
void InitEntityClass_CGunTarget() { // src: server.dll:0x06fef0 (587 B) "CGunTarget"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CGunTarget;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "func_guntarget", "CGunTarget", "CGunTarget", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CGunTarget = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CGunTarget = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CWorldItem;
void InitEntityClass_CWorldItem() { // src: server.dll:0x070950 (587 B) "CWorldItem"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CWorldItem;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "world_items", "CWorldItem", "CWorldItem", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CWorldItem = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CWorldItem = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLightSpot;
void InitEntityClass_CLightSpot() { // src: server.dll:0x070d00 (587 B) "CLightSpot"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLightSpot;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "light_spot_s1", "CLightSpot", "CLightSpot", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLightSpot = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLightSpot = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLightDirectional;
void InitEntityClass_CLightDirectional() { // src: server.dll:0x070ff0 (587 B) "CLightDirectional"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLightDirectional;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "light_directional_s1", "CLightDirectional", "CLightDirectional", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLightDirectional = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLightDirectional = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicAchievement;
void InitEntityClass_CLogicAchievement() { // src: server.dll:0x071280 (587 B) "CLogicAchievement"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicAchievement;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_achievement", "CLogicAchievement", "CLogicAchievement", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicAchievement = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicAchievement = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicGameEventListener;
void InitEntityClass_CLogicGameEventListener() { // src: server.dll:0x0714e0 (587 B) "CLogicGameEventListener"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicGameEventListener;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_gameevent_listener", "CLogicGameEventListener", "CLogicGameEventListener", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicGameEventListener = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicGameEventListener = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicMeasureMovement;
void InitEntityClass_CLogicMeasureMovement() { // src: server.dll:0x071740 (587 B) "CLogicMeasureMovement"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicMeasureMovement;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_measure_movement", "CLogicMeasureMovement", "CLogicMeasureMovement", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicMeasureMovement = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicMeasureMovement = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicNavigation;
void InitEntityClass_CLogicNavigation() { // src: server.dll:0x0719a0 (587 B) "CLogicNavigation"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicNavigation;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_navigation", "CLogicNavigation", "CLogicNavigation", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicNavigation = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicNavigation = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicNPCCounter;
void InitEntityClass_CLogicNPCCounter() { // src: server.dll:0x071eb0 (587 B) "CLogicNPCCounter"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicNPCCounter;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_npc_counter_radius", "CLogicNPCCounter", "CLogicNPCCounter", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicNPCCounter = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicNPCCounter = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicNPCCounterOBB;
void InitEntityClass_CLogicNPCCounterOBB() { // src: server.dll:0x0722c0 (587 B) "CLogicNPCCounterOBB"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicNPCCounterOBB;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_npc_counter_obb", "CLogicNPCCounterOBB", "CLogicNPCCounterOBB", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicNPCCounterOBB = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicNPCCounterOBB = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicPlayerProxy;
void InitEntityClass_CLogicPlayerProxy() { // src: server.dll:0x072520 (587 B) "CLogicPlayerProxy"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicPlayerProxy;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_playerproxy", "CLogicPlayerProxy", "CLogicPlayerProxy", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicPlayerProxy = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicPlayerProxy = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicAuto;
void InitEntityClass_CLogicAuto() { // src: server.dll:0x072780 (587 B) "CLogicAuto"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicAuto;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_auto", "CLogicAuto", "CLogicAuto", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicAuto = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicAuto = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CTimerEntity;
void InitEntityClass_CTimerEntity() { // src: server.dll:0x072ed0 (587 B) "CTimerEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CTimerEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_timer", "CTimerEntity", "CTimerEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CTimerEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CTimerEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicLineToEntity;
void InitEntityClass_CLogicLineToEntity() { // src: server.dll:0x073120 (587 B) "CLogicLineToEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicLineToEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_lineto", "CLogicLineToEntity", "CLogicLineToEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicLineToEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicLineToEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CMathRemap;
void InitEntityClass_CMathRemap() { // src: server.dll:0x073370 (587 B) "CMathRemap"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CMathRemap;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "math_remap", "CMathRemap", "CMathRemap", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CMathRemap = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CMathRemap = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CMathColorBlend;
void InitEntityClass_CMathColorBlend() { // src: server.dll:0x0735c0 (587 B) "CMathColorBlend"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CMathColorBlend;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "math_colorblend", "CMathColorBlend", "CMathColorBlend", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CMathColorBlend = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CMathColorBlend = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CEnvGlobal;
void InitEntityClass_CEnvGlobal() { // src: server.dll:0x073810 (587 B) "CEnvGlobal"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CEnvGlobal;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_global", "CEnvGlobal", "CEnvGlobal", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CEnvGlobal = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CEnvGlobal = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CMultiSource;
void InitEntityClass_CMultiSource() { // src: server.dll:0x073a60 (587 B) "CMultiSource"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CMultiSource;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "multisource", "CMultiSource", "CMultiSource", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CMultiSource = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CMultiSource = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CMathCounter;
void InitEntityClass_CMathCounter() { // src: server.dll:0x073cb0 (587 B) "CMathCounter"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CMathCounter;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "math_counter", "CMathCounter", "CMathCounter", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CMathCounter = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CMathCounter = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicCase;
void InitEntityClass_CLogicCase() { // src: server.dll:0x073f00 (587 B) "CLogicCase"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicCase;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_case", "CLogicCase", "CLogicCase", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicCase = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicCase = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicCompare;
void InitEntityClass_CLogicCompare() { // src: server.dll:0x074150 (587 B) "CLogicCompare"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicCompare;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_compare", "CLogicCompare", "CLogicCompare", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicCompare = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicCompare = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicAutosave;
void InitEntityClass_CLogicAutosave() { // src: server.dll:0x0743a0 (587 B) "CLogicAutosave"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicAutosave;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_autosave", "CLogicAutosave", "CLogicAutosave", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicAutosave = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicAutosave = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicDistanceAutosave;
void InitEntityClass_CLogicDistanceAutosave() { // src: server.dll:0x074610 (587 B) "CLogicDistanceAutosave"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicDistanceAutosave;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_distance_autosave", "CLogicDistanceAutosave", "CLogicDistanceAutosave", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicDistanceAutosave = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicDistanceAutosave = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicCollisionPair;
void InitEntityClass_CLogicCollisionPair() { // src: server.dll:0x074860 (587 B) "CLogicCollisionPair"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicCollisionPair;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_collision_pair", "CLogicCollisionPair", "CLogicCollisionPair", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicCollisionPair = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicCollisionPair = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicBranchList;
void InitEntityClass_CLogicBranchList() { // src: server.dll:0x074ab0 (587 B) "CLogicBranchList"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicBranchList;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_branch_listener", "CLogicBranchList", "CLogicBranchList", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicBranchList = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicBranchList = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicGameEvent;
void InitEntityClass_CLogicGameEvent() { // src: server.dll:0x074d00 (587 B) "CLogicGameEvent"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicGameEvent;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_game_event", "CLogicGameEvent", "CLogicGameEvent", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicGameEvent = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicGameEvent = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CMarkupVolumeTagged_AI_HLVR;
void InitEntityClass_CMarkupVolumeTagged_AI_HLVR() { // src: server.dll:0x075570 (587 B) "CMarkupVolumeTagged_AI_HLVR"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CMarkupVolumeTagged_AI_HLVR;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "ai_markup_hlvr", "CMarkupVolumeTagged_AI_HLVR", "CMarkupVolumeTagged_AI_HLVR", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CMarkupVolumeTagged_AI_HLVR = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CMarkupVolumeTagged_AI_HLVR = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CMarkupVolumeTagged_NavCitadel;
void InitEntityClass_CMarkupVolumeTagged_NavCitadel() { // src: server.dll:0x0757f0 (587 B) "CMarkupVolumeTagged_NavCitadel"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CMarkupVolumeTagged_NavCitadel;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "func_nav_markup_citadel", "CMarkupVolumeTagged_NavCitadel", "CMarkupVolumeTagged_NavCitadel", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CMarkupVolumeTagged_NavCitadel = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CMarkupVolumeTagged_NavCitadel = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CMaterialModifyControl;
void InitEntityClass_CMaterialModifyControl() { // src: server.dll:0x075b50 (587 B) "CMaterialModifyControl"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CMaterialModifyControl;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "material_modify_control", "CMaterialModifyControl", "CMaterialModifyControl", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CMaterialModifyControl = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CMaterialModifyControl = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CFuncCombineBarrier;
void InitEntityClass_CFuncCombineBarrier() { // src: server.dll:0x075fd0 (587 B) "CFuncCombineBarrier"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CFuncCombineBarrier;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "func_combine_barrier", "CFuncCombineBarrier", "CFuncCombineBarrier", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CFuncCombineBarrier = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CFuncCombineBarrier = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CFuncElectrifiedVolume;
void InitEntityClass_CFuncElectrifiedVolume() { // src: server.dll:0x076220 (587 B) "CFuncElectrifiedVolume"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CFuncElectrifiedVolume;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "func_electrified_volume", "CFuncElectrifiedVolume", "CFuncElectrifiedVolume", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CFuncElectrifiedVolume = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CFuncElectrifiedVolume = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPathKeyFrame;
void InitEntityClass_CPathKeyFrame() { // src: server.dll:0x076510 (587 B) "CPathKeyFrame"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPathKeyFrame;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "keyframe_track", "CPathKeyFrame", "CPathKeyFrame", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPathKeyFrame = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPathKeyFrame = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPhysThruster;
void InitEntityClass_CPhysThruster() { // src: server.dll:0x078060 (587 B) "CPhysThruster"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPhysThruster;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "phys_thruster", "CPhysThruster", "CPhysThruster", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPhysThruster = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPhysThruster = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPhysTorque;
void InitEntityClass_CPhysTorque() { // src: server.dll:0x0782b0 (587 B) "CPhysTorque"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPhysTorque;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "phys_torque", "CPhysTorque", "CPhysTorque", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPhysTorque = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPhysTorque = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPhysMotor;
void InitEntityClass_CPhysMotor() { // src: server.dll:0x078500 (587 B) "CPhysMotor"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPhysMotor;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "phys_motor", "CPhysMotor", "CPhysMotor", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPhysMotor = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPhysMotor = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CConstraintAnchor;
void InitEntityClass_CConstraintAnchor() { // src: server.dll:0x079010 (587 B) "CConstraintAnchor"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CConstraintAnchor;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "info_constraint_anchor", "CConstraintAnchor", "CConstraintAnchor", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CConstraintAnchor = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CConstraintAnchor = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPhysConstraint;
void InitEntityClass_CPhysConstraint() { // src: server.dll:0x079260 (580 B) "CPhysConstraint"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPhysConstraint;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "CPhysConstraint", "CPhysConstraint", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPhysConstraint = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPhysConstraint = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPhysicsEntitySolver;
void InitEntityClass_CPhysicsEntitySolver() { // src: server.dll:0x079d60 (587 B) "CPhysicsEntitySolver"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPhysicsEntitySolver;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "physics_entity_solver", "CPhysicsEntitySolver", "CPhysicsEntitySolver", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPhysicsEntitySolver = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPhysicsEntitySolver = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPhysicsSpring;
void InitEntityClass_CPhysicsSpring() { // src: server.dll:0x07aa90 (587 B) "CPhysicsSpring"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPhysicsSpring;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "phys_spring", "CPhysicsSpring", "CPhysicsSpring", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPhysicsSpring = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPhysicsSpring = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPhysConvert;
void InitEntityClass_CPhysConvert() { // src: server.dll:0x07ad80 (587 B) "CPhysConvert"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPhysConvert;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "phys_convert", "CPhysConvert", "CPhysConvert", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPhysConvert = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPhysConvert = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CRevertSaved;
void InitEntityClass_CRevertSaved() { // src: server.dll:0x07bcc0 (587 B) "CRevertSaved"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CRevertSaved;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "player_loadsaved", "CRevertSaved", "CRevertSaved", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CRevertSaved = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CRevertSaved = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPointEntityFinder;
void InitEntityClass_CPointEntityFinder() { // src: server.dll:0x07c410 (587 B) "CPointEntityFinder"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPointEntityFinder;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_entity_finder", "CPointEntityFinder", "CPointEntityFinder", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPointEntityFinder = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPointEntityFinder = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPointHMDAnchor;
void InitEntityClass_CPointHMDAnchor() { // src: server.dll:0x07c8c0 (587 B) "CPointHMDAnchor"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPointHMDAnchor;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_hmd_anchor", "CPointHMDAnchor", "CPointHMDAnchor", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPointHMDAnchor = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPointHMDAnchor = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPointPlayerMoveConstraint;
void InitEntityClass_CPointPlayerMoveConstraint() { // src: server.dll:0x07cc00 (587 B) "CPointPlayerMoveConstraint"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPointPlayerMoveConstraint;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_playermoveconstraint", "CPointPlayerMoveConstraint", "CPointPlayerMoveConstraint", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPointPlayerMoveConstraint = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPointPlayerMoveConstraint = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPointSpotlight;
void InitEntityClass_CPointSpotlight() { // src: server.dll:0x07d0d0 (587 B) "CPointSpotlight"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPointSpotlight;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_spotlight", "CPointSpotlight", "CPointSpotlight", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPointSpotlight = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPointSpotlight = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPointWorldText;
void InitEntityClass_CPointWorldText() { // src: server.dll:0x07d5d0 (587 B) "CPointWorldText"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPointWorldText;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_worldtext", "CPointWorldText", "CPointWorldText", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPointWorldText = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPointWorldText = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CPropVRTrackedObject;
void InitEntityClass_CPropVRTrackedObject() { // src: server.dll:0x07e9d0 (587 B) "CPropVRTrackedObject"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CPropVRTrackedObject;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "prop_vr_tracked_object", "CPropVRTrackedObject", "CPropVRTrackedObject", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CPropVRTrackedObject = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CPropVRTrackedObject = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CEnableMotionFixup;
void InitEntityClass_CEnableMotionFixup() { // src: server.dll:0x07f100 (587 B) "CEnableMotionFixup"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CEnableMotionFixup;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_enable_motion_fixup", "CEnableMotionFixup", "CEnableMotionFixup", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CEnableMotionFixup = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CEnableMotionFixup = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CFuncPropRespawnZone;
void InitEntityClass_CFuncPropRespawnZone() { // src: server.dll:0x07f480 (587 B) "CFuncPropRespawnZone"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CFuncPropRespawnZone;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "func_proprrespawnzone", "CFuncPropRespawnZone", "CFuncPropRespawnZone", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CFuncPropRespawnZone = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CFuncPropRespawnZone = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CRagdollManager;
void InitEntityClass_CRagdollManager() { // src: server.dll:0x07fc10 (587 B) "CRagdollManager"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CRagdollManager;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "game_ragdoll_manager", "CRagdollManager", "CRagdollManager", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CRagdollManager = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CRagdollManager = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CInstancedSceneEntity;
void InitEntityClass_CInstancedSceneEntity() { // src: server.dll:0x0807c0 (587 B) "CInstancedSceneEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CInstancedSceneEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "instanced_scripted_scene", "CInstancedSceneEntity", "CInstancedSceneEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CInstancedSceneEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CInstancedSceneEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CSceneListManager;
void InitEntityClass_CSceneListManager() { // src: server.dll:0x080a10 (587 B) "CSceneListManager"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CSceneListManager;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_scene_list_manager", "CSceneListManager", "CSceneListManager", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CSceneListManager = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CSceneListManager = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CShadowControl;
void InitEntityClass_CShadowControl() { // src: server.dll:0x0811d0 (587 B) "CShadowControl"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CShadowControl;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "shadow_control", "CShadowControl", "CShadowControl", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CShadowControl = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CShadowControl = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CSoundOpvarSetEntity;
void InitEntityClass_CSoundOpvarSetEntity() { // src: server.dll:0x081b70 (587 B) "CSoundOpvarSetEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CSoundOpvarSetEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "snd_opvar_set", "CSoundOpvarSetEntity", "CSoundOpvarSetEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CSoundOpvarSetEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CSoundOpvarSetEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CSoundOpvarSetPointEntity;
void InitEntityClass_CSoundOpvarSetPointEntity() { // src: server.dll:0x0821a0 (587 B) "CSoundOpvarSetPointEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CSoundOpvarSetPointEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "snd_opvar_set_point", "CSoundOpvarSetPointEntity", "CSoundOpvarSetPointEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CSoundOpvarSetPointEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CSoundOpvarSetPointEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CSoundOpvarSetOBBEntity;
void InitEntityClass_CSoundOpvarSetOBBEntity() { // src: server.dll:0x0825b0 (587 B) "CSoundOpvarSetOBBEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CSoundOpvarSetOBBEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "snd_opvar_set_obb", "CSoundOpvarSetOBBEntity", "CSoundOpvarSetOBBEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CSoundOpvarSetOBBEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CSoundOpvarSetOBBEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CSoundStackSave;
void InitEntityClass_CSoundStackSave() { // src: server.dll:0x083770 (587 B) "CSoundStackSave"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CSoundStackSave;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "snd_stack_save", "CSoundStackSave", "CSoundStackSave", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CSoundStackSave = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CSoundStackSave = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CSoundEventEntity;
void InitEntityClass_CSoundEventEntity() { // src: server.dll:0x0839c0 (587 B) "CSoundEventEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CSoundEventEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_soundevent", "CSoundEventEntity", "CSoundEventEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CSoundEventEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CSoundEventEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CSoundEventParameter;
void InitEntityClass_CSoundEventParameter() { // src: server.dll:0x083ca0 (587 B) "CSoundEventParameter"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CSoundEventParameter;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "snd_event_param", "CSoundEventParameter", "CSoundEventParameter", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CSoundEventParameter = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CSoundEventParameter = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CNullEntity;
void InitEntityClass_CNullEntity() { // src: server.dll:0x084820 (587 B) "CNullEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CNullEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "info_null", "CNullEntity", "CNullEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CNullEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CNullEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CScriptTriggerHurt;
void InitEntityClass_CScriptTriggerHurt() { // src: server.dll:0x0866d0 (587 B) "CScriptTriggerHurt"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CScriptTriggerHurt;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "script_trigger_hurt", "CScriptTriggerHurt", "CScriptTriggerHurt", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CScriptTriggerHurt = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CScriptTriggerHurt = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CScriptTriggerMultiple;
void InitEntityClass_CScriptTriggerMultiple() { // src: server.dll:0x086920 (587 B) "CScriptTriggerMultiple"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CScriptTriggerMultiple;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "script_trigger_multiple", "CScriptTriggerMultiple", "CScriptTriggerMultiple", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CScriptTriggerMultiple = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CScriptTriggerMultiple = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CTriggerOnce;
void InitEntityClass_CTriggerOnce() { // src: server.dll:0x086b70 (587 B) "CTriggerOnce"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CTriggerOnce;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "trigger_once", "CTriggerOnce", "CTriggerOnce", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CTriggerOnce = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CTriggerOnce = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CScriptTriggerPush;
void InitEntityClass_CScriptTriggerPush() { // src: server.dll:0x086fe0 (587 B) "CScriptTriggerPush"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CScriptTriggerPush;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "script_trigger_push", "CScriptTriggerPush", "CScriptTriggerPush", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CScriptTriggerPush = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CScriptTriggerPush = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CAI_ChangeTarget;
void InitEntityClass_CAI_ChangeTarget() { // src: server.dll:0x0872e0 (587 B) "CAI_ChangeTarget"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CAI_ChangeTarget;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "ai_changetarget", "CAI_ChangeTarget", "CAI_ChangeTarget", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CAI_ChangeTarget = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CAI_ChangeTarget = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CAI_ChangeHintGroup;
void InitEntityClass_CAI_ChangeHintGroup() { // src: server.dll:0x087530 (587 B) "CAI_ChangeHintGroup"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CAI_ChangeHintGroup;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "ai_changehintgroup", "CAI_ChangeHintGroup", "CAI_ChangeHintGroup", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CAI_ChangeHintGroup = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CAI_ChangeHintGroup = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CTriggerImpact;
void InitEntityClass_CTriggerImpact() { // src: server.dll:0x0877f0 (587 B) "CTriggerImpact"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CTriggerImpact;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "trigger_impact", "CTriggerImpact", "CTriggerImpact", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CTriggerImpact = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CTriggerImpact = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CEconEntity;
void InitEntityClass_CEconEntity() { // src: server.dll:0x088020 (580 B) "CEconEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CEconEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "CEconEntity", "CEconEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CEconEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CEconEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CTFWearableItem;
void InitEntityClass_CTFWearableItem() { // src: server.dll:0x08a500 (580 B) "CTFWearableItem"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CTFWearableItem;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "CTFWearableItem", "CTFWearableItem", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CTFWearableItem = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CTFWearableItem = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CScriptNavBlocker;
void InitEntityClass_CScriptNavBlocker() { // src: server.dll:0x08dbf0 (587 B) "CScriptNavBlocker"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CScriptNavBlocker;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "script_nav_blocker", "CScriptNavBlocker", "CScriptNavBlocker", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CScriptNavBlocker = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CScriptNavBlocker = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CInfoSpawnGroupLoadUnload;
void InitEntityClass_CInfoSpawnGroupLoadUnload() { // src: server.dll:0x091bb0 (587 B) "CInfoSpawnGroupLoadUnload"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CInfoSpawnGroupLoadUnload;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "info_spawngroup_load_unload", "CInfoSpawnGroupLoadUnload", "CInfoSpawnGroupLoadUnload", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CInfoSpawnGroupLoadUnload = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CInfoSpawnGroupLoadUnload = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CDevtestHierarchy2;
void InitEntityClass_CDevtestHierarchy2() { // src: server.dll:0x091f10 (587 B) "CDevtestHierarchy2"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CDevtestHierarchy2;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "devtest_hierarchy2", "CDevtestHierarchy2", "CDevtestHierarchy2", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CDevtestHierarchy2 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CDevtestHierarchy2 = pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPointHintUi;
struct CBase_GetEntityClass_CPointHintUi { // src: server.dll:0x09fe60 base "CPointClientUIWorldPanel"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "point_clientui_world_panel", "CPointClientUIWorldPanel", "CPointClientUIWorldPanel", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPointHintUi() { // src: server.dll:0x09fe60 (695 B) "CPointHintUi"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPointHintUi;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPointHintUi> s_info(
            "point_hint_ui", "CPointHintUi", "CPointHintUi", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPointHintUi = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Slark_Pounce;
struct CBase_GetEntityClass_CDAC_Ability_Slark_Pounce { // src: server.dll:0x0d16d0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Slark_Pounce() { // src: server.dll:0x0d16d0 (695 B) "CDAC_Ability_Slark_Pounce"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Slark_Pounce;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Slark_Pounce> s_info(
            "slark_pounce", "CDAC_Ability_Slark_Pounce", "CDAC_Ability_Slark_Pounce", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Slark_Pounce = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Slark_Essence_Shift;
struct CBase_GetEntityClass_CDAC_Ability_Slark_Essence_Shift { // src: server.dll:0x0d1a50 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Slark_Essence_Shift() { // src: server.dll:0x0d1a50 (695 B) "CDAC_Ability_Slark_Essence_Shift"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Slark_Essence_Shift;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Slark_Essence_Shift> s_info(
            "slark_essence_shift", "CDAC_Ability_Slark_Essence_Shift", "CDAC_Ability_Slark_Essence_Shift", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Slark_Essence_Shift = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_TemplarAssassin_Refraction;
struct CBase_GetEntityClass_CDAC_TemplarAssassin_Refraction { // src: server.dll:0x0d23a0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_TemplarAssassin_Refraction() { // src: server.dll:0x0d23a0 (695 B) "CDAC_TemplarAssassin_Refraction"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_TemplarAssassin_Refraction;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_TemplarAssassin_Refraction> s_info(
            "templar_assassin_refraction", "CDAC_TemplarAssassin_Refraction", "CDAC_TemplarAssassin_Refraction", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_TemplarAssassin_Refraction = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_TemplarAssassin_Meld;
struct CBase_GetEntityClass_CDAC_Ability_TemplarAssassin_Meld { // src: server.dll:0x0d3d60 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_TemplarAssassin_Meld() { // src: server.dll:0x0d3d60 (695 B) "CDAC_Ability_TemplarAssassin_Meld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_TemplarAssassin_Meld;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_TemplarAssassin_Meld> s_info(
            "templar_assassin_meld", "CDAC_Ability_TemplarAssassin_Meld", "CDAC_Ability_TemplarAssassin_Meld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_TemplarAssassin_Meld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Enchantress_NaturesAttendants;
struct CBase_GetEntityClass_CDAC_Ability_Enchantress_NaturesAttendants { // src: server.dll:0x0d4be0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Enchantress_NaturesAttendants() { // src: server.dll:0x0d4be0 (695 B) "CDAC_Ability_Enchantress_NaturesAttendants"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Enchantress_NaturesAttendants;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Enchantress_NaturesAttendants> s_info(
            "enchantress_natures_attendants", "CDAC_Ability_Enchantress_NaturesAttendants", "CDAC_Ability_Enchantress_NaturesAttendants", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Enchantress_NaturesAttendants = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Gyrocopter_Call_Down;
struct CBase_GetEntityClass_CDAC_Ability_Gyrocopter_Call_Down { // src: server.dll:0x0d6230 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Gyrocopter_Call_Down() { // src: server.dll:0x0d6230 (695 B) "CDAC_Ability_Gyrocopter_Call_Down"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Gyrocopter_Call_Down;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Gyrocopter_Call_Down> s_info(
            "gyrocopter_call_down", "CDAC_Ability_Gyrocopter_Call_Down", "CDAC_Ability_Gyrocopter_Call_Down", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Gyrocopter_Call_Down = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Batrider_StickyNapalm;
struct CBase_GetEntityClass_CDAC_Ability_Batrider_StickyNapalm { // src: server.dll:0x0d84f0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Batrider_StickyNapalm() { // src: server.dll:0x0d84f0 (695 B) "CDAC_Ability_Batrider_StickyNapalm"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Batrider_StickyNapalm;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Batrider_StickyNapalm> s_info(
            "batrider_sticky_napalm", "CDAC_Ability_Batrider_StickyNapalm", "CDAC_Ability_Batrider_StickyNapalm", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Batrider_StickyNapalm = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Viper_NetherToxin;
struct CBase_GetEntityClass_CDAC_Viper_NetherToxin { // src: server.dll:0x0da430 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Viper_NetherToxin() { // src: server.dll:0x0da430 (695 B) "CDAC_Viper_NetherToxin"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Viper_NetherToxin;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Viper_NetherToxin> s_info(
            "viper_nethertoxin", "CDAC_Viper_NetherToxin", "CDAC_Viper_NetherToxin", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Viper_NetherToxin = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Viper_ViperStrike;
struct CBase_GetEntityClass_CDAC_Ability_Viper_ViperStrike { // src: server.dll:0x0db560 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Viper_ViperStrike() { // src: server.dll:0x0db560 (695 B) "CDAC_Ability_Viper_ViperStrike"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Viper_ViperStrike;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Viper_ViperStrike> s_info(
            "viper_viper_strike", "CDAC_Ability_Viper_ViperStrike", "CDAC_Ability_Viper_ViperStrike", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Viper_ViperStrike = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_PhantomAssassin_CoupdeGrace;
struct CBase_GetEntityClass_CDAC_Ability_PhantomAssassin_CoupdeGrace { // src: server.dll:0x0dd190 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_PhantomAssassin_CoupdeGrace() { // src: server.dll:0x0dd190 (695 B) "CDAC_Ability_PhantomAssassin_CoupdeGrace"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_PhantomAssassin_CoupdeGrace;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_PhantomAssassin_CoupdeGrace> s_info(
            "phantom_assassin_coup_de_grace", "CDAC_Ability_PhantomAssassin_CoupdeGrace", "CDAC_Ability_PhantomAssassin_CoupdeGrace", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_PhantomAssassin_CoupdeGrace = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_DragonKnight_BreatheFire;
struct CBase_GetEntityClass_CDAC_Ability_DragonKnight_BreatheFire { // src: server.dll:0x0ddf00 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_DragonKnight_BreatheFire() { // src: server.dll:0x0ddf00 (695 B) "CDAC_Ability_DragonKnight_BreatheFire"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_DragonKnight_BreatheFire;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_DragonKnight_BreatheFire> s_info(
            "dragon_knight_breathe_fire", "CDAC_Ability_DragonKnight_BreatheFire", "CDAC_Ability_DragonKnight_BreatheFire", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_DragonKnight_BreatheFire = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_DragonKnight_ElderDragonForm;
struct CBase_GetEntityClass_CDAC_Ability_DragonKnight_ElderDragonForm { // src: server.dll:0x0df500 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_DragonKnight_ElderDragonForm() { // src: server.dll:0x0df500 (695 B) "CDAC_Ability_DragonKnight_ElderDragonForm"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_DragonKnight_ElderDragonForm;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_DragonKnight_ElderDragonForm> s_info(
            "dragon_knight_elder_dragon_form", "CDAC_Ability_DragonKnight_ElderDragonForm", "CDAC_Ability_DragonKnight_ElderDragonForm", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_DragonKnight_ElderDragonForm = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Morphling_Waveform;
struct CBase_GetEntityClass_CDAC_Ability_Morphling_Waveform { // src: server.dll:0x0e1f60 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Morphling_Waveform() { // src: server.dll:0x0e1f60 (695 B) "CDAC_Ability_Morphling_Waveform"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Morphling_Waveform;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Morphling_Waveform> s_info(
            "morphling_waveform", "CDAC_Ability_Morphling_Waveform", "CDAC_Ability_Morphling_Waveform", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Morphling_Waveform = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Tiny_Toss;
struct CBase_GetEntityClass_CDAC_Ability_Tiny_Toss { // src: server.dll:0x0e36e0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Tiny_Toss() { // src: server.dll:0x0e36e0 (695 B) "CDAC_Ability_Tiny_Toss"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Tiny_Toss;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Tiny_Toss> s_info(
            "tiny_toss", "CDAC_Ability_Tiny_Toss", "CDAC_Ability_Tiny_Toss", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Tiny_Toss = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_TrollWarlord_Fervor;
struct CBase_GetEntityClass_CDAC_Ability_TrollWarlord_Fervor { // src: server.dll:0x0e51a0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_TrollWarlord_Fervor() { // src: server.dll:0x0e51a0 (695 B) "CDAC_Ability_TrollWarlord_Fervor"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_TrollWarlord_Fervor;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_TrollWarlord_Fervor> s_info(
            "troll_warlord_fervor", "CDAC_Ability_TrollWarlord_Fervor", "CDAC_Ability_TrollWarlord_Fervor", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_TrollWarlord_Fervor = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Terrorblade_Metamorph;
struct CBase_GetEntityClass_CDAC_Ability_Terrorblade_Metamorph { // src: server.dll:0x0e5920 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Terrorblade_Metamorph() { // src: server.dll:0x0e5920 (695 B) "CDAC_Ability_Terrorblade_Metamorph"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Terrorblade_Metamorph;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Terrorblade_Metamorph> s_info(
            "terrorblade_metamorph", "CDAC_Ability_Terrorblade_Metamorph", "CDAC_Ability_Terrorblade_Metamorph", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Terrorblade_Metamorph = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Slark_DarkPact;
struct CBase_GetEntityClass_CDAC_Ability_Slark_DarkPact { // src: server.dll:0x0e6ff0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Slark_DarkPact() { // src: server.dll:0x0e6ff0 (695 B) "CDAC_Ability_Slark_DarkPact"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Slark_DarkPact;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Slark_DarkPact> s_info(
            "slark_3star", "CDAC_Ability_Slark_DarkPact", "CDAC_Ability_Slark_DarkPact", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Slark_DarkPact = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Tinker_HeatSeekingMissile;
struct CBase_GetEntityClass_CDAC_Ability_Tinker_HeatSeekingMissile { // src: server.dll:0x0e9040 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Tinker_HeatSeekingMissile() { // src: server.dll:0x0e9040 (695 B) "CDAC_Ability_Tinker_HeatSeekingMissile"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Tinker_HeatSeekingMissile;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Tinker_HeatSeekingMissile> s_info(
            "tinker_heat_seeking_missile", "CDAC_Ability_Tinker_HeatSeekingMissile", "CDAC_Ability_Tinker_HeatSeekingMissile", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Tinker_HeatSeekingMissile = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Sniper_Assassinate;
struct CBase_GetEntityClass_CDAC_Ability_Sniper_Assassinate { // src: server.dll:0x0e9db0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Sniper_Assassinate() { // src: server.dll:0x0e9db0 (695 B) "CDAC_Ability_Sniper_Assassinate"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Sniper_Assassinate;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Sniper_Assassinate> s_info(
            "sniper_assassinate", "CDAC_Ability_Sniper_Assassinate", "CDAC_Ability_Sniper_Assassinate", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Sniper_Assassinate = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Slardar_Amplify_Damage;
struct CBase_GetEntityClass_CDAC_Ability_Slardar_Amplify_Damage { // src: server.dll:0x0eb870 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Slardar_Amplify_Damage() { // src: server.dll:0x0eb870 (695 B) "CDAC_Ability_Slardar_Amplify_Damage"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Slardar_Amplify_Damage;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Slardar_Amplify_Damage> s_info(
            "slardar_amplify_damage", "CDAC_Ability_Slardar_Amplify_Damage", "CDAC_Ability_Slardar_Amplify_Damage", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Slardar_Amplify_Damage = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_ChaosKnight_Chaos_Bolt;
struct CBase_GetEntityClass_CDAC_Ability_ChaosKnight_Chaos_Bolt { // src: server.dll:0x0ecb20 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_ChaosKnight_Chaos_Bolt() { // src: server.dll:0x0ecb20 (695 B) "CDAC_Ability_ChaosKnight_Chaos_Bolt"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_ChaosKnight_Chaos_Bolt;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_ChaosKnight_Chaos_Bolt> s_info(
            "chaos_knight_chaos_bolt", "CDAC_Ability_ChaosKnight_Chaos_Bolt", "CDAC_Ability_ChaosKnight_Chaos_Bolt", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_ChaosKnight_Chaos_Bolt = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Puck_IllusoryOrb;
struct CBase_GetEntityClass_CDAC_Ability_Puck_IllusoryOrb { // src: server.dll:0x0eda80 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Puck_IllusoryOrb() { // src: server.dll:0x0eda80 (695 B) "CDAC_Ability_Puck_IllusoryOrb"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Puck_IllusoryOrb;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Puck_IllusoryOrb> s_info(
            "puck_illusory_orb", "CDAC_Ability_Puck_IllusoryOrb", "CDAC_Ability_Puck_IllusoryOrb", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Puck_IllusoryOrb = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Alchemist_AcidSpray;
struct CBase_GetEntityClass_CDAC_Ability_Alchemist_AcidSpray { // src: server.dll:0x0eec70 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Alchemist_AcidSpray() { // src: server.dll:0x0eec70 (695 B) "CDAC_Ability_Alchemist_AcidSpray"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Alchemist_AcidSpray;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Alchemist_AcidSpray> s_info(
            "alchemist_acid_spray", "CDAC_Ability_Alchemist_AcidSpray", "CDAC_Ability_Alchemist_AcidSpray", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Alchemist_AcidSpray = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_KeeperOfTheLight_Illuminate;
struct CBase_GetEntityClass_CDAC_Ability_KeeperOfTheLight_Illuminate { // src: server.dll:0x0f00c0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_KeeperOfTheLight_Illuminate() { // src: server.dll:0x0f00c0 (695 B) "CDAC_Ability_KeeperOfTheLight_Illuminate"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_KeeperOfTheLight_Illuminate;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_KeeperOfTheLight_Illuminate> s_info(
            "keeper_of_the_light_illuminate", "CDAC_Ability_KeeperOfTheLight_Illuminate", "CDAC_Ability_KeeperOfTheLight_Illuminate", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_KeeperOfTheLight_Illuminate = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Axe_BerserkersCall;
struct CBase_GetEntityClass_CDAC_Axe_BerserkersCall { // src: server.dll:0x0f1910 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Axe_BerserkersCall() { // src: server.dll:0x0f1910 (695 B) "CDAC_Axe_BerserkersCall"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Axe_BerserkersCall;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Axe_BerserkersCall> s_info(
            "axe_berserkers_call", "CDAC_Axe_BerserkersCall", "CDAC_Axe_BerserkersCall", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Axe_BerserkersCall = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Mirana_Arrow;
struct CBase_GetEntityClass_CDAC_Mirana_Arrow { // src: server.dll:0x0f29a0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Mirana_Arrow() { // src: server.dll:0x0f29a0 (695 B) "CDAC_Mirana_Arrow"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Mirana_Arrow;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Mirana_Arrow> s_info(
            "mirana_arrow", "CDAC_Mirana_Arrow", "CDAC_Mirana_Arrow", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Mirana_Arrow = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Tidehunter_Ravage;
struct CBase_GetEntityClass_CDAC_Ability_Tidehunter_Ravage { // src: server.dll:0x0f4300 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Tidehunter_Ravage() { // src: server.dll:0x0f4300 (695 B) "CDAC_Ability_Tidehunter_Ravage"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Tidehunter_Ravage;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Tidehunter_Ravage> s_info(
            "tidehunter_ravage", "CDAC_Ability_Tidehunter_Ravage", "CDAC_Ability_Tidehunter_Ravage", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Tidehunter_Ravage = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Razor_PlasmaField;
struct CBase_GetEntityClass_CDAC_Ability_Razor_PlasmaField { // src: server.dll:0x0f5f20 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Razor_PlasmaField() { // src: server.dll:0x0f5f20 (695 B) "CDAC_Ability_Razor_PlasmaField"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Razor_PlasmaField;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Razor_PlasmaField> s_info(
            "razor_plasma_field", "CDAC_Ability_Razor_PlasmaField", "CDAC_Ability_Razor_PlasmaField", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Razor_PlasmaField = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_ShadowFiend_Requiem;
struct CBase_GetEntityClass_CDAC_Ability_ShadowFiend_Requiem { // src: server.dll:0x0f7430 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_ShadowFiend_Requiem() { // src: server.dll:0x0f7430 (695 B) "CDAC_Ability_ShadowFiend_Requiem"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_ShadowFiend_Requiem;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_ShadowFiend_Requiem> s_info(
            "shadow_fiend_requiem", "CDAC_Ability_ShadowFiend_Requiem", "CDAC_Ability_ShadowFiend_Requiem", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_ShadowFiend_Requiem = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Drow_Trueshot_Aura;
struct CBase_GetEntityClass_CDAC_Ability_Drow_Trueshot_Aura { // src: server.dll:0x0f8b40 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Drow_Trueshot_Aura() { // src: server.dll:0x0f8b40 (695 B) "CDAC_Ability_Drow_Trueshot_Aura"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Drow_Trueshot_Aura;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Drow_Trueshot_Aura> s_info(
            "drow_ranger_trueshot_aura", "CDAC_Ability_Drow_Trueshot_Aura", "CDAC_Ability_Drow_Trueshot_Aura", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Drow_Trueshot_Aura = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Puck_PhaseShift;
struct CBase_GetEntityClass_CDAC_Ability_Puck_PhaseShift { // src: server.dll:0x0f9320 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Puck_PhaseShift() { // src: server.dll:0x0f9320 (695 B) "CDAC_Ability_Puck_PhaseShift"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Puck_PhaseShift;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Puck_PhaseShift> s_info(
            "puck_phase_shift", "CDAC_Ability_Puck_PhaseShift", "CDAC_Ability_Puck_PhaseShift", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Puck_PhaseShift = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Viper_Corrosive_Skin;
struct CBase_GetEntityClass_CDAC_Ability_Viper_Corrosive_Skin { // src: server.dll:0x0f9d80 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Viper_Corrosive_Skin() { // src: server.dll:0x0f9d80 (695 B) "CDAC_Ability_Viper_Corrosive_Skin"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Viper_Corrosive_Skin;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Viper_Corrosive_Skin> s_info(
            "viper_corrosive_skin", "CDAC_Ability_Viper_Corrosive_Skin", "CDAC_Ability_Viper_Corrosive_Skin", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Viper_Corrosive_Skin = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_AntiMage_ManaBreak;
struct CBase_GetEntityClass_CDAC_Ability_AntiMage_ManaBreak { // src: server.dll:0x0fa730 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_AntiMage_ManaBreak() { // src: server.dll:0x0fa730 (695 B) "CDAC_Ability_AntiMage_ManaBreak"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_AntiMage_ManaBreak;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_AntiMage_ManaBreak> s_info(
            "antimage_mana_break", "CDAC_Ability_AntiMage_ManaBreak", "CDAC_Ability_AntiMage_ManaBreak", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_AntiMage_ManaBreak = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Luna_MoonGlaive;
struct CBase_GetEntityClass_CDAC_Ability_Luna_MoonGlaive { // src: server.dll:0x0fb460 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Luna_MoonGlaive() { // src: server.dll:0x0fb460 (695 B) "CDAC_Ability_Luna_MoonGlaive"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Luna_MoonGlaive;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Luna_MoonGlaive> s_info(
            "luna_moon_glaive", "CDAC_Ability_Luna_MoonGlaive", "CDAC_Ability_Luna_MoonGlaive", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Luna_MoonGlaive = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_WitchDoctor_ParalyzingCask;
struct CBase_GetEntityClass_CDAC_Ability_WitchDoctor_ParalyzingCask { // src: server.dll:0x0ffe90 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_WitchDoctor_ParalyzingCask() { // src: server.dll:0x0ffe90 (695 B) "CDAC_Ability_WitchDoctor_ParalyzingCask"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_WitchDoctor_ParalyzingCask;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_WitchDoctor_ParalyzingCask> s_info(
            "witch_doctor_paralyzing_cask", "CDAC_Ability_WitchDoctor_ParalyzingCask", "CDAC_Ability_WitchDoctor_ParalyzingCask", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_WitchDoctor_ParalyzingCask = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_BountyHunter_ShurikenToss;
struct CBase_GetEntityClass_CDAC_Ability_BountyHunter_ShurikenToss { // src: server.dll:0x1023a0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_BountyHunter_ShurikenToss() { // src: server.dll:0x1023a0 (695 B) "CDAC_Ability_BountyHunter_ShurikenToss"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_BountyHunter_ShurikenToss;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_BountyHunter_ShurikenToss> s_info(
            "bounty_hunter_shuriken_toss", "CDAC_Ability_BountyHunter_ShurikenToss", "CDAC_Ability_BountyHunter_ShurikenToss", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_BountyHunter_ShurikenToss = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_SandKing_BurrowStrike;
struct CBase_GetEntityClass_CDAC_Ability_SandKing_BurrowStrike { // src: server.dll:0x102e40 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_SandKing_BurrowStrike() { // src: server.dll:0x102e40 (695 B) "CDAC_Ability_SandKing_BurrowStrike"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_SandKing_BurrowStrike;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_SandKing_BurrowStrike> s_info(
            "sandking_burrowstrike", "CDAC_Ability_SandKing_BurrowStrike", "CDAC_Ability_SandKing_BurrowStrike", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_SandKing_BurrowStrike = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Juggernaut_BladeFury;
struct CBase_GetEntityClass_CDAC_Juggernaut_BladeFury { // src: server.dll:0x105b70 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Juggernaut_BladeFury() { // src: server.dll:0x105b70 (695 B) "CDAC_Juggernaut_BladeFury"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Juggernaut_BladeFury;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Juggernaut_BladeFury> s_info(
            "juggernaut_blade_fury", "CDAC_Juggernaut_BladeFury", "CDAC_Juggernaut_BladeFury", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Juggernaut_BladeFury = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_QueenOfPain_ScreamOfPain;
struct CBase_GetEntityClass_CDAC_QueenOfPain_ScreamOfPain { // src: server.dll:0x1070b0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_QueenOfPain_ScreamOfPain() { // src: server.dll:0x1070b0 (695 B) "CDAC_QueenOfPain_ScreamOfPain"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_QueenOfPain_ScreamOfPain;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_QueenOfPain_ScreamOfPain> s_info(
            "queenofpain_scream_of_pain", "CDAC_QueenOfPain_ScreamOfPain", "CDAC_QueenOfPain_ScreamOfPain", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_QueenOfPain_ScreamOfPain = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ogre_Magi_Bloodlust;
struct CBase_GetEntityClass_CDAC_Ogre_Magi_Bloodlust { // src: server.dll:0x107bc0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ogre_Magi_Bloodlust() { // src: server.dll:0x107bc0 (695 B) "CDAC_Ogre_Magi_Bloodlust"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ogre_Magi_Bloodlust;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ogre_Magi_Bloodlust> s_info(
            "ogre_magi_bloodlust", "CDAC_Ogre_Magi_Bloodlust", "CDAC_Ogre_Magi_Bloodlust", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ogre_Magi_Bloodlust = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Pudge_Pound;
struct CBase_GetEntityClass_CDAC_Ability_Pudge_Pound { // src: server.dll:0x1090c0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Pudge_Pound() { // src: server.dll:0x1090c0 (695 B) "CDAC_Ability_Pudge_Pound"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Pudge_Pound;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Pudge_Pound> s_info(
            "pudge_pound", "CDAC_Ability_Pudge_Pound", "CDAC_Ability_Pudge_Pound", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Pudge_Pound = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Pudge_MeatHook;
struct CBase_GetEntityClass_CDAC_Pudge_MeatHook { // src: server.dll:0x1093a0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Pudge_MeatHook() { // src: server.dll:0x1093a0 (695 B) "CDAC_Pudge_MeatHook"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Pudge_MeatHook;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Pudge_MeatHook> s_info(
            "pudge_meathook", "CDAC_Pudge_MeatHook", "CDAC_Pudge_MeatHook", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Pudge_MeatHook = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Timbersaw_WhirlingDeath;
struct CBase_GetEntityClass_CDAC_Timbersaw_WhirlingDeath { // src: server.dll:0x10c080 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Timbersaw_WhirlingDeath() { // src: server.dll:0x10c080 (695 B) "CDAC_Timbersaw_WhirlingDeath"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Timbersaw_WhirlingDeath;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Timbersaw_WhirlingDeath> s_info(
            "timbersaw_whirling_death", "CDAC_Timbersaw_WhirlingDeath", "CDAC_Timbersaw_WhirlingDeath", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Timbersaw_WhirlingDeath = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Necrophos_DeathPulse;
struct CBase_GetEntityClass_CDAC_Necrophos_DeathPulse { // src: server.dll:0x10cac0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Necrophos_DeathPulse() { // src: server.dll:0x10cac0 (695 B) "CDAC_Necrophos_DeathPulse"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Necrophos_DeathPulse;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Necrophos_DeathPulse> s_info(
            "necrophos_death_pulse", "CDAC_Necrophos_DeathPulse", "CDAC_Necrophos_DeathPulse", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Necrophos_DeathPulse = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Clockwerk_BatteryAssault;
struct CBase_GetEntityClass_CDAC_Clockwerk_BatteryAssault { // src: server.dll:0x10d8d0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Clockwerk_BatteryAssault() { // src: server.dll:0x10d8d0 (695 B) "CDAC_Clockwerk_BatteryAssault"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Clockwerk_BatteryAssault;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Clockwerk_BatteryAssault> s_info(
            "clockwerk_battery_assault", "CDAC_Clockwerk_BatteryAssault", "CDAC_Clockwerk_BatteryAssault", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Clockwerk_BatteryAssault = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Enigma_MidnightPulse;
struct CBase_GetEntityClass_CDAC_Enigma_MidnightPulse { // src: server.dll:0x10eca0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Enigma_MidnightPulse() { // src: server.dll:0x10eca0 (695 B) "CDAC_Enigma_MidnightPulse"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Enigma_MidnightPulse;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Enigma_MidnightPulse> s_info(
            "enigma_midnight_pulse", "CDAC_Enigma_MidnightPulse", "CDAC_Enigma_MidnightPulse", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Enigma_MidnightPulse = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Medusa_StoneGaze;
struct CBase_GetEntityClass_CDAC_Ability_Medusa_StoneGaze { // src: server.dll:0x110260 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Medusa_StoneGaze() { // src: server.dll:0x110260 (695 B) "CDAC_Ability_Medusa_StoneGaze"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Medusa_StoneGaze;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Medusa_StoneGaze> s_info(
            "medusa_stone_gaze", "CDAC_Ability_Medusa_StoneGaze", "CDAC_Ability_Medusa_StoneGaze", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Medusa_StoneGaze = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Treant_LeechSeed;
struct CBase_GetEntityClass_CDAC_Ability_Treant_LeechSeed { // src: server.dll:0x113480 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Treant_LeechSeed() { // src: server.dll:0x113480 (695 B) "CDAC_Ability_Treant_LeechSeed"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Treant_LeechSeed;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Treant_LeechSeed> s_info(
            "treant_leech_seed", "CDAC_Ability_Treant_LeechSeed", "CDAC_Ability_Treant_LeechSeed", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Treant_LeechSeed = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Tusk_WalrusPunch;
struct CBase_GetEntityClass_CDAC_Ability_Tusk_WalrusPunch { // src: server.dll:0x115c30 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Tusk_WalrusPunch() { // src: server.dll:0x115c30 (695 B) "CDAC_Ability_Tusk_WalrusPunch"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Tusk_WalrusPunch;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Tusk_WalrusPunch> s_info(
            "tusk_walrus_punch", "CDAC_Ability_Tusk_WalrusPunch", "CDAC_Ability_Tusk_WalrusPunch", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Tusk_WalrusPunch = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Omniknight_Purification;
struct CBase_GetEntityClass_CDAC_Ability_Omniknight_Purification { // src: server.dll:0x1185d0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Omniknight_Purification() { // src: server.dll:0x1185d0 (695 B) "CDAC_Ability_Omniknight_Purification"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Omniknight_Purification;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Omniknight_Purification> s_info(
            "omniknight_purification", "CDAC_Ability_Omniknight_Purification", "CDAC_Ability_Omniknight_Purification", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Omniknight_Purification = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_LoneDruid_SpiritBear_Entangle;
struct CBase_GetEntityClass_CDAC_Ability_LoneDruid_SpiritBear_Entangle { // src: server.dll:0x119670 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_LoneDruid_SpiritBear_Entangle() { // src: server.dll:0x119670 (695 B) "CDAC_Ability_LoneDruid_SpiritBear_Entangle"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_LoneDruid_SpiritBear_Entangle;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_LoneDruid_SpiritBear_Entangle> s_info(
            "lone_druid_spirit_bear_entangle", "CDAC_Ability_LoneDruid_SpiritBear_Entangle", "CDAC_Ability_LoneDruid_SpiritBear_Entangle", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_LoneDruid_SpiritBear_Entangle = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_DoomBringer_Doom;
struct CBase_GetEntityClass_CDAC_DoomBringer_Doom { // src: server.dll:0x11a810 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_DoomBringer_Doom() { // src: server.dll:0x11a810 (695 B) "CDAC_DoomBringer_Doom"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_DoomBringer_Doom;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_DoomBringer_Doom> s_info(
            "doom_bringer_doom", "CDAC_DoomBringer_Doom", "CDAC_DoomBringer_Doom", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_DoomBringer_Doom = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Venomancer_PlagueWard;
struct CBase_GetEntityClass_CDAC_Venomancer_PlagueWard { // src: server.dll:0x11b470 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Venomancer_PlagueWard() { // src: server.dll:0x11b470 (695 B) "CDAC_Venomancer_PlagueWard"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Venomancer_PlagueWard;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Venomancer_PlagueWard> s_info(
            "venomancer_plague_ward", "CDAC_Venomancer_PlagueWard", "CDAC_Venomancer_PlagueWard", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Venomancer_PlagueWard = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Venomancer_VenomousGale;
struct CBase_GetEntityClass_CDAC_Ability_Venomancer_VenomousGale { // src: server.dll:0x11c060 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Venomancer_VenomousGale() { // src: server.dll:0x11c060 (695 B) "CDAC_Ability_Venomancer_VenomousGale"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Venomancer_VenomousGale;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Venomancer_VenomousGale> s_info(
            "venomancer_venomous_gale", "CDAC_Ability_Venomancer_VenomousGale", "CDAC_Ability_Venomancer_VenomousGale", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Venomancer_VenomousGale = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Venomancer_PoisonSting;
struct CBase_GetEntityClass_CDAC_Ability_Venomancer_PoisonSting { // src: server.dll:0x11dd10 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Venomancer_PoisonSting() { // src: server.dll:0x11dd10 (695 B) "CDAC_Ability_Venomancer_PoisonSting"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Venomancer_PoisonSting;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Venomancer_PoisonSting> s_info(
            "venomancer_poison_sting", "CDAC_Ability_Venomancer_PoisonSting", "CDAC_Ability_Venomancer_PoisonSting", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Venomancer_PoisonSting = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_NaturesProphet_Summon;
struct CBase_GetEntityClass_CDAC_NaturesProphet_Summon { // src: server.dll:0x11e3a0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_NaturesProphet_Summon() { // src: server.dll:0x11e3a0 (695 B) "CDAC_NaturesProphet_Summon"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_NaturesProphet_Summon;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_NaturesProphet_Summon> s_info(
            "natures_prophet_summon_tree", "CDAC_NaturesProphet_Summon", "CDAC_NaturesProphet_Summon", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_NaturesProphet_Summon = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_LoneDruid_SummonBear;
struct CBase_GetEntityClass_CDAC_LoneDruid_SummonBear { // src: server.dll:0x11f1c0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_LoneDruid_SummonBear() { // src: server.dll:0x11f1c0 (695 B) "CDAC_LoneDruid_SummonBear"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_LoneDruid_SummonBear;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_LoneDruid_SummonBear> s_info(
            "lone_druid_summon_bear", "CDAC_LoneDruid_SummonBear", "CDAC_LoneDruid_SummonBear", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_LoneDruid_SummonBear = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Lycan_WolfSpawnAndShift;
struct CBase_GetEntityClass_CDAC_Lycan_WolfSpawnAndShift { // src: server.dll:0x1200f0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Lycan_WolfSpawnAndShift() { // src: server.dll:0x1200f0 (695 B) "CDAC_Lycan_WolfSpawnAndShift"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Lycan_WolfSpawnAndShift;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Lycan_WolfSpawnAndShift> s_info(
            "lycan_wolf_spawn_shift", "CDAC_Lycan_WolfSpawnAndShift", "CDAC_Lycan_WolfSpawnAndShift", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Lycan_WolfSpawnAndShift = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_TechiesBomb;
struct CBase_GetEntityClass_CDAC_TechiesBomb { // src: server.dll:0x1214f0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_TechiesBomb() { // src: server.dll:0x1214f0 (695 B) "CDAC_TechiesBomb"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_TechiesBomb;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_TechiesBomb> s_info(
            "techies_bomb", "CDAC_TechiesBomb", "CDAC_TechiesBomb", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_TechiesBomb = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Windrunner_Powershot;
struct CBase_GetEntityClass_CDAC_Ability_Windrunner_Powershot { // src: server.dll:0x122ba0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Windrunner_Powershot() { // src: server.dll:0x122ba0 (695 B) "CDAC_Ability_Windrunner_Powershot"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Windrunner_Powershot;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Windrunner_Powershot> s_info(
            "windrunner_powershot", "CDAC_Ability_Windrunner_Powershot", "CDAC_Ability_Windrunner_Powershot", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Windrunner_Powershot = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Disruptor_StaticStorm;
struct CBase_GetEntityClass_CDAC_Ability_Disruptor_StaticStorm { // src: server.dll:0x1246f0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Disruptor_StaticStorm() { // src: server.dll:0x1246f0 (695 B) "CDAC_Ability_Disruptor_StaticStorm"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Disruptor_StaticStorm;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Disruptor_StaticStorm> s_info(
            "disruptor_static_storm", "CDAC_Ability_Disruptor_StaticStorm", "CDAC_Ability_Disruptor_StaticStorm", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Disruptor_StaticStorm = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Lina_LagunaBlade;
struct CBase_GetEntityClass_CDAC_Ability_Lina_LagunaBlade { // src: server.dll:0x1257d0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Lina_LagunaBlade() { // src: server.dll:0x1257d0 (695 B) "CDAC_Ability_Lina_LagunaBlade"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Lina_LagunaBlade;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Lina_LagunaBlade> s_info(
            "lina_laguna_blade", "CDAC_Ability_Lina_LagunaBlade", "CDAC_Ability_Lina_LagunaBlade", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Lina_LagunaBlade = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Abaddon_AphoticShield;
struct CBase_GetEntityClass_CDAC_Ability_Abaddon_AphoticShield { // src: server.dll:0x126940 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Abaddon_AphoticShield() { // src: server.dll:0x126940 (695 B) "CDAC_Ability_Abaddon_AphoticShield"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Abaddon_AphoticShield;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Abaddon_AphoticShield> s_info(
            "abaddon_aphotic_shield", "CDAC_Ability_Abaddon_AphoticShield", "CDAC_Ability_Abaddon_AphoticShield", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Abaddon_AphoticShield = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Kunkka_GhostShip;
struct CBase_GetEntityClass_CDAC_Ability_Kunkka_GhostShip { // src: server.dll:0x127de0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Kunkka_GhostShip() { // src: server.dll:0x127de0 (695 B) "CDAC_Ability_Kunkka_GhostShip"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Kunkka_GhostShip;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Kunkka_GhostShip> s_info(
            "kunkka_ghostship", "CDAC_Ability_Kunkka_GhostShip", "CDAC_Ability_Kunkka_GhostShip", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Kunkka_GhostShip = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_ShadowShamanVoodoo;
struct CBase_GetEntityClass_CDAC_Ability_ShadowShamanVoodoo { // src: server.dll:0x129f00 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_ShadowShamanVoodoo() { // src: server.dll:0x129f00 (695 B) "CDAC_Ability_ShadowShamanVoodoo"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_ShadowShamanVoodoo;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_ShadowShamanVoodoo> s_info(
            "shadow_shaman_voodoo", "CDAC_Ability_ShadowShamanVoodoo", "CDAC_Ability_ShadowShamanVoodoo", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_ShadowShamanVoodoo = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_CrystalMaiden_BrillianceAura;
struct CBase_GetEntityClass_CDAC_Ability_CrystalMaiden_BrillianceAura { // src: server.dll:0x12a890 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_CrystalMaiden_BrillianceAura() { // src: server.dll:0x12a890 (695 B) "CDAC_Ability_CrystalMaiden_BrillianceAura"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_CrystalMaiden_BrillianceAura;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_CrystalMaiden_BrillianceAura> s_info(
            "crystal_maiden_brilliance_aura", "CDAC_Ability_CrystalMaiden_BrillianceAura", "CDAC_Ability_CrystalMaiden_BrillianceAura", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_CrystalMaiden_BrillianceAura = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Beastmaster_WildAxes;
struct CBase_GetEntityClass_CDAC_Ability_Beastmaster_WildAxes { // src: server.dll:0x12af90 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Beastmaster_WildAxes() { // src: server.dll:0x12af90 (695 B) "CDAC_Ability_Beastmaster_WildAxes"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Beastmaster_WildAxes;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Beastmaster_WildAxes> s_info(
            "beastmaster_wild_axes", "CDAC_Ability_Beastmaster_WildAxes", "CDAC_Ability_Beastmaster_WildAxes", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Beastmaster_WildAxes = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Sven_GodsStrength;
struct CBase_GetEntityClass_CDAC_Ability_Sven_GodsStrength { // src: server.dll:0x12d190 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Sven_GodsStrength() { // src: server.dll:0x12d190 (695 B) "CDAC_Ability_Sven_GodsStrength"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Sven_GodsStrength;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Sven_GodsStrength> s_info(
            "sven_gods_strength", "CDAC_Ability_Sven_GodsStrength", "CDAC_Ability_Sven_GodsStrength", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Sven_GodsStrength = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Sven_Cleave;
struct CBase_GetEntityClass_CDAC_Ability_Sven_Cleave { // src: server.dll:0x12de80 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Sven_Cleave() { // src: server.dll:0x12de80 (695 B) "CDAC_Ability_Sven_Cleave"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Sven_Cleave;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Sven_Cleave> s_info(
            "sven_cleave", "CDAC_Ability_Sven_Cleave", "CDAC_Ability_Sven_Cleave", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Sven_Cleave = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Lifestealer_Feast;
struct CBase_GetEntityClass_CDAC_Ability_Lifestealer_Feast { // src: server.dll:0x12e610 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Lifestealer_Feast() { // src: server.dll:0x12e610 (695 B) "CDAC_Ability_Lifestealer_Feast"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Lifestealer_Feast;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Lifestealer_Feast> s_info(
            "life_stealer_feast", "CDAC_Ability_Lifestealer_Feast", "CDAC_Ability_Lifestealer_Feast", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Lifestealer_Feast = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Sven_Great_Cleave;
struct CBase_GetEntityClass_CDAC_Ability_Sven_Great_Cleave { // src: server.dll:0x12edb0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Sven_Great_Cleave() { // src: server.dll:0x12edb0 (695 B) "CDAC_Ability_Sven_Great_Cleave"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Sven_Great_Cleave;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Sven_Great_Cleave> s_info(
            "sven_great_cleave", "CDAC_Ability_Sven_Great_Cleave", "CDAC_Ability_Sven_Great_Cleave", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Sven_Great_Cleave = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Warlock_Shadow_Word;
struct CBase_GetEntityClass_CDAC_Ability_Warlock_Shadow_Word { // src: server.dll:0x12f580 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Warlock_Shadow_Word() { // src: server.dll:0x12f580 (695 B) "CDAC_Ability_Warlock_Shadow_Word"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Warlock_Shadow_Word;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Warlock_Shadow_Word> s_info(
            "warlock_shadow_word", "CDAC_Ability_Warlock_Shadow_Word", "CDAC_Ability_Warlock_Shadow_Word", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Warlock_Shadow_Word = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Bloodseeker_BloodRage;
struct CBase_GetEntityClass_CDAC_Ability_Bloodseeker_BloodRage { // src: server.dll:0x130f20 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Bloodseeker_BloodRage() { // src: server.dll:0x130f20 (695 B) "CDAC_Ability_Bloodseeker_BloodRage"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Bloodseeker_BloodRage;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Bloodseeker_BloodRage> s_info(
            "bloodseeker_blood_rage", "CDAC_Ability_Bloodseeker_BloodRage", "CDAC_Ability_Bloodseeker_BloodRage", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Bloodseeker_BloodRage = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_ArcWarden_MagneticField;
struct CBase_GetEntityClass_CDAC_ArcWarden_MagneticField { // src: server.dll:0x131d20 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_ArcWarden_MagneticField() { // src: server.dll:0x131d20 (695 B) "CDAC_ArcWarden_MagneticField"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_ArcWarden_MagneticField;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_ArcWarden_MagneticField> s_info(
            "arc_warden_magnetic_field", "CDAC_ArcWarden_MagneticField", "CDAC_ArcWarden_MagneticField", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_ArcWarden_MagneticField = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_ArcWarden_TempestDouble;
struct CBase_GetEntityClass_CDAC_ArcWarden_TempestDouble { // src: server.dll:0x133190 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_ArcWarden_TempestDouble() { // src: server.dll:0x133190 (695 B) "CDAC_ArcWarden_TempestDouble"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_ArcWarden_TempestDouble;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_ArcWarden_TempestDouble> s_info(
            "arc_warden_tempest_double", "CDAC_ArcWarden_TempestDouble", "CDAC_ArcWarden_TempestDouble", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_ArcWarden_TempestDouble = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_ArcWarden_TempestDouble_NoItems;
struct CBase_GetEntityClass_CDAC_ArcWarden_TempestDouble_NoItems { // src: server.dll:0x135090 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_ArcWarden_TempestDouble_NoItems() { // src: server.dll:0x135090 (695 B) "CDAC_ArcWarden_TempestDouble_NoItems"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_ArcWarden_TempestDouble_NoItems;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_ArcWarden_TempestDouble_NoItems> s_info(
            "arc_warden_tempest_double_no_items", "CDAC_ArcWarden_TempestDouble_NoItems", "CDAC_ArcWarden_TempestDouble_NoItems", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_ArcWarden_TempestDouble_NoItems = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_SandKing_CausticFinale;
struct CBase_GetEntityClass_CDAC_Ability_SandKing_CausticFinale { // src: server.dll:0x1361e0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_SandKing_CausticFinale() { // src: server.dll:0x1361e0 (695 B) "CDAC_Ability_SandKing_CausticFinale"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_SandKing_CausticFinale;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_SandKing_CausticFinale> s_info(
            "sandking_caustic_finale", "CDAC_Ability_SandKing_CausticFinale", "CDAC_Ability_SandKing_CausticFinale", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_SandKing_CausticFinale = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Medusa_SplitShot;
struct CBase_GetEntityClass_CDAC_Ability_Medusa_SplitShot { // src: server.dll:0x137890 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Medusa_SplitShot() { // src: server.dll:0x137890 (695 B) "CDAC_Ability_Medusa_SplitShot"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Medusa_SplitShot;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Medusa_SplitShot> s_info(
            "medusa_split_shot", "CDAC_Ability_Medusa_SplitShot", "CDAC_Ability_Medusa_SplitShot", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Medusa_SplitShot = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_BlackDragon_SplashAttack;
struct CBase_GetEntityClass_CDAC_Ability_BlackDragon_SplashAttack { // src: server.dll:0x138770 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_BlackDragon_SplashAttack() { // src: server.dll:0x138770 (695 B) "CDAC_Ability_BlackDragon_SplashAttack"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_BlackDragon_SplashAttack;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_BlackDragon_SplashAttack> s_info(
            "black_dragon_splash_attack", "CDAC_Ability_BlackDragon_SplashAttack", "CDAC_Ability_BlackDragon_SplashAttack", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_BlackDragon_SplashAttack = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Roshan_SpellImmune;
struct CBase_GetEntityClass_CDAC_Ability_Roshan_SpellImmune { // src: server.dll:0x138e30 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Roshan_SpellImmune() { // src: server.dll:0x138e30 (695 B) "CDAC_Ability_Roshan_SpellImmune"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Roshan_SpellImmune;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Roshan_SpellImmune> s_info(
            "roshan_spell_immune", "CDAC_Ability_Roshan_SpellImmune", "CDAC_Ability_Roshan_SpellImmune", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Roshan_SpellImmune = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Thunder_Lizard_Bloodlust;
struct CBase_GetEntityClass_CDAC_Thunder_Lizard_Bloodlust { // src: server.dll:0x139560 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Thunder_Lizard_Bloodlust() { // src: server.dll:0x139560 (695 B) "CDAC_Thunder_Lizard_Bloodlust"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Thunder_Lizard_Bloodlust;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Thunder_Lizard_Bloodlust> s_info(
            "thunder_lizard_bloodlust", "CDAC_Thunder_Lizard_Bloodlust", "CDAC_Thunder_Lizard_Bloodlust", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Thunder_Lizard_Bloodlust = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_FacelessVoid_TimeWalk;
struct CBase_GetEntityClass_CDAC_Ability_FacelessVoid_TimeWalk { // src: server.dll:0x13b2e0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_FacelessVoid_TimeWalk() { // src: server.dll:0x13b2e0 (695 B) "CDAC_Ability_FacelessVoid_TimeWalk"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_FacelessVoid_TimeWalk;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_FacelessVoid_TimeWalk> s_info(
            "faceless_void_time_walk", "CDAC_Ability_FacelessVoid_TimeWalk", "CDAC_Ability_FacelessVoid_TimeWalk", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_FacelessVoid_TimeWalk = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_FacelessVoid_Chronocube;
struct CBase_GetEntityClass_CDAC_Ability_FacelessVoid_Chronocube { // src: server.dll:0x13c480 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_FacelessVoid_Chronocube() { // src: server.dll:0x13c480 (695 B) "CDAC_Ability_FacelessVoid_Chronocube"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_FacelessVoid_Chronocube;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_FacelessVoid_Chronocube> s_info(
            "faceless_void_chronocube", "CDAC_Ability_FacelessVoid_Chronocube", "CDAC_Ability_FacelessVoid_Chronocube", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_FacelessVoid_Chronocube = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake;
struct CBase_GetEntityClass_CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake { // src: server.dll:0x13e0b0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake() { // src: server.dll:0x13e0b0 (695 B) "CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake> s_info(
            "legion_commander_will_of_the_bullsnake", "CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake", "CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Legion_Commander_Duel;
struct CBase_GetEntityClass_CDAC_Ability_Legion_Commander_Duel { // src: server.dll:0x13e6f0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Legion_Commander_Duel() { // src: server.dll:0x13e6f0 (695 B) "CDAC_Ability_Legion_Commander_Duel"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Legion_Commander_Duel;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Legion_Commander_Duel> s_info(
            "legion_commander_duel", "CDAC_Ability_Legion_Commander_Duel", "CDAC_Ability_Legion_Commander_Duel", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Legion_Commander_Duel = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Nyx_Assassin_SpikedCarapace;
struct CBase_GetEntityClass_CDAC_Ability_Nyx_Assassin_SpikedCarapace { // src: server.dll:0x1429b0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Nyx_Assassin_SpikedCarapace() { // src: server.dll:0x1429b0 (695 B) "CDAC_Ability_Nyx_Assassin_SpikedCarapace"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Nyx_Assassin_SpikedCarapace;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Nyx_Assassin_SpikedCarapace> s_info(
            "nyx_assassin_spiked_carapace", "CDAC_Ability_Nyx_Assassin_SpikedCarapace", "CDAC_Ability_Nyx_Assassin_SpikedCarapace", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Nyx_Assassin_SpikedCarapace = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Nyx_Assassin_Vendetta;
struct CBase_GetEntityClass_CDAC_Ability_Nyx_Assassin_Vendetta { // src: server.dll:0x143970 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Nyx_Assassin_Vendetta() { // src: server.dll:0x143970 (695 B) "CDAC_Ability_Nyx_Assassin_Vendetta"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Nyx_Assassin_Vendetta;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Nyx_Assassin_Vendetta> s_info(
            "nyx_assassin_vendetta", "CDAC_Ability_Nyx_Assassin_Vendetta", "CDAC_Ability_Nyx_Assassin_Vendetta", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Nyx_Assassin_Vendetta = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Weaver_Shukuchi;
struct CBase_GetEntityClass_CDAC_Ability_Weaver_Shukuchi { // src: server.dll:0x144690 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Weaver_Shukuchi() { // src: server.dll:0x144690 (695 B) "CDAC_Ability_Weaver_Shukuchi"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Weaver_Shukuchi;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Weaver_Shukuchi> s_info(
            "weaver_shukuchi", "CDAC_Ability_Weaver_Shukuchi", "CDAC_Ability_Weaver_Shukuchi", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Weaver_Shukuchi = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Broodmother_Spin_Web;
struct CBase_GetEntityClass_CDAC_Ability_Broodmother_Spin_Web { // src: server.dll:0x148130 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Broodmother_Spin_Web() { // src: server.dll:0x148130 (695 B) "CDAC_Ability_Broodmother_Spin_Web"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Broodmother_Spin_Web;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Broodmother_Spin_Web> s_info(
            "broodmother_spin_web", "CDAC_Ability_Broodmother_Spin_Web", "CDAC_Ability_Broodmother_Spin_Web", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Broodmother_Spin_Web = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Broodmother_Spawn_Spiderlings;
struct CBase_GetEntityClass_CDAC_Ability_Broodmother_Spawn_Spiderlings { // src: server.dll:0x148f30 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Broodmother_Spawn_Spiderlings() { // src: server.dll:0x148f30 (695 B) "CDAC_Ability_Broodmother_Spawn_Spiderlings"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Broodmother_Spawn_Spiderlings;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Broodmother_Spawn_Spiderlings> s_info(
            "broodmother_spawn_spiderlings", "CDAC_Ability_Broodmother_Spawn_Spiderlings", "CDAC_Ability_Broodmother_Spawn_Spiderlings", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Broodmother_Spawn_Spiderlings = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Enigma_Primordial_Bonus;
struct CBase_GetEntityClass_CDAC_Enigma_Primordial_Bonus { // src: server.dll:0x14b1a0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Enigma_Primordial_Bonus() { // src: server.dll:0x14b1a0 (695 B) "CDAC_Enigma_Primordial_Bonus"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Enigma_Primordial_Bonus;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Enigma_Primordial_Bonus> s_info(
            "enigma_primordial_bonus", "CDAC_Enigma_Primordial_Bonus", "CDAC_Enigma_Primordial_Bonus", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Enigma_Primordial_Bonus = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Gyrocopter_Deadeye_Bonus;
struct CBase_GetEntityClass_CDAC_Gyrocopter_Deadeye_Bonus { // src: server.dll:0x14b5c0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Gyrocopter_Deadeye_Bonus() { // src: server.dll:0x14b5c0 (695 B) "CDAC_Gyrocopter_Deadeye_Bonus"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Gyrocopter_Deadeye_Bonus;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Gyrocopter_Deadeye_Bonus> s_info(
            "gyrocopter_deadeye_bonus", "CDAC_Gyrocopter_Deadeye_Bonus", "CDAC_Gyrocopter_Deadeye_Bonus", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Gyrocopter_Deadeye_Bonus = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_FacelessVoid_Assassin_Bonus;
struct CBase_GetEntityClass_CDAC_FacelessVoid_Assassin_Bonus { // src: server.dll:0x14be50 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_FacelessVoid_Assassin_Bonus() { // src: server.dll:0x14be50 (695 B) "CDAC_FacelessVoid_Assassin_Bonus"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_FacelessVoid_Assassin_Bonus;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_FacelessVoid_Assassin_Bonus> s_info(
            "faceless_void_assassin_bonus", "CDAC_FacelessVoid_Assassin_Bonus", "CDAC_FacelessVoid_Assassin_Bonus", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_FacelessVoid_Assassin_Bonus = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Lich_Mage_Bonus;
struct CBase_GetEntityClass_CDAC_Lich_Mage_Bonus { // src: server.dll:0x14c570 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Lich_Mage_Bonus() { // src: server.dll:0x14c570 (695 B) "CDAC_Lich_Mage_Bonus"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Lich_Mage_Bonus;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Lich_Mage_Bonus> s_info(
            "lich_mage_bonus", "CDAC_Lich_Mage_Bonus", "CDAC_Lich_Mage_Bonus", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Lich_Mage_Bonus = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Medusa_Hunter_Bonus;
struct CBase_GetEntityClass_CDAC_Medusa_Hunter_Bonus { // src: server.dll:0x14c910 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Medusa_Hunter_Bonus() { // src: server.dll:0x14c910 (695 B) "CDAC_Medusa_Hunter_Bonus"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Medusa_Hunter_Bonus;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Medusa_Hunter_Bonus> s_info(
            "medusa_hunter_bonus", "CDAC_Medusa_Hunter_Bonus", "CDAC_Medusa_Hunter_Bonus", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Medusa_Hunter_Bonus = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Techies_Inventor_Bonus;
struct CBase_GetEntityClass_CDAC_Techies_Inventor_Bonus { // src: server.dll:0x14cfb0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Techies_Inventor_Bonus() { // src: server.dll:0x14cfb0 (695 B) "CDAC_Techies_Inventor_Bonus"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Techies_Inventor_Bonus;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Techies_Inventor_Bonus> s_info(
            "techies_inventor_bonus", "CDAC_Techies_Inventor_Bonus", "CDAC_Techies_Inventor_Bonus", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Techies_Inventor_Bonus = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_VoidSpirit_Spirit_Bonus;
struct CBase_GetEntityClass_CDAC_VoidSpirit_Spirit_Bonus { // src: server.dll:0x14d2c0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_VoidSpirit_Spirit_Bonus() { // src: server.dll:0x14d2c0 (695 B) "CDAC_VoidSpirit_Spirit_Bonus"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_VoidSpirit_Spirit_Bonus;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_VoidSpirit_Spirit_Bonus> s_info(
            "void_spirit_spirit_bonus", "CDAC_VoidSpirit_Spirit_Bonus", "CDAC_VoidSpirit_Spirit_Bonus", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_VoidSpirit_Spirit_Bonus = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Warlord_Troll_Bonus;
struct CBase_GetEntityClass_CDAC_Warlord_Troll_Bonus { // src: server.dll:0x14d5d0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Warlord_Troll_Bonus() { // src: server.dll:0x14d5d0 (695 B) "CDAC_Warlord_Troll_Bonus"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Warlord_Troll_Bonus;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Warlord_Troll_Bonus> s_info(
            "troll_warlord_troll_bonus", "CDAC_Warlord_Troll_Bonus", "CDAC_Warlord_Troll_Bonus", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Warlord_Troll_Bonus = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Disruptor_Warlock_Bonus;
struct CBase_GetEntityClass_CDAC_Disruptor_Warlock_Bonus { // src: server.dll:0x14df30 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Disruptor_Warlock_Bonus() { // src: server.dll:0x14df30 (695 B) "CDAC_Disruptor_Warlock_Bonus"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Disruptor_Warlock_Bonus;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Disruptor_Warlock_Bonus> s_info(
            "disruptor_warlock_bonus", "CDAC_Disruptor_Warlock_Bonus", "CDAC_Disruptor_Warlock_Bonus", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Disruptor_Warlock_Bonus = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Sven_Knight_Bonus;
struct CBase_GetEntityClass_CDAC_Sven_Knight_Bonus { // src: server.dll:0x14e240 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Sven_Knight_Bonus() { // src: server.dll:0x14e240 (695 B) "CDAC_Sven_Knight_Bonus"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Sven_Knight_Bonus;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Sven_Knight_Bonus> s_info(
            "sven_knight_bonus", "CDAC_Sven_Knight_Bonus", "CDAC_Sven_Knight_Bonus", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Sven_Knight_Bonus = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Hobgen_Firebomb;
struct CBase_GetEntityClass_CDAC_Ability_Hobgen_Firebomb { // src: server.dll:0x14f490 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Hobgen_Firebomb() { // src: server.dll:0x14f490 (695 B) "CDAC_Ability_Hobgen_Firebomb"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Hobgen_Firebomb;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Hobgen_Firebomb> s_info(
            "hobgen_firebomb", "CDAC_Ability_Hobgen_Firebomb", "CDAC_Ability_Hobgen_Firebomb", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Hobgen_Firebomb = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Wisp_Tether;
struct CBase_GetEntityClass_CDAC_Ability_Wisp_Tether { // src: server.dll:0x1503a0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Wisp_Tether() { // src: server.dll:0x1503a0 (695 B) "CDAC_Ability_Wisp_Tether"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Wisp_Tether;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Wisp_Tether> s_info(
            "wisp_tether", "CDAC_Ability_Wisp_Tether", "CDAC_Ability_Wisp_Tether", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Wisp_Tether = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Wisp_Relocate;
struct CBase_GetEntityClass_CDAC_Ability_Wisp_Relocate { // src: server.dll:0x152f70 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Wisp_Relocate() { // src: server.dll:0x152f70 (695 B) "CDAC_Ability_Wisp_Relocate"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Wisp_Relocate;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Wisp_Relocate> s_info(
            "wisp_relocate", "CDAC_Ability_Wisp_Relocate", "CDAC_Ability_Wisp_Relocate", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Wisp_Relocate = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Magnus_Empower;
struct CBase_GetEntityClass_CDAC_Ability_Magnus_Empower { // src: server.dll:0x156000 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Magnus_Empower() { // src: server.dll:0x156000 (695 B) "CDAC_Ability_Magnus_Empower"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Magnus_Empower;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Magnus_Empower> s_info(
            "magnataur_empower", "CDAC_Ability_Magnus_Empower", "CDAC_Ability_Magnus_Empower", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Magnus_Empower = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Shadow_Demon_Demonic_Purge;
struct CBase_GetEntityClass_CDAC_Ability_Shadow_Demon_Demonic_Purge { // src: server.dll:0x157000 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Shadow_Demon_Demonic_Purge() { // src: server.dll:0x157000 (695 B) "CDAC_Ability_Shadow_Demon_Demonic_Purge"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Shadow_Demon_Demonic_Purge;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Shadow_Demon_Demonic_Purge> s_info(
            "shadow_demon_demonic_purge", "CDAC_Ability_Shadow_Demon_Demonic_Purge", "CDAC_Ability_Shadow_Demon_Demonic_Purge", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Shadow_Demon_Demonic_Purge = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Bristleback_QuillSpray;
struct CBase_GetEntityClass_CDAC_Ability_Bristleback_QuillSpray { // src: server.dll:0x158ff0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Bristleback_QuillSpray() { // src: server.dll:0x158ff0 (695 B) "CDAC_Ability_Bristleback_QuillSpray"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Bristleback_QuillSpray;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Bristleback_QuillSpray> s_info(
            "bristleback_quill_spray", "CDAC_Ability_Bristleback_QuillSpray", "CDAC_Ability_Bristleback_QuillSpray", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Bristleback_QuillSpray = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Dazzle_ShadowWave;
struct CBase_GetEntityClass_CDAC_Ability_Dazzle_ShadowWave { // src: server.dll:0x15a620 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Dazzle_ShadowWave() { // src: server.dll:0x15a620 (695 B) "CDAC_Ability_Dazzle_ShadowWave"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Dazzle_ShadowWave;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Dazzle_ShadowWave> s_info(
            "dazzle_shadow_wave", "CDAC_Ability_Dazzle_ShadowWave", "CDAC_Ability_Dazzle_ShadowWave", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Dazzle_ShadowWave = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_CrystalMaiden_Frostbite;
struct CBase_GetEntityClass_CDAC_Ability_CrystalMaiden_Frostbite { // src: server.dll:0x15cd90 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_CrystalMaiden_Frostbite() { // src: server.dll:0x15cd90 (695 B) "CDAC_Ability_CrystalMaiden_Frostbite"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_CrystalMaiden_Frostbite;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_CrystalMaiden_Frostbite> s_info(
            "crystal_maiden_frostbite", "CDAC_Ability_CrystalMaiden_Frostbite", "CDAC_Ability_CrystalMaiden_Frostbite", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_CrystalMaiden_Frostbite = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Storm_Spirit_Ball_Lightning;
struct CBase_GetEntityClass_CDAC_Ability_Storm_Spirit_Ball_Lightning { // src: server.dll:0x15da00 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Storm_Spirit_Ball_Lightning() { // src: server.dll:0x15da00 (695 B) "CDAC_Ability_Storm_Spirit_Ball_Lightning"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Storm_Spirit_Ball_Lightning;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Storm_Spirit_Ball_Lightning> s_info(
            "storm_spirit_ball_lightning", "CDAC_Ability_Storm_Spirit_Ball_Lightning", "CDAC_Ability_Storm_Spirit_Ball_Lightning", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Storm_Spirit_Ball_Lightning = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_EmberSpirit_SleightOfFist;
struct CBase_GetEntityClass_CDAC_Ability_EmberSpirit_SleightOfFist { // src: server.dll:0x15f530 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_EmberSpirit_SleightOfFist() { // src: server.dll:0x15f530 (695 B) "CDAC_Ability_EmberSpirit_SleightOfFist"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_EmberSpirit_SleightOfFist;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_EmberSpirit_SleightOfFist> s_info(
            "ember_spirit_sleight_of_fist", "CDAC_Ability_EmberSpirit_SleightOfFist", "CDAC_Ability_EmberSpirit_SleightOfFist", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_EmberSpirit_SleightOfFist = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Earth_Spirit_Geomagnetic_Grip;
struct CBase_GetEntityClass_CDAC_Ability_Earth_Spirit_Geomagnetic_Grip { // src: server.dll:0x1625b0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Earth_Spirit_Geomagnetic_Grip() { // src: server.dll:0x1625b0 (695 B) "CDAC_Ability_Earth_Spirit_Geomagnetic_Grip"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Earth_Spirit_Geomagnetic_Grip;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Earth_Spirit_Geomagnetic_Grip> s_info(
            "earth_spirit_geomagnetic_grip", "CDAC_Ability_Earth_Spirit_Geomagnetic_Grip", "CDAC_Ability_Earth_Spirit_Geomagnetic_Grip", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Earth_Spirit_Geomagnetic_Grip = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_VoidSpirit_Dissimilate;
struct CBase_GetEntityClass_CDAC_Ability_VoidSpirit_Dissimilate { // src: server.dll:0x163e00 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_VoidSpirit_Dissimilate() { // src: server.dll:0x163e00 (695 B) "CDAC_Ability_VoidSpirit_Dissimilate"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_VoidSpirit_Dissimilate;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_VoidSpirit_Dissimilate> s_info(
            "void_spirit_dissimilate", "CDAC_Ability_VoidSpirit_Dissimilate", "CDAC_Ability_VoidSpirit_Dissimilate", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_VoidSpirit_Dissimilate = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_GrannyLizard_ShotgunBlast;
struct CBase_GetEntityClass_CDAC_Ability_GrannyLizard_ShotgunBlast { // src: server.dll:0x166fb0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_GrannyLizard_ShotgunBlast() { // src: server.dll:0x166fb0 (695 B) "CDAC_Ability_GrannyLizard_ShotgunBlast"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_GrannyLizard_ShotgunBlast;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_GrannyLizard_ShotgunBlast> s_info(
            "granny_lizard_shotgun_blast", "CDAC_Ability_GrannyLizard_ShotgunBlast", "CDAC_Ability_GrannyLizard_ShotgunBlast", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_GrannyLizard_ShotgunBlast = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_GrannyLizard_Bazooka;
struct CBase_GetEntityClass_CDAC_Ability_GrannyLizard_Bazooka { // src: server.dll:0x168c70 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_GrannyLizard_Bazooka() { // src: server.dll:0x168c70 (695 B) "CDAC_Ability_GrannyLizard_Bazooka"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_GrannyLizard_Bazooka;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_GrannyLizard_Bazooka> s_info(
            "granny_lizard_bazooka", "CDAC_Ability_GrannyLizard_Bazooka", "CDAC_Ability_GrannyLizard_Bazooka", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_GrannyLizard_Bazooka = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_LegionCommander_ChampionBonus;
struct CBase_GetEntityClass_CDAC_Ability_LegionCommander_ChampionBonus { // src: server.dll:0x16ba40 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_LegionCommander_ChampionBonus() { // src: server.dll:0x16ba40 (695 B) "CDAC_Ability_LegionCommander_ChampionBonus"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_LegionCommander_ChampionBonus;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_LegionCommander_ChampionBonus> s_info(
            "legion_commander_champion_bonus", "CDAC_Ability_LegionCommander_ChampionBonus", "CDAC_Ability_LegionCommander_ChampionBonus", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_LegionCommander_ChampionBonus = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_EmberSpirit_Element;
struct CBase_GetEntityClass_CDAC_Ability_EmberSpirit_Element { // src: server.dll:0x16bd20 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_EmberSpirit_Element() { // src: server.dll:0x16bd20 (695 B) "CDAC_Ability_EmberSpirit_Element"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_EmberSpirit_Element;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_EmberSpirit_Element> s_info(
            "ember_spirit_element", "CDAC_Ability_EmberSpirit_Element", "CDAC_Ability_EmberSpirit_Element", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_EmberSpirit_Element = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_VoidSpirit_Element;
struct CBase_GetEntityClass_CDAC_Ability_VoidSpirit_Element { // src: server.dll:0x16bff0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_VoidSpirit_Element() { // src: server.dll:0x16bff0 (695 B) "CDAC_Ability_VoidSpirit_Element"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_VoidSpirit_Element;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_VoidSpirit_Element> s_info(
            "void_spirit_element", "CDAC_Ability_VoidSpirit_Element", "CDAC_Ability_VoidSpirit_Element", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_VoidSpirit_Element = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_StormSpirit_Element;
struct CBase_GetEntityClass_CDAC_Ability_StormSpirit_Element { // src: server.dll:0x16c2c0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_StormSpirit_Element() { // src: server.dll:0x16c2c0 (695 B) "CDAC_Ability_StormSpirit_Element"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_StormSpirit_Element;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_StormSpirit_Element> s_info(
            "storm_spirit_element", "CDAC_Ability_StormSpirit_Element", "CDAC_Ability_StormSpirit_Element", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_StormSpirit_Element = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_EarthSpirit_Element;
struct CBase_GetEntityClass_CDAC_Ability_EarthSpirit_Element { // src: server.dll:0x16c590 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_EarthSpirit_Element() { // src: server.dll:0x16c590 (695 B) "CDAC_Ability_EarthSpirit_Element"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_EarthSpirit_Element;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_EarthSpirit_Element> s_info(
            "earth_spirit_element", "CDAC_Ability_EarthSpirit_Element", "CDAC_Ability_EarthSpirit_Element", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_EarthSpirit_Element = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_LegionCommander_Element;
struct CBase_GetEntityClass_CDAC_Ability_LegionCommander_Element { // src: server.dll:0x16c860 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_LegionCommander_Element() { // src: server.dll:0x16c860 (695 B) "CDAC_Ability_LegionCommander_Element"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_LegionCommander_Element;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_LegionCommander_Element> s_info(
            "legion_commander_element", "CDAC_Ability_LegionCommander_Element", "CDAC_Ability_LegionCommander_Element", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_LegionCommander_Element = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Axe_Culling_Blade;
struct CBase_GetEntityClass_CDAC_Ability_Axe_Culling_Blade { // src: server.dll:0x16cb30 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Axe_Culling_Blade() { // src: server.dll:0x16cb30 (695 B) "CDAC_Ability_Axe_Culling_Blade"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Axe_Culling_Blade;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Axe_Culling_Blade> s_info(
            "axe_culling_blade", "CDAC_Ability_Axe_Culling_Blade", "CDAC_Ability_Axe_Culling_Blade", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Axe_Culling_Blade = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Axe_CounterHelix;
struct CBase_GetEntityClass_CDAC_Ability_Axe_CounterHelix { // src: server.dll:0x16d6e0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Axe_CounterHelix() { // src: server.dll:0x16d6e0 (695 B) "CDAC_Ability_Axe_CounterHelix"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Axe_CounterHelix;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Axe_CounterHelix> s_info(
            "axe_counter_helix", "CDAC_Ability_Axe_CounterHelix", "CDAC_Ability_Axe_CounterHelix", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Axe_CounterHelix = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_ShadowShaman_MassSerpentWard;
struct CBase_GetEntityClass_CDAC_ShadowShaman_MassSerpentWard { // src: server.dll:0x16e290 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_ShadowShaman_MassSerpentWard() { // src: server.dll:0x16e290 (695 B) "CDAC_ShadowShaman_MassSerpentWard"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_ShadowShaman_MassSerpentWard;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_ShadowShaman_MassSerpentWard> s_info(
            "shadow_shaman_mass_serpent_ward", "CDAC_ShadowShaman_MassSerpentWard", "CDAC_ShadowShaman_MassSerpentWard", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_ShadowShaman_MassSerpentWard = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Windrunner_Shackleshot;
struct CBase_GetEntityClass_CDAC_Ability_Windrunner_Shackleshot { // src: server.dll:0x16fb60 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Windrunner_Shackleshot() { // src: server.dll:0x16fb60 (695 B) "CDAC_Ability_Windrunner_Shackleshot"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Windrunner_Shackleshot;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Windrunner_Shackleshot> s_info(
            "windrunner_shackleshot", "CDAC_Ability_Windrunner_Shackleshot", "CDAC_Ability_Windrunner_Shackleshot", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Windrunner_Shackleshot = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Razor_StaticLink;
struct CBase_GetEntityClass_CDAC_Ability_Razor_StaticLink { // src: server.dll:0x171370 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Razor_StaticLink() { // src: server.dll:0x171370 (695 B) "CDAC_Ability_Razor_StaticLink"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Razor_StaticLink;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Razor_StaticLink> s_info(
            "razor_3star", "CDAC_Ability_Razor_StaticLink", "CDAC_Ability_Razor_StaticLink", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Razor_StaticLink = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_CrystalMaiden_3star;
struct CBase_GetEntityClass_CDAC_Ability_CrystalMaiden_3star { // src: server.dll:0x171fd0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_CrystalMaiden_3star() { // src: server.dll:0x171fd0 (695 B) "CDAC_Ability_CrystalMaiden_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_CrystalMaiden_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_CrystalMaiden_3star> s_info(
            "crystal_maiden_3star", "CDAC_Ability_CrystalMaiden_3star", "CDAC_Ability_CrystalMaiden_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_CrystalMaiden_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Terrorblade_3star;
struct CBase_GetEntityClass_CDAC_Ability_Terrorblade_3star { // src: server.dll:0x172550 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Terrorblade_3star() { // src: server.dll:0x172550 (695 B) "CDAC_Ability_Terrorblade_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Terrorblade_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Terrorblade_3star> s_info(
            "terrorblade_3star", "CDAC_Ability_Terrorblade_3star", "CDAC_Ability_Terrorblade_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Terrorblade_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Tiny_3star;
struct CBase_GetEntityClass_CDAC_Ability_Tiny_3star { // src: server.dll:0x172ec0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Tiny_3star() { // src: server.dll:0x172ec0 (695 B) "CDAC_Ability_Tiny_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Tiny_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Tiny_3star> s_info(
            "tiny_3star", "CDAC_Ability_Tiny_3star", "CDAC_Ability_Tiny_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Tiny_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Luna_Eclipse;
struct CBase_GetEntityClass_CDAC_Ability_Luna_Eclipse { // src: server.dll:0x1736f0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Luna_Eclipse() { // src: server.dll:0x1736f0 (695 B) "CDAC_Ability_Luna_Eclipse"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Luna_Eclipse;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Luna_Eclipse> s_info(
            "luna_3star", "CDAC_Ability_Luna_Eclipse", "CDAC_Ability_Luna_Eclipse", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Luna_Eclipse = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Dazzle_3star;
struct CBase_GetEntityClass_CDAC_Ability_Dazzle_3star { // src: server.dll:0x175730 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Dazzle_3star() { // src: server.dll:0x175730 (695 B) "CDAC_Ability_Dazzle_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Dazzle_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Dazzle_3star> s_info(
            "dazzle_3star", "CDAC_Ability_Dazzle_3star", "CDAC_Ability_Dazzle_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Dazzle_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Broodmother_3star;
struct CBase_GetEntityClass_CDAC_Ability_Broodmother_3star { // src: server.dll:0x176500 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Broodmother_3star() { // src: server.dll:0x176500 (695 B) "CDAC_Ability_Broodmother_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Broodmother_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Broodmother_3star> s_info(
            "broodmother_3star", "CDAC_Ability_Broodmother_3star", "CDAC_Ability_Broodmother_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Broodmother_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Pudge_3star;
struct CBase_GetEntityClass_CDAC_Ability_Pudge_3star { // src: server.dll:0x176eb0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Pudge_3star() { // src: server.dll:0x176eb0 (695 B) "CDAC_Ability_Pudge_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Pudge_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Pudge_3star> s_info(
            "pudge_3star", "CDAC_Ability_Pudge_3star", "CDAC_Ability_Pudge_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Pudge_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Viper_3star;
struct CBase_GetEntityClass_CDAC_Ability_Viper_3star { // src: server.dll:0x177ae0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Viper_3star() { // src: server.dll:0x177ae0 (695 B) "CDAC_Ability_Viper_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Viper_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Viper_3star> s_info(
            "viper_3star", "CDAC_Ability_Viper_3star", "CDAC_Ability_Viper_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Viper_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Beastmaster_3star;
struct CBase_GetEntityClass_CDAC_Ability_Beastmaster_3star { // src: server.dll:0x178e10 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Beastmaster_3star() { // src: server.dll:0x178e10 (695 B) "CDAC_Ability_Beastmaster_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Beastmaster_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Beastmaster_3star> s_info(
            "beastmaster_3star", "CDAC_Ability_Beastmaster_3star", "CDAC_Ability_Beastmaster_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Beastmaster_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Juggernaut_3star;
struct CBase_GetEntityClass_CDAC_Ability_Juggernaut_3star { // src: server.dll:0x179310 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Juggernaut_3star() { // src: server.dll:0x179310 (695 B) "CDAC_Ability_Juggernaut_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Juggernaut_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Juggernaut_3star> s_info(
            "juggernaut_3star", "CDAC_Ability_Juggernaut_3star", "CDAC_Ability_Juggernaut_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Juggernaut_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_QueenofPain_3star;
struct CBase_GetEntityClass_CDAC_Ability_QueenofPain_3star { // src: server.dll:0x1798a0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_QueenofPain_3star() { // src: server.dll:0x1798a0 (695 B) "CDAC_Ability_QueenofPain_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_QueenofPain_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_QueenofPain_3star> s_info(
            "queenofpain_3star", "CDAC_Ability_QueenofPain_3star", "CDAC_Ability_QueenofPain_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_QueenofPain_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_DrowRanger_FrostArrow;
struct CBase_GetEntityClass_CDAC_Ability_DrowRanger_FrostArrow { // src: server.dll:0x179ec0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_DrowRanger_FrostArrow() { // src: server.dll:0x179ec0 (695 B) "CDAC_Ability_DrowRanger_FrostArrow"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_DrowRanger_FrostArrow;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_DrowRanger_FrostArrow> s_info(
            "drow_ranger_3star", "CDAC_Ability_DrowRanger_FrostArrow", "CDAC_Ability_DrowRanger_FrostArrow", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_DrowRanger_FrostArrow = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Abaddon_Frostmourne;
struct CBase_GetEntityClass_CDAC_Ability_Abaddon_Frostmourne { // src: server.dll:0x17a6c0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Abaddon_Frostmourne() { // src: server.dll:0x17a6c0 (695 B) "CDAC_Ability_Abaddon_Frostmourne"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Abaddon_Frostmourne;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Abaddon_Frostmourne> s_info(
            "abaddon_3star", "CDAC_Ability_Abaddon_Frostmourne", "CDAC_Ability_Abaddon_Frostmourne", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Abaddon_Frostmourne = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Morphling_Champion;
struct CBase_GetEntityClass_CDAC_Ability_Morphling_Champion { // src: server.dll:0x17af80 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Morphling_Champion() { // src: server.dll:0x17af80 (695 B) "CDAC_Ability_Morphling_Champion"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Morphling_Champion;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Morphling_Champion> s_info(
            "morphling_3star", "CDAC_Ability_Morphling_Champion", "CDAC_Ability_Morphling_Champion", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Morphling_Champion = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Shadow_Fiend_3star;
struct CBase_GetEntityClass_CDAC_Ability_Shadow_Fiend_3star { // src: server.dll:0x17b8c0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Shadow_Fiend_3star() { // src: server.dll:0x17b8c0 (695 B) "CDAC_Ability_Shadow_Fiend_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Shadow_Fiend_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Shadow_Fiend_3star> s_info(
            "shadow_fiend_3star", "CDAC_Ability_Shadow_Fiend_3star", "CDAC_Ability_Shadow_Fiend_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Shadow_Fiend_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Magnus_3star;
struct CBase_GetEntityClass_CDAC_Ability_Magnus_3star { // src: server.dll:0x17bc20 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Magnus_3star() { // src: server.dll:0x17bc20 (695 B) "CDAC_Ability_Magnus_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Magnus_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Magnus_3star> s_info(
            "magnataur_3star", "CDAC_Ability_Magnus_3star", "CDAC_Ability_Magnus_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Magnus_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_StormSpirit_Overload;
struct CBase_GetEntityClass_CDAC_Ability_StormSpirit_Overload { // src: server.dll:0x17cab0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_StormSpirit_Overload() { // src: server.dll:0x17cab0 (695 B) "CDAC_Ability_StormSpirit_Overload"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_StormSpirit_Overload;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_StormSpirit_Overload> s_info(
            "storm_spirit_3star", "CDAC_Ability_StormSpirit_Overload", "CDAC_Ability_StormSpirit_Overload", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_StormSpirit_Overload = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Lifestealer_Rage;
struct CBase_GetEntityClass_CDAC_Ability_Lifestealer_Rage { // src: server.dll:0x17dd00 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Lifestealer_Rage() { // src: server.dll:0x17dd00 (695 B) "CDAC_Ability_Lifestealer_Rage"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Lifestealer_Rage;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Lifestealer_Rage> s_info(
            "life_stealer_3star", "CDAC_Ability_Lifestealer_Rage", "CDAC_Ability_Lifestealer_Rage", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Lifestealer_Rage = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Barricade_Aura;
struct CBase_GetEntityClass_CDAC_Ability_Barricade_Aura { // src: server.dll:0x225d40 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Barricade_Aura() { // src: server.dll:0x225d40 (695 B) "CDAC_Ability_Barricade_Aura"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Barricade_Aura;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Barricade_Aura> s_info(
            "barricade_aura_new", "CDAC_Ability_Barricade_Aura", "CDAC_Ability_Barricade_Aura", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Barricade_Aura = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Barricade_Aura_Rot1;
struct CBase_GetEntityClass_CDAC_Ability_Barricade_Aura_Rot1 { // src: server.dll:0x227260 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Barricade_Aura_Rot1() { // src: server.dll:0x227260 (695 B) "CDAC_Ability_Barricade_Aura_Rot1"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Barricade_Aura_Rot1;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Barricade_Aura_Rot1> s_info(
            "barricade_aura_rot1", "CDAC_Ability_Barricade_Aura_Rot1", "CDAC_Ability_Barricade_Aura_Rot1", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Barricade_Aura_Rot1 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Tombstone_Raise_Zombies_Old;
struct CBase_GetEntityClass_CDAC_Ability_Tombstone_Raise_Zombies_Old { // src: server.dll:0x24f470 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Tombstone_Raise_Zombies_Old() { // src: server.dll:0x24f470 (695 B) "CDAC_Ability_Tombstone_Raise_Zombies_Old"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Tombstone_Raise_Zombies_Old;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Tombstone_Raise_Zombies_Old> s_info(
            "tombstone_raise_zombies", "CDAC_Ability_Tombstone_Raise_Zombies_Old", "CDAC_Ability_Tombstone_Raise_Zombies_Old", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Tombstone_Raise_Zombies_Old = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Barricade_Aura_Old;
struct CBase_GetEntityClass_CDAC_Ability_Barricade_Aura_Old { // src: server.dll:0x250120 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Barricade_Aura_Old() { // src: server.dll:0x250120 (695 B) "CDAC_Ability_Barricade_Aura_Old"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Barricade_Aura_Old;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Barricade_Aura_Old> s_info(
            "barricade_aura", "CDAC_Ability_Barricade_Aura_Old", "CDAC_Ability_Barricade_Aura_Old", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Barricade_Aura_Old = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_TargetDummyTauntOld;
struct CBase_GetEntityClass_CDAC_TargetDummyTauntOld { // src: server.dll:0x251010 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_TargetDummyTauntOld() { // src: server.dll:0x251010 (695 B) "CDAC_TargetDummyTauntOld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_TargetDummyTauntOld;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_TargetDummyTauntOld> s_info(
            "target_dummy_taunt", "CDAC_TargetDummyTauntOld", "CDAC_TargetDummyTauntOld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_TargetDummyTauntOld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_HealingWard_HealingAura_Old;
struct CBase_GetEntityClass_CDAC_Ability_HealingWard_HealingAura_Old { // src: server.dll:0x251a20 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_HealingWard_HealingAura_Old() { // src: server.dll:0x251a20 (695 B) "CDAC_Ability_HealingWard_HealingAura_Old"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_HealingWard_HealingAura_Old;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_HealingWard_HealingAura_Old> s_info(
            "healing_ward_healing_aura", "CDAC_Ability_HealingWard_HealingAura_Old", "CDAC_Ability_HealingWard_HealingAura_Old", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_HealingWard_HealingAura_Old = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_HealingWard_HealingAura;
struct CBase_GetEntityClass_CDAC_Ability_HealingWard_HealingAura { // src: server.dll:0x26ce10 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_HealingWard_HealingAura() { // src: server.dll:0x26ce10 (695 B) "CDAC_Ability_HealingWard_HealingAura"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_HealingWard_HealingAura;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_HealingWard_HealingAura> s_info(
            "healing_ward_healing_aura_new", "CDAC_Ability_HealingWard_HealingAura", "CDAC_Ability_HealingWard_HealingAura", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_HealingWard_HealingAura = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_MangoTree_MangoThrow;
struct CBase_GetEntityClass_CDAC_MangoTree_MangoThrow { // src: server.dll:0x275610 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_MangoTree_MangoThrow() { // src: server.dll:0x275610 (695 B) "CDAC_MangoTree_MangoThrow"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_MangoTree_MangoThrow;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_MangoTree_MangoThrow> s_info(
            "mango_tree_mango_throw", "CDAC_MangoTree_MangoThrow", "CDAC_MangoTree_MangoThrow", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_MangoTree_MangoThrow = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_TargetDummyTaunt;
struct CBase_GetEntityClass_CDAC_TargetDummyTaunt { // src: server.dll:0x290a60 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_TargetDummyTaunt() { // src: server.dll:0x290a60 (695 B) "CDAC_TargetDummyTaunt"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_TargetDummyTaunt;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_TargetDummyTaunt> s_info(
            "target_dummy_taunt_new", "CDAC_TargetDummyTaunt", "CDAC_TargetDummyTaunt", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_TargetDummyTaunt = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Tombstone_Raise_Zombies;
struct CBase_GetEntityClass_CDAC_Ability_Tombstone_Raise_Zombies { // src: server.dll:0x2921b0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Tombstone_Raise_Zombies() { // src: server.dll:0x2921b0 (695 B) "CDAC_Ability_Tombstone_Raise_Zombies"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Tombstone_Raise_Zombies;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Tombstone_Raise_Zombies> s_info(
            "tombstone_raise_zombies_new", "CDAC_Ability_Tombstone_Raise_Zombies", "CDAC_Ability_Tombstone_Raise_Zombies", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Tombstone_Raise_Zombies = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_NPC_AssassinBase;
struct CBase_GetEntityClass_CDAC_NPC_AssassinBase { // src: server.dll:0x2c7d90 base "CDAC_NPC"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_npc", "CDAC_NPC", "CDAC_NPC", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_NPC_AssassinBase() { // src: server.dll:0x2c7d90 (695 B) "CDAC_NPC_AssassinBase"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_NPC_AssassinBase;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_NPC_AssassinBase> s_info(
            "dac_npc_assassin", "CDAC_NPC_AssassinBase", "CDAC_NPC_AssassinBase", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_NPC_AssassinBase = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_NPC_Bloodseeker;
struct CBase_GetEntityClass_CDAC_NPC_Bloodseeker { // src: server.dll:0x2c8fd0 base "CDAC_NPC"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_npc", "CDAC_NPC", "CDAC_NPC", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_NPC_Bloodseeker() { // src: server.dll:0x2c8fd0 (695 B) "CDAC_NPC_Bloodseeker"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_NPC_Bloodseeker;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_NPC_Bloodseeker> s_info(
            "dac_npc_bloodseeker", "CDAC_NPC_Bloodseeker", "CDAC_NPC_Bloodseeker", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_NPC_Bloodseeker = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_NPC_ArcWarden;
struct CBase_GetEntityClass_CDAC_NPC_ArcWarden { // src: server.dll:0x2c96a0 base "CDAC_NPC"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_npc", "CDAC_NPC", "CDAC_NPC", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_NPC_ArcWarden() { // src: server.dll:0x2c96a0 (695 B) "CDAC_NPC_ArcWarden"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_NPC_ArcWarden;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_NPC_ArcWarden> s_info(
            "dac_npc_arc_warden", "CDAC_NPC_ArcWarden", "CDAC_NPC_ArcWarden", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_NPC_ArcWarden = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_VengefulSpirit_WaveOfTerror;
struct CBase_GetEntityClass_CDAC_Ability_VengefulSpirit_WaveOfTerror { // src: server.dll:0x2f45b0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_VengefulSpirit_WaveOfTerror() { // src: server.dll:0x2f45b0 (695 B) "CDAC_Ability_VengefulSpirit_WaveOfTerror"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_VengefulSpirit_WaveOfTerror;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_VengefulSpirit_WaveOfTerror> s_info(
            "vengefulspirit_wave_of_terror", "CDAC_Ability_VengefulSpirit_WaveOfTerror", "CDAC_Ability_VengefulSpirit_WaveOfTerror", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_VengefulSpirit_WaveOfTerror = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_VengefulSpirit_3star;
struct CBase_GetEntityClass_CDAC_Ability_VengefulSpirit_3star { // src: server.dll:0x2f5720 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_VengefulSpirit_3star() { // src: server.dll:0x2f5720 (695 B) "CDAC_Ability_VengefulSpirit_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_VengefulSpirit_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_VengefulSpirit_3star> s_info(
            "vengefulspirit_3star", "CDAC_Ability_VengefulSpirit_3star", "CDAC_Ability_VengefulSpirit_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_VengefulSpirit_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_DeathProphet_Exorcism;
struct CBase_GetEntityClass_CDAC_Ability_DeathProphet_Exorcism { // src: server.dll:0x2f5f70 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_DeathProphet_Exorcism() { // src: server.dll:0x2f5f70 (695 B) "CDAC_Ability_DeathProphet_Exorcism"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_DeathProphet_Exorcism;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_DeathProphet_Exorcism> s_info(
            "death_prophet_exorcism", "CDAC_Ability_DeathProphet_Exorcism", "CDAC_Ability_DeathProphet_Exorcism", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_DeathProphet_Exorcism = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_SpiritBreaker_ChargeOfDarkness;
struct CBase_GetEntityClass_CDAC_Ability_SpiritBreaker_ChargeOfDarkness { // src: server.dll:0x2f8fe0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_SpiritBreaker_ChargeOfDarkness() { // src: server.dll:0x2f8fe0 (695 B) "CDAC_Ability_SpiritBreaker_ChargeOfDarkness"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_SpiritBreaker_ChargeOfDarkness;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_SpiritBreaker_ChargeOfDarkness> s_info(
            "spirit_breaker_charge_of_darkness", "CDAC_Ability_SpiritBreaker_ChargeOfDarkness", "CDAC_Ability_SpiritBreaker_ChargeOfDarkness", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_SpiritBreaker_ChargeOfDarkness = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_SpiritBreaker_3star;
struct CBase_GetEntityClass_CDAC_Ability_SpiritBreaker_3star { // src: server.dll:0x2fd010 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_SpiritBreaker_3star() { // src: server.dll:0x2fd010 (695 B) "CDAC_Ability_SpiritBreaker_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_SpiritBreaker_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_SpiritBreaker_3star> s_info(
            "spirit_breaker_3star", "CDAC_Ability_SpiritBreaker_3star", "CDAC_Ability_SpiritBreaker_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_SpiritBreaker_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Meepo_Poof;
struct CBase_GetEntityClass_CDAC_Ability_Meepo_Poof { // src: server.dll:0x2fd7f0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Meepo_Poof() { // src: server.dll:0x2fd7f0 (695 B) "CDAC_Ability_Meepo_Poof"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Meepo_Poof;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Meepo_Poof> s_info(
            "meepo_poof", "CDAC_Ability_Meepo_Poof", "CDAC_Ability_Meepo_Poof", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Meepo_Poof = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Meepo_DividedWeStand;
struct CBase_GetEntityClass_CDAC_Ability_Meepo_DividedWeStand { // src: server.dll:0x300020 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Meepo_DividedWeStand() { // src: server.dll:0x300020 (695 B) "CDAC_Ability_Meepo_DividedWeStand"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Meepo_DividedWeStand;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Meepo_DividedWeStand> s_info(
            "meepo_divided_we_stand", "CDAC_Ability_Meepo_DividedWeStand", "CDAC_Ability_Meepo_DividedWeStand", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Meepo_DividedWeStand = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_WraithKing_WraithfireBlast;
struct CBase_GetEntityClass_CDAC_Ability_WraithKing_WraithfireBlast { // src: server.dll:0x301710 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_WraithKing_WraithfireBlast() { // src: server.dll:0x301710 (695 B) "CDAC_Ability_WraithKing_WraithfireBlast"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_WraithKing_WraithfireBlast;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_WraithKing_WraithfireBlast> s_info(
            "wraith_king_wraithfire_blast", "CDAC_Ability_WraithKing_WraithfireBlast", "CDAC_Ability_WraithKing_WraithfireBlast", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_WraithKing_WraithfireBlast = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_WraithKing_RaiseDead;
struct CBase_GetEntityClass_CDAC_Ability_WraithKing_RaiseDead { // src: server.dll:0x302cd0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_WraithKing_RaiseDead() { // src: server.dll:0x302cd0 (695 B) "CDAC_Ability_WraithKing_RaiseDead"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_WraithKing_RaiseDead;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_WraithKing_RaiseDead> s_info(
            "wraith_king_raise_dead", "CDAC_Ability_WraithKing_RaiseDead", "CDAC_Ability_WraithKing_RaiseDead", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_WraithKing_RaiseDead = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Rubick_FadeBolt;
struct CBase_GetEntityClass_CDAC_Ability_Rubick_FadeBolt { // src: server.dll:0x302fa0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Rubick_FadeBolt() { // src: server.dll:0x302fa0 (695 B) "CDAC_Ability_Rubick_FadeBolt"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Rubick_FadeBolt;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Rubick_FadeBolt> s_info(
            "rubick_fade_bolt", "CDAC_Ability_Rubick_FadeBolt", "CDAC_Ability_Rubick_FadeBolt", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Rubick_FadeBolt = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Rubick_SpellSteal;
struct CBase_GetEntityClass_CDAC_Ability_Rubick_SpellSteal { // src: server.dll:0x304590 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Rubick_SpellSteal() { // src: server.dll:0x304590 (695 B) "CDAC_Ability_Rubick_SpellSteal"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Rubick_SpellSteal;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Rubick_SpellSteal> s_info(
            "rubick_spell_steal", "CDAC_Ability_Rubick_SpellSteal", "CDAC_Ability_Rubick_SpellSteal", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Rubick_SpellSteal = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Lich_FrostShield;
struct CBase_GetEntityClass_CDAC_Ability_Lich_FrostShield { // src: server.dll:0x305b50 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Lich_FrostShield() { // src: server.dll:0x305b50 (695 B) "CDAC_Ability_Lich_FrostShield"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Lich_FrostShield;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Lich_FrostShield> s_info(
            "lich_frost_shield", "CDAC_Ability_Lich_FrostShield", "CDAC_Ability_Lich_FrostShield", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Lich_FrostShield = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Pangolier_ShieldCrash;
struct CBase_GetEntityClass_CDAC_Ability_Pangolier_ShieldCrash { // src: server.dll:0x307740 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Pangolier_ShieldCrash() { // src: server.dll:0x307740 (695 B) "CDAC_Ability_Pangolier_ShieldCrash"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Pangolier_ShieldCrash;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Pangolier_ShieldCrash> s_info(
            "pangolier_shield_crash", "CDAC_Ability_Pangolier_ShieldCrash", "CDAC_Ability_Pangolier_ShieldCrash", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Pangolier_ShieldCrash = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Spectre_SpectralDagger;
struct CBase_GetEntityClass_CDAC_Ability_Spectre_SpectralDagger { // src: server.dll:0x309a40 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Spectre_SpectralDagger() { // src: server.dll:0x309a40 (695 B) "CDAC_Ability_Spectre_SpectralDagger"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Spectre_SpectralDagger;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Spectre_SpectralDagger> s_info(
            "spectre_spectral_dagger", "CDAC_Ability_Spectre_SpectralDagger", "CDAC_Ability_Spectre_SpectralDagger", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Spectre_SpectralDagger = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Spectre_3star;
struct CBase_GetEntityClass_CDAC_Ability_Spectre_3star { // src: server.dll:0x30bf00 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Spectre_3star() { // src: server.dll:0x30bf00 (695 B) "CDAC_Ability_Spectre_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Spectre_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Spectre_3star> s_info(
            "spectre_3star", "CDAC_Ability_Spectre_3star", "CDAC_Ability_Spectre_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Spectre_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Enchantress_3star;
struct CBase_GetEntityClass_CDAC_Ability_Enchantress_3star { // src: server.dll:0x30d380 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Enchantress_3star() { // src: server.dll:0x30d380 (695 B) "CDAC_Ability_Enchantress_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Enchantress_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Enchantress_3star> s_info(
            "enchantress_3star", "CDAC_Ability_Enchantress_3star", "CDAC_Ability_Enchantress_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Enchantress_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_BountyHunter_3star;
struct CBase_GetEntityClass_CDAC_Ability_BountyHunter_3star { // src: server.dll:0x30e070 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_BountyHunter_3star() { // src: server.dll:0x30e070 (695 B) "CDAC_Ability_BountyHunter_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_BountyHunter_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_BountyHunter_3star> s_info(
            "bounty_hunter_3star", "CDAC_Ability_BountyHunter_3star", "CDAC_Ability_BountyHunter_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_BountyHunter_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Kunkka_3star;
struct CBase_GetEntityClass_CDAC_Ability_Kunkka_3star { // src: server.dll:0x30e9e0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Kunkka_3star() { // src: server.dll:0x30e9e0 (695 B) "CDAC_Ability_Kunkka_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Kunkka_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Kunkka_3star> s_info(
            "kunkka_3star", "CDAC_Ability_Kunkka_3star", "CDAC_Ability_Kunkka_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Kunkka_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Alchemist_3star;
struct CBase_GetEntityClass_CDAC_Ability_Alchemist_3star { // src: server.dll:0x30fa20 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Alchemist_3star() { // src: server.dll:0x30fa20 (695 B) "CDAC_Ability_Alchemist_3star"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Alchemist_3star;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Alchemist_3star> s_info(
            "alchemist_3star", "CDAC_Ability_Alchemist_3star", "CDAC_Ability_Alchemist_3star", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Alchemist_3star = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_Crit;
struct CBase_GetEntityClass_CDAC_Ability_WildAlliance_Crit { // src: server.dll:0x3107e0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_WildAlliance_Crit() { // src: server.dll:0x3107e0 (695 B) "CDAC_Ability_WildAlliance_Crit"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_Crit;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_WildAlliance_Crit> s_info(
            "wild_alliance_crit", "CDAC_Ability_WildAlliance_Crit", "CDAC_Ability_WildAlliance_Crit", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_Crit = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_Evasion;
struct CBase_GetEntityClass_CDAC_Ability_WildAlliance_Evasion { // src: server.dll:0x310e80 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_WildAlliance_Evasion() { // src: server.dll:0x310e80 (695 B) "CDAC_Ability_WildAlliance_Evasion"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_Evasion;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_WildAlliance_Evasion> s_info(
            "wild_alliance_evasion", "CDAC_Ability_WildAlliance_Evasion", "CDAC_Ability_WildAlliance_Evasion", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_Evasion = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_Enchantress;
struct CBase_GetEntityClass_CDAC_Ability_WildAlliance_Enchantress { // src: server.dll:0x3114a0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_WildAlliance_Enchantress() { // src: server.dll:0x3114a0 (695 B) "CDAC_Ability_WildAlliance_Enchantress"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_Enchantress;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_WildAlliance_Enchantress> s_info(
            "enchantress_wild_alliance_bonus", "CDAC_Ability_WildAlliance_Enchantress", "CDAC_Ability_WildAlliance_Enchantress", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_Enchantress = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_Magnus;
struct CBase_GetEntityClass_CDAC_Ability_WildAlliance_Magnus { // src: server.dll:0x311820 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_WildAlliance_Magnus() { // src: server.dll:0x311820 (695 B) "CDAC_Ability_WildAlliance_Magnus"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_Magnus;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_WildAlliance_Magnus> s_info(
            "magnus_wild_alliance_bonus", "CDAC_Ability_WildAlliance_Magnus", "CDAC_Ability_WildAlliance_Magnus", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_Magnus = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_TreantProtector;
struct CBase_GetEntityClass_CDAC_Ability_WildAlliance_TreantProtector { // src: server.dll:0x312540 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_WildAlliance_TreantProtector() { // src: server.dll:0x312540 (695 B) "CDAC_Ability_WildAlliance_TreantProtector"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_TreantProtector;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_WildAlliance_TreantProtector> s_info(
            "treant_protector_wild_alliance_bonus", "CDAC_Ability_WildAlliance_TreantProtector", "CDAC_Ability_WildAlliance_TreantProtector", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_TreantProtector = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_Beastmaster;
struct CBase_GetEntityClass_CDAC_Ability_WildAlliance_Beastmaster { // src: server.dll:0x312c50 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_WildAlliance_Beastmaster() { // src: server.dll:0x312c50 (695 B) "CDAC_Ability_WildAlliance_Beastmaster"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_Beastmaster;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_WildAlliance_Beastmaster> s_info(
            "beastmaster_wild_alliance_bonus", "CDAC_Ability_WildAlliance_Beastmaster", "CDAC_Ability_WildAlliance_Beastmaster", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_Beastmaster = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_LoneDruid;
struct CBase_GetEntityClass_CDAC_Ability_WildAlliance_LoneDruid { // src: server.dll:0x313680 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_WildAlliance_LoneDruid() { // src: server.dll:0x313680 (695 B) "CDAC_Ability_WildAlliance_LoneDruid"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_LoneDruid;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_WildAlliance_LoneDruid> s_info(
            "lone_druid_wild_alliance_bonus", "CDAC_Ability_WildAlliance_LoneDruid", "CDAC_Ability_WildAlliance_LoneDruid", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_LoneDruid = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_NaturesProphet;
struct CBase_GetEntityClass_CDAC_Ability_WildAlliance_NaturesProphet { // src: server.dll:0x314140 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_WildAlliance_NaturesProphet() { // src: server.dll:0x314140 (695 B) "CDAC_Ability_WildAlliance_NaturesProphet"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_NaturesProphet;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_WildAlliance_NaturesProphet> s_info(
            "natures_prophet_wild_alliance_bonus", "CDAC_Ability_WildAlliance_NaturesProphet", "CDAC_Ability_WildAlliance_NaturesProphet", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_NaturesProphet = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_SplashAttack;
struct CBase_GetEntityClass_CDAC_Ability_WildAlliance_SplashAttack { // src: server.dll:0x314700 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_WildAlliance_SplashAttack() { // src: server.dll:0x314700 (695 B) "CDAC_Ability_WildAlliance_SplashAttack"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_SplashAttack;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_WildAlliance_SplashAttack> s_info(
            "wild_alliance_splash_attack", "CDAC_Ability_WildAlliance_SplashAttack", "CDAC_Ability_WildAlliance_SplashAttack", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_WildAlliance_SplashAttack = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Cinderwall_Aura;
struct CBase_GetEntityClass_CDAC_Ability_Cinderwall_Aura { // src: server.dll:0x353ed0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Cinderwall_Aura() { // src: server.dll:0x353ed0 (695 B) "CDAC_Ability_Cinderwall_Aura"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Cinderwall_Aura;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Cinderwall_Aura> s_info(
            "cinderwall_aura", "CDAC_Ability_Cinderwall_Aura", "CDAC_Ability_Cinderwall_Aura", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Cinderwall_Aura = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Anessix_Passive;
struct CBase_GetEntityClass_CDAC_Ability_Anessix_Passive { // src: server.dll:0x354b80 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Anessix_Passive() { // src: server.dll:0x354b80 (695 B) "CDAC_Ability_Anessix_Passive"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Anessix_Passive;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Anessix_Passive> s_info(
            "anessix_passive", "CDAC_Ability_Anessix_Passive", "CDAC_Ability_Anessix_Passive", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Anessix_Passive = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_DemonWarriorProtect;
struct CBase_GetEntityClass_CDAC_Ability_DemonWarriorProtect { // src: server.dll:0x3563f0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_DemonWarriorProtect() { // src: server.dll:0x3563f0 (695 B) "CDAC_Ability_DemonWarriorProtect"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_DemonWarriorProtect;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_DemonWarriorProtect> s_info(
            "demon_warrior_protect", "CDAC_Ability_DemonWarriorProtect", "CDAC_Ability_DemonWarriorProtect", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_DemonWarriorProtect = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_DemonWarriorBash;
struct CBase_GetEntityClass_CDAC_Ability_DemonWarriorBash { // src: server.dll:0x3579c0 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_DemonWarriorBash() { // src: server.dll:0x3579c0 (695 B) "CDAC_Ability_DemonWarriorBash"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_DemonWarriorBash;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_DemonWarriorBash> s_info(
            "demon_warrior_bash", "CDAC_Ability_DemonWarriorBash", "CDAC_Ability_DemonWarriorBash", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_DemonWarriorBash = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_AnessixArcherPassive;
struct CBase_GetEntityClass_CDAC_Ability_AnessixArcherPassive { // src: server.dll:0x358750 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_AnessixArcherPassive() { // src: server.dll:0x358750 (695 B) "CDAC_Ability_AnessixArcherPassive"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_AnessixArcherPassive;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_AnessixArcherPassive> s_info(
            "anessix_companion_archer_passive", "CDAC_Ability_AnessixArcherPassive", "CDAC_Ability_AnessixArcherPassive", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_AnessixArcherPassive = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Hobgen_Passive;
struct CBase_GetEntityClass_CDAC_Ability_Hobgen_Passive { // src: server.dll:0x389c80 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Hobgen_Passive() { // src: server.dll:0x389c80 (695 B) "CDAC_Ability_Hobgen_Passive"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Hobgen_Passive;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Hobgen_Passive> s_info(
            "hobgen_passive", "CDAC_Ability_Hobgen_Passive", "CDAC_Ability_Hobgen_Passive", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Hobgen_Passive = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDAC_Ability_Jull_Passive;
struct CBase_GetEntityClass_CDAC_Ability_Jull_Passive { // src: server.dll:0x394900 base "CDAC_Ability"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "dac_ability", "CDAC_Ability", "CDAC_Ability", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDAC_Ability_Jull_Passive() { // src: server.dll:0x394900 (695 B) "CDAC_Ability_Jull_Passive"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDAC_Ability_Jull_Passive;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDAC_Ability_Jull_Passive> s_info(
            "jull_passive", "CDAC_Ability_Jull_Passive", "CDAC_Ability_Jull_Passive", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDAC_Ability_Jull_Passive = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEnvCubemapBox;
struct CBase_GetEntityClass_CEnvCubemapBox { // src: server.dll:0x3b2d70 base "CEnvCubemap"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "env_cubemap", "CEnvCubemap", "CEnvCubemap", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEnvCubemapBox() { // src: server.dll:0x3b2d70 (695 B) "CEnvCubemapBox"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEnvCubemapBox;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEnvCubemapBox> s_info(
            "env_cubemap_box", "CEnvCubemapBox", "CEnvCubemapBox", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEnvCubemapBox = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTonemapTrigger;
struct CBase_GetEntityClass_CTonemapTrigger { // src: server.dll:0x3bf140 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTonemapTrigger() { // src: server.dll:0x3bf140 (695 B) "CTonemapTrigger"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTonemapTrigger;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTonemapTrigger> s_info(
            "trigger_tonemap", "CTonemapTrigger", "CTonemapTrigger", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTonemapTrigger = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFogTrigger;
struct CBase_GetEntityClass_CFogTrigger { // src: server.dll:0x3cb610 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFogTrigger() { // src: server.dll:0x3cb610 (695 B) "CFogTrigger"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFogTrigger;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFogTrigger> s_info(
            "trigger_fog", "CFogTrigger", "CFogTrigger", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFogTrigger = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CInfoTarget;
struct CBase_GetEntityClass_CInfoTarget { // src: server.dll:0x3cc330 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CInfoTarget() { // src: server.dll:0x3cc330 (688 B) "CInfoTarget"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CInfoTarget;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CInfoTarget> s_info(
            "info_target", "CInfoTarget", "CInfoTarget", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CInfoTarget = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CInfoParticleTarget;
struct CBase_GetEntityClass_CInfoParticleTarget { // src: server.dll:0x3cc710 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CInfoParticleTarget() { // src: server.dll:0x3cc710 (688 B) "CInfoParticleTarget"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CInfoParticleTarget;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CInfoParticleTarget> s_info(
            "info_particle_target", "CInfoParticleTarget", "CInfoParticleTarget", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CInfoParticleTarget = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CInfoWorldLayer;
CEntityClass* GetEntityClass_CInfoWorldLayer() { // src: server.dll:0x3cd3b0 (560 B) "CInfoWorldLayer"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CInfoWorldLayer;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "info_world_layer", "CInfoWorldLayer", "CInfoWorldLayer", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CInfoWorldLayer = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPostProcessingVolume;
struct CBase_GetEntityClass_CPostProcessingVolume { // src: server.dll:0x3d3190 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPostProcessingVolume() { // src: server.dll:0x3d3190 (695 B) "CPostProcessingVolume"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPostProcessingVolume;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPostProcessingVolume> s_info(
            "post_processing_volume", "CPostProcessingVolume", "CPostProcessingVolume", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPostProcessingVolume = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFogController;
CEntityClass* GetEntityClass_CFogController() { // src: server.dll:0x3d5a00 (560 B) "CFogController"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFogController;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_fog_controller", "CFogController", "CFogController", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFogController = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CBaseViewModel;
struct CBase_GetEntityClass_CBaseViewModel { // src: server.dll:0x3dfe30 base "CBaseAnimatingOverlay"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "baseanimating_overlay", "CBaseAnimatingOverlay", "CBaseAnimatingOverlay", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CBaseViewModel() { // src: server.dll:0x3dfe30 (695 B) "CBaseViewModel"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CBaseViewModel;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CBaseViewModel> s_info(
            "viewmodel", "CBaseViewModel", "CBaseViewModel", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CBaseViewModel = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CAmbientGeneric;
struct CBase_GetEntityClass_CAmbientGeneric { // src: server.dll:0x423ae0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CAmbientGeneric() { // src: server.dll:0x423ae0 (688 B) "CAmbientGeneric"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CAmbientGeneric;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CAmbientGeneric> s_info(
            "ambient_generic", "CAmbientGeneric", "CAmbientGeneric", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CAmbientGeneric = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CRagdollMagnet;
struct CBase_GetEntityClass_CRagdollMagnet { // src: server.dll:0x4312c0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CRagdollMagnet() { // src: server.dll:0x4312c0 (688 B) "CRagdollMagnet"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CRagdollMagnet;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CRagdollMagnet> s_info(
            "phys_ragdollmagnet", "CRagdollMagnet", "CRagdollMagnet", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CRagdollMagnet = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CServerOnlyEntity;
CEntityClass* GetEntityClass_CServerOnlyEntity() { // src: server.dll:0x435910 (553 B) "CServerOnlyEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CServerOnlyEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "CServerOnlyEntity", "CServerOnlyEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CServerOnlyEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDynamicPropAlias_dynamic_prop;
struct CBase_GetEntityClass_CDynamicPropAlias_dynamic_prop { // src: server.dll:0x437fd0 base "CDynamicProp"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "prop_dynamic", "CDynamicProp", "CDynamicProp", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDynamicPropAlias_dynamic_prop() { // src: server.dll:0x437fd0 (695 B) "CDynamicPropAlias_dynamic_prop"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDynamicPropAlias_dynamic_prop;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDynamicPropAlias_dynamic_prop> s_info(
            "dynamic_prop", "CDynamicPropAlias_dynamic_prop", "CDynamicPropAlias_dynamic_prop", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDynamicPropAlias_dynamic_prop = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDynamicPropAlias_prop_dynamic_override;
struct CBase_GetEntityClass_CDynamicPropAlias_prop_dynamic_override { // src: server.dll:0x4382a0 base "CDynamicProp"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "prop_dynamic", "CDynamicProp", "CDynamicProp", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDynamicPropAlias_prop_dynamic_override() { // src: server.dll:0x4382a0 (695 B) "CDynamicPropAlias_prop_dynamic_override"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDynamicPropAlias_prop_dynamic_override;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDynamicPropAlias_prop_dynamic_override> s_info(
            "prop_dynamic_override", "CDynamicPropAlias_prop_dynamic_override", "CDynamicPropAlias_prop_dynamic_override", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDynamicPropAlias_prop_dynamic_override = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEntityBlocker;
struct CBase_GetEntityClass_CEntityBlocker { // src: server.dll:0x438810 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEntityBlocker() { // src: server.dll:0x438810 (695 B) "CEntityBlocker"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEntityBlocker;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEntityBlocker> s_info(
            "entity_blocker", "CEntityBlocker", "CEntityBlocker", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEntityBlocker = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEntityDissolve;
struct CBase_GetEntityClass_CEntityDissolve { // src: server.dll:0x438bb0 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEntityDissolve() { // src: server.dll:0x438bb0 (695 B) "CEntityDissolve"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEntityDissolve;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEntityDissolve> s_info(
            "env_entity_dissolver", "CEntityDissolve", "CEntityDissolve", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEntityDissolve = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEnvDOFController;
struct CBase_GetEntityClass_CEnvDOFController { // src: server.dll:0x438f60 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEnvDOFController() { // src: server.dll:0x438f60 (688 B) "CEnvDOFController"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEnvDOFController;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEnvDOFController> s_info(
            "env_dof_controller", "CEnvDOFController", "CEnvDOFController", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEnvDOFController = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEnvPlayerSurfaceTrigger;
struct CBase_GetEntityClass_CEnvPlayerSurfaceTrigger { // src: server.dll:0x439300 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEnvPlayerSurfaceTrigger() { // src: server.dll:0x439300 (688 B) "CEnvPlayerSurfaceTrigger"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEnvPlayerSurfaceTrigger;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEnvPlayerSurfaceTrigger> s_info(
            "env_player_surface_trigger", "CEnvPlayerSurfaceTrigger", "CEnvPlayerSurfaceTrigger", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEnvPlayerSurfaceTrigger = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CMessage;
struct CBase_GetEntityClass_CMessage { // src: server.dll:0x439f80 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CMessage() { // src: server.dll:0x439f80 (688 B) "CMessage"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CMessage;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CMessage> s_info(
            "env_message", "CMessage", "CMessage", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CMessage = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFilterMultiple;
struct CBase_GetEntityClass_CFilterMultiple { // src: server.dll:0x43a3b0 base "CBaseFilter"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "filter_base", "CBaseFilter", "CBaseFilter", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFilterMultiple() { // src: server.dll:0x43a3b0 (695 B) "CFilterMultiple"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFilterMultiple;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFilterMultiple> s_info(
            "filter_multi", "CFilterMultiple", "CFilterMultiple", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFilterMultiple = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFilterProximity;
struct CBase_GetEntityClass_CFilterProximity { // src: server.dll:0x43a670 base "CBaseFilter"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "filter_base", "CBaseFilter", "CBaseFilter", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFilterProximity() { // src: server.dll:0x43a670 (695 B) "CFilterProximity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFilterProximity;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFilterProximity> s_info(
            "filter_proximity", "CFilterProximity", "CFilterProximity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFilterProximity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFilterLOS;
struct CBase_GetEntityClass_CFilterLOS { // src: server.dll:0x43a930 base "CBaseFilter"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "filter_base", "CBaseFilter", "CBaseFilter", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFilterLOS() { // src: server.dll:0x43a930 (695 B) "CFilterLOS"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFilterLOS;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFilterLOS> s_info(
            "filter_los", "CFilterLOS", "CFilterLOS", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFilterLOS = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFilterClass;
struct CBase_GetEntityClass_CFilterClass { // src: server.dll:0x43ac00 base "CBaseFilter"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "filter_base", "CBaseFilter", "CBaseFilter", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFilterClass() { // src: server.dll:0x43ac00 (695 B) "CFilterClass"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFilterClass;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFilterClass> s_info(
            "filter_activator_class", "CFilterClass", "CFilterClass", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFilterClass = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEnvMicrophone;
struct CBase_GetEntityClass_CEnvMicrophone { // src: server.dll:0x43aef0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEnvMicrophone() { // src: server.dll:0x43aef0 (688 B) "CEnvMicrophone"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEnvMicrophone;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEnvMicrophone> s_info(
            "env_microphone", "CEnvMicrophone", "CEnvMicrophone", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEnvMicrophone = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFuncOccluder;
struct CBase_GetEntityClass_CFuncOccluder { // src: server.dll:0x43c620 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFuncOccluder() { // src: server.dll:0x43c620 (695 B) "CFuncOccluder"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFuncOccluder;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFuncOccluder> s_info(
            "func_occluder", "CFuncOccluder", "CFuncOccluder", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFuncOccluder = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFuncRotating;
struct CBase_GetEntityClass_CFuncRotating { // src: server.dll:0x43c9a0 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFuncRotating() { // src: server.dll:0x43c9a0 (695 B) "CFuncRotating"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFuncRotating;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFuncRotating> s_info(
            "func_rotating", "CFuncRotating", "CFuncRotating", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFuncRotating = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CInfoData;
struct CBase_GetEntityClass_CInfoData { // src: server.dll:0x43cff0 base "CServerOnlyEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CServerOnlyEntity", "CServerOnlyEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CInfoData() { // src: server.dll:0x43cff0 (688 B) "CInfoData"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CInfoData;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CInfoData> s_info(
            "info_data", "CInfoData", "CInfoData", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CInfoData = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CItemGenericTriggerHelper;
struct CBase_GetEntityClass_CItemGenericTriggerHelper { // src: server.dll:0x43edf0 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CItemGenericTriggerHelper() { // src: server.dll:0x43edf0 (695 B) "CItemGenericTriggerHelper"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CItemGenericTriggerHelper;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CItemGenericTriggerHelper> s_info(
            "item_generic_trigger_helper", "CItemGenericTriggerHelper", "CItemGenericTriggerHelper", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CItemGenericTriggerHelper = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CItemGeneric;
struct CBase_GetEntityClass_CItemGeneric { // src: server.dll:0x43f0b0 base "CItem"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CItem", "CItem", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CItemGeneric() { // src: server.dll:0x43f0b0 (688 B) "CItemGeneric"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CItemGeneric;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CItemGeneric> s_info(
            "item_generic", "CItemGeneric", "CItemGeneric", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CItemGeneric = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPhysExplosion;
struct CBase_GetEntityClass_CPhysExplosion { // src: server.dll:0x441a40 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPhysExplosion() { // src: server.dll:0x441a40 (688 B) "CPhysExplosion"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPhysExplosion;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPhysExplosion> s_info(
            "env_physexplosion", "CPhysExplosion", "CPhysExplosion", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPhysExplosion = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPhysImpact;
struct CBase_GetEntityClass_CPhysImpact { // src: server.dll:0x441d00 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPhysImpact() { // src: server.dll:0x441d00 (688 B) "CPhysImpact"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPhysImpact;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPhysImpact> s_info(
            "env_physimpact", "CPhysImpact", "CPhysImpact", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPhysImpact = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPlayerResource;
CEntityClass* GetEntityClass_CPlayerResource() { // src: server.dll:0x443d00 (560 B) "CPlayerResource"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPlayerResource;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "player_manager", "CPlayerResource", "CPlayerResource", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPlayerResource = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPointTemplate;
CEntityClass* GetEntityClass_CPointTemplate() { // src: server.dll:0x444460 (560 B) "CPointTemplate"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPointTemplate;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_template", "CPointTemplate", "CPointTemplate", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPointTemplate = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CInfoPlayerStart;
struct CBase_GetEntityClass_CInfoPlayerStart { // src: server.dll:0x445aa0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CInfoPlayerStart() { // src: server.dll:0x445aa0 (688 B) "CInfoPlayerStart"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CInfoPlayerStart;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CInfoPlayerStart> s_info(
            "info_player_start", "CInfoPlayerStart", "CInfoPlayerStart", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CInfoPlayerStart = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CSoundEnt;
struct CBase_GetEntityClass_CSoundEnt { // src: server.dll:0x446c10 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CSoundEnt() { // src: server.dll:0x446c10 (688 B) "CSoundEnt"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CSoundEnt;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CSoundEnt> s_info(
            "soundent", "CSoundEnt", "CSoundEnt", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CSoundEnt = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CSpotlightEnd;
struct CBase_GetEntityClass_CSpotlightEnd { // src: server.dll:0x4477c0 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CSpotlightEnd() { // src: server.dll:0x4477c0 (695 B) "CSpotlightEnd"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CSpotlightEnd;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CSpotlightEnd> s_info(
            "spotlight_end", "CSpotlightEnd", "CSpotlightEnd", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CSpotlightEnd = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTeam;
CEntityClass* GetEntityClass_CTeam() { // src: server.dll:0x447c10 (560 B) "CTeam"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTeam;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "team_manager", "CTeam", "CTeam", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTeam = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerSndSosOpvar;
struct CBase_GetEntityClass_CTriggerSndSosOpvar { // src: server.dll:0x448240 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerSndSosOpvar() { // src: server.dll:0x448240 (695 B) "CTriggerSndSosOpvar"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerSndSosOpvar;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerSndSosOpvar> s_info(
            "trigger_snd_sos_opvar", "CTriggerSndSosOpvar", "CTriggerSndSosOpvar", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerSndSosOpvar = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerCallback;
struct CBase_GetEntityClass_CTriggerCallback { // src: server.dll:0x448880 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerCallback() { // src: server.dll:0x448880 (695 B) "CTriggerCallback"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerCallback;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerCallback> s_info(
            "trigger_callback", "CTriggerCallback", "CTriggerCallback", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerCallback = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerLerpObject;
struct CBase_GetEntityClass_CTriggerLerpObject { // src: server.dll:0x448b50 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerLerpObject() { // src: server.dll:0x448b50 (695 B) "CTriggerLerpObject"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerLerpObject;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerLerpObject> s_info(
            "trigger_lerp_object", "CTriggerLerpObject", "CTriggerLerpObject", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerLerpObject = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CChangeLevel;
struct CBase_GetEntityClass_CChangeLevel { // src: server.dll:0x448e20 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CChangeLevel() { // src: server.dll:0x448e20 (695 B) "CChangeLevel"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CChangeLevel;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CChangeLevel> s_info(
            "trigger_changelevel", "CChangeLevel", "CChangeLevel", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CChangeLevel = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerTeleport;
struct CBase_GetEntityClass_CTriggerTeleport { // src: server.dll:0x4490f0 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerTeleport() { // src: server.dll:0x4490f0 (695 B) "CTriggerTeleport"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerTeleport;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerTeleport> s_info(
            "trigger_teleport", "CTriggerTeleport", "CTriggerTeleport", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerTeleport = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CInfoGameEventProxy;
struct CBase_GetEntityClass_CInfoGameEventProxy { // src: server.dll:0x793df0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CInfoGameEventProxy() { // src: server.dll:0x793df0 (688 B) "CInfoGameEventProxy"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CInfoGameEventProxy;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CInfoGameEventProxy> s_info(
            "info_game_event_proxy", "CInfoGameEventProxy", "CInfoGameEventProxy", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CInfoGameEventProxy = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDecal;
struct CBase_GetEntityClass_CDecal { // src: server.dll:0x7943a0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDecal() { // src: server.dll:0x7943a0 (688 B) "CDecal"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDecal;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDecal> s_info(
            "infodecal", "CDecal", "CDecal", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDecal = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CProjectedDecal;
struct CBase_GetEntityClass_CProjectedDecal { // src: server.dll:0x7955e0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CProjectedDecal() { // src: server.dll:0x7955e0 (688 B) "CProjectedDecal"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CProjectedDecal;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CProjectedDecal> s_info(
            "info_projecteddecal", "CProjectedDecal", "CProjectedDecal", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CProjectedDecal = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CWorld;
struct CBase_GetEntityClass_CWorld { // src: server.dll:0x7960e0 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CWorld() { // src: server.dll:0x7960e0 (695 B) "CWorld"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CWorld;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CWorld> s_info(
            "worldent", "CWorld", "CWorld", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CWorld = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CBaseFlexAlias_funCBaseFlex;
CEntityClass* GetEntityClass_CBaseFlexAlias_funCBaseFlex() { // src: server.dll:0x7e6ba0 (560 B) "CBaseFlexAlias_funCBaseFlex"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CBaseFlexAlias_funCBaseFlex;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "funCBaseFlex", "CBaseFlexAlias_funCBaseFlex", "CBaseFlexAlias_funCBaseFlex", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CBaseFlexAlias_funCBaseFlex = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFuncVehicleClip;
struct CBase_GetEntityClass_CFuncVehicleClip { // src: server.dll:0x7f6270 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFuncVehicleClip() { // src: server.dll:0x7f6270 (695 B) "CFuncVehicleClip"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFuncVehicleClip;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFuncVehicleClip> s_info(
            "func_vehicleclip", "CFuncVehicleClip", "CFuncVehicleClip", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFuncVehicleClip = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFuncIllusionary;
struct CBase_GetEntityClass_CFuncIllusionary { // src: server.dll:0x7f6ac0 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFuncIllusionary() { // src: server.dll:0x7f6ac0 (695 B) "CFuncIllusionary"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFuncIllusionary;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFuncIllusionary> s_info(
            "func_illusionary", "CFuncIllusionary", "CFuncIllusionary", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFuncIllusionary = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFuncVPhysicsClip;
struct CBase_GetEntityClass_CFuncVPhysicsClip { // src: server.dll:0x7f9a40 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFuncVPhysicsClip() { // src: server.dll:0x7f9a40 (695 B) "CFuncVPhysicsClip"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFuncVPhysicsClip;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFuncVPhysicsClip> s_info(
            "func_clip_vphysics", "CFuncVPhysicsClip", "CFuncVPhysicsClip", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFuncVPhysicsClip = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFuncInteractionLayerClip;
struct CBase_GetEntityClass_CFuncInteractionLayerClip { // src: server.dll:0x7fa5d0 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFuncInteractionLayerClip() { // src: server.dll:0x7fa5d0 (695 B) "CFuncInteractionLayerClip"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFuncInteractionLayerClip;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFuncInteractionLayerClip> s_info(
            "func_clip_interaction_layer", "CFuncInteractionLayerClip", "CFuncInteractionLayerClip", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFuncInteractionLayerClip = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPointClientCommand;
struct CBase_GetEntityClass_CPointClientCommand { // src: server.dll:0x7fd830 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPointClientCommand() { // src: server.dll:0x7fd830 (688 B) "CPointClientCommand"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPointClientCommand;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPointClientCommand> s_info(
            "point_clientcommand", "CPointClientCommand", "CPointClientCommand", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPointClientCommand = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPointServerCommand;
struct CBase_GetEntityClass_CPointServerCommand { // src: server.dll:0x7fdc40 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPointServerCommand() { // src: server.dll:0x7fdc40 (688 B) "CPointServerCommand"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPointServerCommand;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPointServerCommand> s_info(
            "point_servercommand", "CPointServerCommand", "CPointServerCommand", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPointServerCommand = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPointBroadcastClientCommand;
struct CBase_GetEntityClass_CPointBroadcastClientCommand { // src: server.dll:0x7fdfe0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPointBroadcastClientCommand() { // src: server.dll:0x7fdfe0 (688 B) "CPointBroadcastClientCommand"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPointBroadcastClientCommand;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPointBroadcastClientCommand> s_info(
            "point_broadcastclientcommand", "CPointBroadcastClientCommand", "CPointBroadcastClientCommand", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPointBroadcastClientCommand = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CColorCorrectionVolume;
struct CBase_GetEntityClass_CColorCorrectionVolume { // src: server.dll:0x808420 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CColorCorrectionVolume() { // src: server.dll:0x808420 (695 B) "CColorCorrectionVolume"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CColorCorrectionVolume;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CColorCorrectionVolume> s_info(
            "color_correction_volume", "CColorCorrectionVolume", "CColorCorrectionVolume", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CColorCorrectionVolume = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTargetChangeGravity;
struct CBase_GetEntityClass_CTargetChangeGravity { // src: server.dll:0x811040 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTargetChangeGravity() { // src: server.dll:0x811040 (688 B) "CTargetChangeGravity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTargetChangeGravity;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTargetChangeGravity> s_info(
            "target_changegravity", "CTargetChangeGravity", "CTargetChangeGravity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTargetChangeGravity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDynamicLight;
struct CBase_GetEntityClass_CDynamicLight { // src: server.dll:0x8172e0 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDynamicLight() { // src: server.dll:0x8172e0 (695 B) "CDynamicLight"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDynamicLight;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDynamicLight> s_info(
            "light_dynamic", "CDynamicLight", "CDynamicLight", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDynamicLight = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEnvEntityMaker;
struct CBase_GetEntityClass_CEnvEntityMaker { // src: server.dll:0x81d6a0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEnvEntityMaker() { // src: server.dll:0x81d6a0 (688 B) "CEnvEntityMaker"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEnvEntityMaker;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEnvEntityMaker> s_info(
            "env_entity_maker", "CEnvEntityMaker", "CEnvEntityMaker", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEnvEntityMaker = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEnvInstructorHint;
struct CBase_GetEntityClass_CEnvInstructorHint { // src: server.dll:0x81fe60 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEnvInstructorHint() { // src: server.dll:0x81fe60 (688 B) "CEnvInstructorHint"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEnvInstructorHint;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEnvInstructorHint> s_info(
            "env_instructor_hint", "CEnvInstructorHint", "CEnvInstructorHint", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEnvInstructorHint = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEnvInstructorVRHint;
struct CBase_GetEntityClass_CEnvInstructorVRHint { // src: server.dll:0x820120 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEnvInstructorVRHint() { // src: server.dll:0x820120 (688 B) "CEnvInstructorVRHint"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEnvInstructorVRHint;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEnvInstructorVRHint> s_info(
            "env_instructor_vr_hint", "CEnvInstructorVRHint", "CEnvInstructorVRHint", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEnvInstructorVRHint = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CInstructorEventEntity;
struct CBase_GetEntityClass_CInstructorEventEntity { // src: server.dll:0x8203e0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CInstructorEventEntity() { // src: server.dll:0x8203e0 (688 B) "CInstructorEventEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CInstructorEventEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CInstructorEventEntity> s_info(
            "point_instructor_event", "CInstructorEventEntity", "CInstructorEventEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CInstructorEventEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CInfoInstructorHintTarget;
struct CBase_GetEntityClass_CInfoInstructorHintTarget { // src: server.dll:0x822e40 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CInfoInstructorHintTarget() { // src: server.dll:0x822e40 (688 B) "CInfoInstructorHintTarget"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CInfoInstructorHintTarget;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CInfoInstructorHintTarget> s_info(
            "info_target_instructor_hint", "CInfoInstructorHintTarget", "CInfoInstructorHintTarget", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CInfoInstructorHintTarget = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEnvScreenOverlay;
struct CBase_GetEntityClass_CEnvScreenOverlay { // src: server.dll:0x827c40 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEnvScreenOverlay() { // src: server.dll:0x827c40 (688 B) "CEnvScreenOverlay"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEnvScreenOverlay;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEnvScreenOverlay> s_info(
            "env_screenoverlay", "CEnvScreenOverlay", "CEnvScreenOverlay", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEnvScreenOverlay = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEnvScreenEffect;
struct CBase_GetEntityClass_CEnvScreenEffect { // src: server.dll:0x828730 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEnvScreenEffect() { // src: server.dll:0x828730 (688 B) "CEnvScreenEffect"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEnvScreenEffect;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEnvScreenEffect> s_info(
            "env_screeneffect", "CEnvScreenEffect", "CEnvScreenEffect", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEnvScreenEffect = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTextureToggle;
struct CBase_GetEntityClass_CTextureToggle { // src: server.dll:0x828dc0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTextureToggle() { // src: server.dll:0x828dc0 (688 B) "CTextureToggle"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTextureToggle;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTextureToggle> s_info(
            "env_texturetoggle", "CTextureToggle", "CTextureToggle", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTextureToggle = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEnvZoom;
struct CBase_GetEntityClass_CEnvZoom { // src: server.dll:0x829940 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEnvZoom() { // src: server.dll:0x829940 (688 B) "CEnvZoom"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEnvZoom;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEnvZoom> s_info(
            "env_zoom", "CEnvZoom", "CEnvZoom", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEnvZoom = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CCredits;
struct CBase_GetEntityClass_CCredits { // src: server.dll:0x82efa0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CCredits() { // src: server.dll:0x82efa0 (688 B) "CCredits"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CCredits;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CCredits> s_info(
            "env_credits", "CCredits", "CCredits", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CCredits = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEnvShake;
struct CBase_GetEntityClass_CEnvShake { // src: server.dll:0x831530 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEnvShake() { // src: server.dll:0x831530 (688 B) "CEnvShake"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEnvShake;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEnvShake> s_info(
            "env_shake", "CEnvShake", "CEnvShake", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEnvShake = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEnvTilt;
struct CBase_GetEntityClass_CEnvTilt { // src: server.dll:0x833800 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEnvTilt() { // src: server.dll:0x833800 (688 B) "CEnvTilt"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEnvTilt;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEnvTilt> s_info(
            "env_tilt", "CEnvTilt", "CEnvTilt", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEnvTilt = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEnvSpark;
struct CBase_GetEntityClass_CEnvSpark { // src: server.dll:0x834740 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEnvSpark() { // src: server.dll:0x834740 (688 B) "CEnvSpark"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEnvSpark;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEnvSpark> s_info(
            "env_spark", "CEnvSpark", "CEnvSpark", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEnvSpark = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CShower;
struct CBase_GetEntityClass_CShower { // src: server.dll:0x835760 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CShower() { // src: server.dll:0x835760 (688 B) "CShower"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CShower;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CShower> s_info(
            "spark_shower", "CShower", "CShower", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CShower = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFilterName;
struct CBase_GetEntityClass_CFilterName { // src: server.dll:0x8380c0 base "CBaseFilter"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "filter_base", "CBaseFilter", "CBaseFilter", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFilterName() { // src: server.dll:0x8380c0 (695 B) "CFilterName"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFilterName;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFilterName> s_info(
            "filter_activator_name", "CFilterName", "CFilterName", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFilterName = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFilterModel;
struct CBase_GetEntityClass_CFilterModel { // src: server.dll:0x838410 base "CBaseFilter"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "filter_base", "CBaseFilter", "CBaseFilter", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFilterModel() { // src: server.dll:0x838410 (695 B) "CFilterModel"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFilterModel;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFilterModel> s_info(
            "filter_activator_model", "CFilterModel", "CFilterModel", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFilterModel = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFilterContext;
struct CBase_GetEntityClass_CFilterContext { // src: server.dll:0x838790 base "CBaseFilter"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "filter_base", "CBaseFilter", "CBaseFilter", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFilterContext() { // src: server.dll:0x838790 (695 B) "CFilterContext"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFilterContext;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFilterContext> s_info(
            "filter_activator_context", "CFilterContext", "CFilterContext", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFilterContext = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_FilterTeam;
struct CBase_GetEntityClass_FilterTeam { // src: server.dll:0x838b80 base "CBaseFilter"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "filter_base", "CBaseFilter", "CBaseFilter", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_FilterTeam() { // src: server.dll:0x838b80 (695 B) "FilterTeam"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_FilterTeam;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_FilterTeam> s_info(
            "filter_activator_team", "FilterTeam", "FilterTeam", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_FilterTeam = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFilterMassGreater;
struct CBase_GetEntityClass_CFilterMassGreater { // src: server.dll:0x838e80 base "CBaseFilter"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "filter_base", "CBaseFilter", "CBaseFilter", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFilterMassGreater() { // src: server.dll:0x838e80 (695 B) "CFilterMassGreater"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFilterMassGreater;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFilterMassGreater> s_info(
            "filter_activator_mass_greater", "CFilterMassGreater", "CFilterMassGreater", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFilterMassGreater = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_FilterDamageType;
struct CBase_GetEntityClass_FilterDamageType { // src: server.dll:0x839240 base "CBaseFilter"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "filter_base", "CBaseFilter", "CBaseFilter", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_FilterDamageType() { // src: server.dll:0x839240 (695 B) "FilterDamageType"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_FilterDamageType;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_FilterDamageType> s_info(
            "filter_damage_type", "FilterDamageType", "FilterDamageType", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_FilterDamageType = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_FilterHealth;
struct CBase_GetEntityClass_FilterHealth { // src: server.dll:0x839540 base "CBaseFilter"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "filter_base", "CBaseFilter", "CBaseFilter", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_FilterHealth() { // src: server.dll:0x839540 (695 B) "FilterHealth"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_FilterHealth;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_FilterHealth> s_info(
            "filter_health", "FilterHealth", "FilterHealth", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_FilterHealth = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFilterEnemy;
struct CBase_GetEntityClass_CFilterEnemy { // src: server.dll:0x839820 base "CBaseFilter"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "filter_base", "CBaseFilter", "CBaseFilter", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFilterEnemy() { // src: server.dll:0x839820 (695 B) "CFilterEnemy"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFilterEnemy;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFilterEnemy> s_info(
            "filter_enemy", "CFilterEnemy", "CFilterEnemy", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFilterEnemy = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CGenericFlexCyclerAlias_cycler;
CEntityClass* GetEntityClass_CGenericFlexCyclerAlias_cycler() { // src: server.dll:0x83cf70 (560 B) "CGenericFlexCyclerAlias_cycler"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CGenericFlexCyclerAlias_cycler;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "cycler", "CGenericFlexCyclerAlias_cycler", "CGenericFlexCyclerAlias_cycler", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CGenericFlexCyclerAlias_cycler = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFunc_LOD;
struct CBase_GetEntityClass_CFunc_LOD { // src: server.dll:0x844a30 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFunc_LOD() { // src: server.dll:0x844a30 (695 B) "CFunc_LOD"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFunc_LOD;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFunc_LOD> s_info(
            "func_lod", "CFunc_LOD", "CFunc_LOD", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFunc_LOD = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPointGamestatsCounter;
struct CBase_GetEntityClass_CPointGamestatsCounter { // src: server.dll:0x861fe0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPointGamestatsCounter() { // src: server.dll:0x861fe0 (688 B) "CPointGamestatsCounter"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPointGamestatsCounter;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPointGamestatsCounter> s_info(
            "point_gamestats_counter", "CPointGamestatsCounter", "CPointGamestatsCounter", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPointGamestatsCounter = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CInfoOverlayAccessor;
struct CBase_GetEntityClass_CInfoOverlayAccessor { // src: server.dll:0x86e4a0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CInfoOverlayAccessor() { // src: server.dll:0x86e4a0 (688 B) "CInfoOverlayAccessor"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CInfoOverlayAccessor;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CInfoOverlayAccessor> s_info(
            "info_overlay_accessor", "CInfoOverlayAccessor", "CInfoOverlayAccessor", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CInfoOverlayAccessor = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CInfoIntermission;
struct CBase_GetEntityClass_CInfoIntermission { // src: server.dll:0x86e830 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CInfoIntermission() { // src: server.dll:0x86e830 (688 B) "CInfoIntermission"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CInfoIntermission;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CInfoIntermission> s_info(
            "info_intermission", "CInfoIntermission", "CInfoIntermission", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CInfoIntermission = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CScriptItem;
struct CBase_GetEntityClass_CScriptItem { // src: server.dll:0x873fb0 base "CItem"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CItem", "CItem", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CScriptItem() { // src: server.dll:0x873fb0 (688 B) "CScriptItem"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CScriptItem;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CScriptItem> s_info(
            "scripted_item_drop", "CScriptItem", "CScriptItem", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CScriptItem = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CLightGlow;
struct CBase_GetEntityClass_CLightGlow { // src: server.dll:0x8748c0 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CLightGlow() { // src: server.dll:0x8748c0 (695 B) "CLightGlow"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CLightGlow;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CLightGlow> s_info(
            "env_lightglow", "CLightGlow", "CLightGlow", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CLightGlow = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPointEntityAlias_water_lod_control;
struct CBase_GetEntityClass_CPointEntityAlias_water_lod_control { // src: server.dll:0x875290 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPointEntityAlias_water_lod_control() { // src: server.dll:0x875290 (688 B) "CPointEntityAlias_water_lod_control"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPointEntityAlias_water_lod_control;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPointEntityAlias_water_lod_control> s_info(
            "water_lod_control", "CPointEntityAlias_water_lod_control", "CPointEntityAlias_water_lod_control", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPointEntityAlias_water_lod_control = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CLightSpotAlias_light_glspot;
struct CBase_GetEntityClass_CLightSpotAlias_light_glspot { // src: server.dll:0x876480 base "CLightSpot"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "light_spot_s1", "CLightSpot", "CLightSpot", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CLightSpotAlias_light_glspot() { // src: server.dll:0x876480 (695 B) "CLightSpotAlias_light_glspot"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CLightSpotAlias_light_glspot;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CLightSpotAlias_light_glspot> s_info(
            "light_glspot", "CLightSpotAlias_light_glspot", "CLightSpotAlias_light_glspot", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CLightSpotAlias_light_glspot = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CLogicActiveAutosave;
struct CBase_GetEntityClass_CLogicActiveAutosave { // src: server.dll:0x886ac0 base "CLogicAutosave"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "logic_autosave", "CLogicAutosave", "CLogicAutosave", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CLogicActiveAutosave() { // src: server.dll:0x886ac0 (695 B) "CLogicActiveAutosave"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CLogicActiveAutosave;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CLogicActiveAutosave> s_info(
            "logic_active_autosave", "CLogicActiveAutosave", "CLogicActiveAutosave", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CLogicActiveAutosave = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CMarkupVolumeTagged_Group;
struct CBase_GetEntityClass_CMarkupVolumeTagged_Group { // src: server.dll:0x88b170 base "CMarkupVolumeTagged"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "markup_volume_tagged", "CMarkupVolumeTagged", "CMarkupVolumeTagged", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CMarkupVolumeTagged_Group() { // src: server.dll:0x88b170 (695 B) "CMarkupVolumeTagged_Group"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CMarkupVolumeTagged_Group;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CMarkupVolumeTagged_Group> s_info(
            "markup_group", "CMarkupVolumeTagged_Group", "CMarkupVolumeTagged_Group", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CMarkupVolumeTagged_Group = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CMarkupVolumeTagged_Nav;
struct CBase_GetEntityClass_CMarkupVolumeTagged_Nav { // src: server.dll:0x88b440 base "CMarkupVolumeTagged"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "markup_volume_tagged", "CMarkupVolumeTagged", "CMarkupVolumeTagged", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CMarkupVolumeTagged_Nav() { // src: server.dll:0x88b440 (695 B) "CMarkupVolumeTagged_Nav"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CMarkupVolumeTagged_Nav;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CMarkupVolumeTagged_Nav> s_info(
            "func_nav_markup", "CMarkupVolumeTagged_Nav", "CMarkupVolumeTagged_Nav", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CMarkupVolumeTagged_Nav = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CMarkupVolumeTagged_NavL4D;
struct CBase_GetEntityClass_CMarkupVolumeTagged_NavL4D { // src: server.dll:0x88b710 base "CMarkupVolumeTagged"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "markup_volume_tagged", "CMarkupVolumeTagged", "CMarkupVolumeTagged", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CMarkupVolumeTagged_NavL4D() { // src: server.dll:0x88b710 (695 B) "CMarkupVolumeTagged_NavL4D"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CMarkupVolumeTagged_NavL4D;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CMarkupVolumeTagged_NavL4D> s_info(
            "func_l4d_nav_markup", "CMarkupVolumeTagged_NavL4D", "CMarkupVolumeTagged_NavL4D", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CMarkupVolumeTagged_NavL4D = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CMarkupVolumeTagged_NavHLVR;
struct CBase_GetEntityClass_CMarkupVolumeTagged_NavHLVR { // src: server.dll:0x88b9e0 base "CMarkupVolumeTagged"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "markup_volume_tagged", "CMarkupVolumeTagged", "CMarkupVolumeTagged", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CMarkupVolumeTagged_NavHLVR() { // src: server.dll:0x88b9e0 (695 B) "CMarkupVolumeTagged_NavHLVR"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CMarkupVolumeTagged_NavHLVR;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CMarkupVolumeTagged_NavHLVR> s_info(
            "func_hlvr_nav_markup", "CMarkupVolumeTagged_NavHLVR", "CMarkupVolumeTagged_NavHLVR", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CMarkupVolumeTagged_NavHLVR = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CMessageEntity;
struct CBase_GetEntityClass_CMessageEntity { // src: server.dll:0x890150 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CMessageEntity() { // src: server.dll:0x890150 (688 B) "CMessageEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CMessageEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CMessageEntity> s_info(
            "point_message", "CMessageEntity", "CMessageEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CMessageEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerBrush;
struct CBase_GetEntityClass_CTriggerBrush { // src: server.dll:0x895cf0 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerBrush() { // src: server.dll:0x895cf0 (695 B) "CTriggerBrush"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerBrush;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerBrush> s_info(
            "trigger_brush", "CTriggerBrush", "CTriggerBrush", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerBrush = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CBaseMoveBehavior;
struct CBase_GetEntityClass_CBaseMoveBehavior { // src: server.dll:0x898130 base "CPathKeyFrame"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "keyframe_track", "CPathKeyFrame", "CPathKeyFrame", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CBaseMoveBehavior() { // src: server.dll:0x898130 (695 B) "CBaseMoveBehavior"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CBaseMoveBehavior;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CBaseMoveBehavior> s_info(
            "move_keyframed", "CBaseMoveBehavior", "CBaseMoveBehavior", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CBaseMoveBehavior = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CKeepUpright;
struct CBase_GetEntityClass_CKeepUpright { // src: server.dll:0x8a1020 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CKeepUpright() { // src: server.dll:0x8a1020 (688 B) "CKeepUpright"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CKeepUpright;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CKeepUpright> s_info(
            "phys_keepupright", "CKeepUpright", "CKeepUpright", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CKeepUpright = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPhysHingeAlias_phys_hinge_local;
CEntityClass* GetEntityClass_CPhysHingeAlias_phys_hinge_local() { // src: server.dll:0x8a6dd0 (560 B) "CPhysHingeAlias_phys_hinge_local"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPhysHingeAlias_phys_hinge_local;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "phys_hinge_local", "CPhysHingeAlias_phys_hinge_local", "CPhysHingeAlias_phys_hinge_local", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPhysHingeAlias_phys_hinge_local = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPhysBallSocket;
struct CBase_GetEntityClass_CPhysBallSocket { // src: server.dll:0x8a8390 base "CPhysConstraint"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPhysConstraint", "CPhysConstraint", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPhysBallSocket() { // src: server.dll:0x8a8390 (688 B) "CPhysBallSocket"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPhysBallSocket;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPhysBallSocket> s_info(
            "phys_ballsocket", "CPhysBallSocket", "CPhysBallSocket", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPhysBallSocket = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPhysSlideConstraint;
struct CBase_GetEntityClass_CPhysSlideConstraint { // src: server.dll:0x8a89c0 base "CPhysConstraint"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPhysConstraint", "CPhysConstraint", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPhysSlideConstraint() { // src: server.dll:0x8a89c0 (688 B) "CPhysSlideConstraint"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPhysSlideConstraint;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPhysSlideConstraint> s_info(
            "phys_slideconstraint", "CPhysSlideConstraint", "CPhysSlideConstraint", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPhysSlideConstraint = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPhysFixed;
struct CBase_GetEntityClass_CPhysFixed { // src: server.dll:0x8aa440 base "CPhysConstraint"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPhysConstraint", "CPhysConstraint", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPhysFixed() { // src: server.dll:0x8aa440 (688 B) "CPhysFixed"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPhysFixed;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPhysFixed> s_info(
            "phys_constraint", "CPhysFixed", "CPhysFixed", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPhysFixed = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPhysPulley;
struct CBase_GetEntityClass_CPhysPulley { // src: server.dll:0x8ab1b0 base "CPhysConstraint"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPhysConstraint", "CPhysConstraint", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPhysPulley() { // src: server.dll:0x8ab1b0 (688 B) "CPhysPulley"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPhysPulley;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPhysPulley> s_info(
            "phys_pulleyconstraint", "CPhysPulley", "CPhysPulley", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPhysPulley = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPhysLength;
struct CBase_GetEntityClass_CPhysLength { // src: server.dll:0x8ab720 base "CPhysConstraint"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPhysConstraint", "CPhysConstraint", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPhysLength() { // src: server.dll:0x8ab720 (688 B) "CPhysLength"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPhysLength;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPhysLength> s_info(
            "phys_lengthconstraint", "CPhysLength", "CPhysLength", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPhysLength = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CRagdollConstraint;
struct CBase_GetEntityClass_CRagdollConstraint { // src: server.dll:0x8abc40 base "CPhysConstraint"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPhysConstraint", "CPhysConstraint", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CRagdollConstraint() { // src: server.dll:0x8abc40 (688 B) "CRagdollConstraint"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CRagdollConstraint;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CRagdollConstraint> s_info(
            "phys_ragdollconstraint", "CRagdollConstraint", "CRagdollConstraint", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CRagdollConstraint = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CGenericConstraint;
struct CBase_GetEntityClass_CGenericConstraint { // src: server.dll:0x8ac670 base "CPhysConstraint"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPhysConstraint", "CPhysConstraint", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CGenericConstraint() { // src: server.dll:0x8ac670 (688 B) "CGenericConstraint"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CGenericConstraint;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CGenericConstraint> s_info(
            "phys_genericconstraint", "CGenericConstraint", "CGenericConstraint", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CGenericConstraint = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CRagdollPropAlias_physics_prop_ragdoll;
struct CBase_GetEntityClass_CRagdollPropAlias_physics_prop_ragdoll { // src: server.dll:0x8bd360 base "CRagdollProp"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "prop_ragdoll", "CRagdollProp", "CRagdollProp", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CRagdollPropAlias_physics_prop_ragdoll() { // src: server.dll:0x8bd360 (695 B) "CRagdollPropAlias_physics_prop_ragdoll"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CRagdollPropAlias_physics_prop_ragdoll;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CRagdollPropAlias_physics_prop_ragdoll> s_info(
            "physics_prop_ragdoll", "CRagdollPropAlias_physics_prop_ragdoll", "CRagdollPropAlias_physics_prop_ragdoll", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CRagdollPropAlias_physics_prop_ragdoll = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CRagdollPropAttached;
struct CBase_GetEntityClass_CRagdollPropAttached { // src: server.dll:0x8c40b0 base "CRagdollProp"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "prop_ragdoll", "CRagdollProp", "CRagdollProp", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CRagdollPropAttached() { // src: server.dll:0x8c40b0 (695 B) "CRagdollPropAttached"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CRagdollPropAttached;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CRagdollPropAttached> s_info(
            "prop_ragdoll_attached", "CRagdollPropAttached", "CRagdollPropAttached", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CRagdollPropAttached = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CSimplePhysicsBrush;
struct CBase_GetEntityClass_CSimplePhysicsBrush { // src: server.dll:0x8d4110 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CSimplePhysicsBrush() { // src: server.dll:0x8d4110 (695 B) "CSimplePhysicsBrush"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CSimplePhysicsBrush;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CSimplePhysicsBrush> s_info(
            "simple_physics_brush", "CSimplePhysicsBrush", "CSimplePhysicsBrush", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CSimplePhysicsBrush = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CSimplePhysicsProp;
struct CBase_GetEntityClass_CSimplePhysicsProp { // src: server.dll:0x8d4570 base "CBaseProp"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CBaseProp", "CBaseProp", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CSimplePhysicsProp() { // src: server.dll:0x8d4570 (688 B) "CSimplePhysicsProp"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CSimplePhysicsProp;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CSimplePhysicsProp> s_info(
            "simple_physics_prop", "CSimplePhysicsProp", "CSimplePhysicsProp", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CSimplePhysicsProp = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPointPush;
struct CBase_GetEntityClass_CPointPush { // src: server.dll:0x8d6bf0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPointPush() { // src: server.dll:0x8d6bf0 (688 B) "CPointPush"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPointPush;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPointPush> s_info(
            "point_push", "CPointPush", "CPointPush", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPointPush = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CSprayCan;
struct CBase_GetEntityClass_CSprayCan { // src: server.dll:0x8ebc50 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CSprayCan() { // src: server.dll:0x8ebc50 (688 B) "CSprayCan"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CSprayCan;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CSprayCan> s_info(
            "spraycan", "CSprayCan", "CSprayCan", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CSprayCan = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CStripWeapons;
struct CBase_GetEntityClass_CStripWeapons { // src: server.dll:0x8f0b70 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CStripWeapons() { // src: server.dll:0x8f0b70 (688 B) "CStripWeapons"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CStripWeapons;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CStripWeapons> s_info(
            "player_weaponstrip", "CStripWeapons", "CStripWeapons", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CStripWeapons = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CMovementSpeedMod;
struct CBase_GetEntityClass_CMovementSpeedMod { // src: server.dll:0x8f1730 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CMovementSpeedMod() { // src: server.dll:0x8f1730 (688 B) "CMovementSpeedMod"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CMovementSpeedMod;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CMovementSpeedMod> s_info(
            "player_speedmod", "CMovementSpeedMod", "CMovementSpeedMod", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CMovementSpeedMod = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPointHMDAnchorOverride;
struct CBase_GetEntityClass_CPointHMDAnchorOverride { // src: server.dll:0x8fec80 base "CPointHMDAnchor"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "point_hmd_anchor", "CPointHMDAnchor", "CPointHMDAnchor", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPointHMDAnchorOverride() { // src: server.dll:0x8fec80 (695 B) "CPointHMDAnchorOverride"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPointHMDAnchorOverride;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPointHMDAnchorOverride> s_info(
            "point_vr_anchor_override", "CPointHMDAnchorOverride", "CPointHMDAnchorOverride", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPointHMDAnchorOverride = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPropHMDAvatar;
struct CBase_GetEntityClass_CPropHMDAvatar { // src: server.dll:0x90a920 base "CPropVRTrackedObject"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "prop_vr_tracked_object", "CPropVRTrackedObject", "CPropVRTrackedObject", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPropHMDAvatar() { // src: server.dll:0x90a920 (695 B) "CPropHMDAvatar"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPropHMDAvatar;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPropHMDAvatar> s_info(
            "prop_hmd_avatar", "CPropHMDAvatar", "CPropHMDAvatar", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPropHMDAvatar = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPropVRHand;
struct CBase_GetEntityClass_CPropVRHand { // src: server.dll:0x90acb0 base "CPropVRTrackedObject"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "prop_vr_tracked_object", "CPropVRTrackedObject", "CPropVRTrackedObject", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPropVRHand() { // src: server.dll:0x90acb0 (695 B) "CPropVRHand"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPropVRHand;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPropVRHand> s_info(
            "prop_vr_hand", "CPropVRHand", "CPropVRHand", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPropVRHand = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPointAngularVelocitySensor;
struct CBase_GetEntityClass_CPointAngularVelocitySensor { // src: server.dll:0x911b50 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPointAngularVelocitySensor() { // src: server.dll:0x911b50 (688 B) "CPointAngularVelocitySensor"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPointAngularVelocitySensor;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPointAngularVelocitySensor> s_info(
            "point_angularvelocitysensor", "CPointAngularVelocitySensor", "CPointAngularVelocitySensor", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPointAngularVelocitySensor = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPointVelocitySensor;
struct CBase_GetEntityClass_CPointVelocitySensor { // src: server.dll:0x913a50 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPointVelocitySensor() { // src: server.dll:0x913a50 (688 B) "CPointVelocitySensor"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPointVelocitySensor;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPointVelocitySensor> s_info(
            "point_velocitysensor", "CPointVelocitySensor", "CPointVelocitySensor", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPointVelocitySensor = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_COrnamentProp;
struct CBase_GetEntityClass_COrnamentProp { // src: server.dll:0x922570 base "CDynamicProp"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "prop_dynamic", "CDynamicProp", "CDynamicProp", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_COrnamentProp() { // src: server.dll:0x922570 (695 B) "COrnamentProp"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_COrnamentProp;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_COrnamentProp> s_info(
            "prop_dynamic_ornament", "COrnamentProp", "COrnamentProp", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_COrnamentProp = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPhysicsPropAlias_physics_prop;
struct CBase_GetEntityClass_CPhysicsPropAlias_physics_prop { // src: server.dll:0x922c10 base "CPhysicsProp"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "prop_physics", "CPhysicsProp", "Physics Prop", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPhysicsPropAlias_physics_prop() { // src: server.dll:0x922c10 (702 B) "CPhysicsPropAlias_physics_prop"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPhysicsPropAlias_physics_prop;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPhysicsPropAlias_physics_prop> s_info(
            "physics_prop", "CPhysicsPropAlias_physics_prop", "CPhysicsPropAlias_physics_prop", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPhysicsPropAlias_physics_prop = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPhysicsPropOverride;
struct CBase_GetEntityClass_CPhysicsPropOverride { // src: server.dll:0x922ee0 base "CPhysicsProp"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "prop_physics", "CPhysicsProp", "Physics Prop", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPhysicsPropOverride() { // src: server.dll:0x922ee0 (702 B) "CPhysicsPropOverride"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPhysicsPropOverride;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPhysicsPropOverride> s_info(
            "prop_physics_override", "CPhysicsPropOverride", "CPhysicsPropOverride", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPhysicsPropOverride = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPhysicsPropRespawnable;
struct CBase_GetEntityClass_CPhysicsPropRespawnable { // src: server.dll:0x9299b0 base "CPhysicsProp"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "prop_physics", "CPhysicsProp", "Physics Prop", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPhysicsPropRespawnable() { // src: server.dll:0x9299b0 (702 B) "CPhysicsPropRespawnable"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPhysicsPropRespawnable;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPhysicsPropRespawnable> s_info(
            "prop_physics_respawnable", "CPhysicsPropRespawnable", "CPhysicsPropRespawnable", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPhysicsPropRespawnable = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CRopeKeyframeAlias_move_rope;
CEntityClass* GetEntityClass_CRopeKeyframeAlias_move_rope() { // src: server.dll:0x92ff80 (560 B) "CRopeKeyframeAlias_move_rope"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CRopeKeyframeAlias_move_rope;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "move_rope", "CRopeKeyframeAlias_move_rope", "CRopeKeyframeAlias_move_rope", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CRopeKeyframeAlias_move_rope = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CSceneEntityAlias_logic_choreographed_scene;
CEntityClass* GetEntityClass_CSceneEntityAlias_logic_choreographed_scene() { // src: server.dll:0x936fe0 (560 B) "CSceneEntityAlias_logic_choreographed_scene"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CSceneEntityAlias_logic_choreographed_scene;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "logic_choreographed_scene", "CSceneEntityAlias_logic_choreographed_scene", "CSceneEntityAlias_logic_choreographed_scene", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CSceneEntityAlias_logic_choreographed_scene = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CAISound;
struct CBase_GetEntityClass_CAISound { // src: server.dll:0x955ba0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CAISound() { // src: server.dll:0x955ba0 (688 B) "CAISound"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CAISound;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CAISound> s_info(
            "ai_sound", "CAISound", "CAISound", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CAISound = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CSoundEventEntityAlias_snd_event_point;
struct CBase_GetEntityClass_CSoundEventEntityAlias_snd_event_point { // src: server.dll:0x95a2d0 base "CSoundEventEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "point_soundevent", "CSoundEventEntity", "CSoundEventEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CSoundEventEntityAlias_snd_event_point() { // src: server.dll:0x95a2d0 (695 B) "CSoundEventEntityAlias_snd_event_point"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CSoundEventEntityAlias_snd_event_point;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CSoundEventEntityAlias_snd_event_point> s_info(
            "snd_event_point", "CSoundEventEntityAlias_snd_event_point", "CSoundEventEntityAlias_snd_event_point", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CSoundEventEntityAlias_snd_event_point = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CSoundEventAABBEntity;
struct CBase_GetEntityClass_CSoundEventAABBEntity { // src: server.dll:0x95c280 base "CSoundEventEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "point_soundevent", "CSoundEventEntity", "CSoundEventEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CSoundEventAABBEntity() { // src: server.dll:0x95c280 (695 B) "CSoundEventAABBEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CSoundEventAABBEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CSoundEventAABBEntity> s_info(
            "snd_event_alignedbox", "CSoundEventAABBEntity", "CSoundEventAABBEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CSoundEventAABBEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEnvSoundscapeProxyAlias_snd_soundscape_proxy;
struct CBase_GetEntityClass_CEnvSoundscapeProxyAlias_snd_soundscape_proxy { // src: server.dll:0x95d080 base "CEnvSoundscapeProxy"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "env_soundscape_proxy", "CEnvSoundscapeProxy", "CEnvSoundscapeProxy", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEnvSoundscapeProxyAlias_snd_soundscape_proxy() { // src: server.dll:0x95d080 (695 B) "CEnvSoundscapeProxyAlias_snd_soundscape_proxy"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEnvSoundscapeProxyAlias_snd_soundscape_proxy;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEnvSoundscapeProxyAlias_snd_soundscape_proxy> s_info(
            "snd_soundscape_proxy", "CEnvSoundscapeProxyAlias_snd_soundscape_proxy", "CEnvSoundscapeProxyAlias_snd_soundscape_proxy", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEnvSoundscapeProxyAlias_snd_soundscape_proxy = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEnvSoundscapeAlias_snd_soundscape;
CEntityClass* GetEntityClass_CEnvSoundscapeAlias_snd_soundscape() { // src: server.dll:0x95d720 (560 B) "CEnvSoundscapeAlias_snd_soundscape"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEnvSoundscapeAlias_snd_soundscape;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "snd_soundscape", "CEnvSoundscapeAlias_snd_soundscape", "CEnvSoundscapeAlias_snd_soundscape", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEnvSoundscapeAlias_snd_soundscape = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable;
struct CBase_GetEntityClass_CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable { // src: server.dll:0x95ed00 base "CEnvSoundscapeTriggerable"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "env_soundscape_triggerable", "CEnvSoundscapeTriggerable", "CEnvSoundscapeTriggerable", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable() { // src: server.dll:0x95ed00 (695 B) "CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable> s_info(
            "snd_soundscape_triggerable", "CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable", "CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerSoundscape;
struct CBase_GetEntityClass_CTriggerSoundscape { // src: server.dll:0x95f370 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerSoundscape() { // src: server.dll:0x95f370 (695 B) "CTriggerSoundscape"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerSoundscape;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerSoundscape> s_info(
            "trigger_soundscape", "CTriggerSoundscape", "CTriggerSoundscape", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerSoundscape = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CSpriteAlias_env_glow;
CEntityClass* GetEntityClass_CSpriteAlias_env_glow() { // src: server.dll:0x965b50 (560 B) "CSpriteAlias_env_glow"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CSpriteAlias_env_glow;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_glow", "CSpriteAlias_env_glow", "CSpriteAlias_env_glow", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CSpriteAlias_env_glow = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CBaseDMStart;
struct CBase_GetEntityClass_CBaseDMStart { // src: server.dll:0x968ac0 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CBaseDMStart() { // src: server.dll:0x968ac0 (688 B) "CBaseDMStart"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CBaseDMStart;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CBaseDMStart> s_info(
            "info_player_deathmatch", "CBaseDMStart", "CBaseDMStart", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CBaseDMStart = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CInfoLandmark;
struct CBase_GetEntityClass_CInfoLandmark { // src: server.dll:0x968d90 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CInfoLandmark() { // src: server.dll:0x968d90 (688 B) "CInfoLandmark"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CInfoLandmark;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CInfoLandmark> s_info(
            "info_landmark", "CInfoLandmark", "CInfoLandmark", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CInfoLandmark = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerRemove;
struct CBase_GetEntityClass_CTriggerRemove { // src: server.dll:0x970710 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerRemove() { // src: server.dll:0x970710 (695 B) "CTriggerRemove"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerRemove;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerRemove> s_info(
            "trigger_remove", "CTriggerRemove", "CTriggerRemove", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerRemove = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CScriptTriggerOnce;
struct CBase_GetEntityClass_CScriptTriggerOnce { // src: server.dll:0x974320 base "CTriggerOnce"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger_once", "CTriggerOnce", "CTriggerOnce", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CScriptTriggerOnce() { // src: server.dll:0x974320 (695 B) "CScriptTriggerOnce"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CScriptTriggerOnce;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CScriptTriggerOnce> s_info(
            "script_trigger_once", "CScriptTriggerOnce", "CScriptTriggerOnce", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CScriptTriggerOnce = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerLook;
struct CBase_GetEntityClass_CTriggerLook { // src: server.dll:0x9746c0 base "CTriggerOnce"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger_once", "CTriggerOnce", "CTriggerOnce", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerLook() { // src: server.dll:0x9746c0 (695 B) "CTriggerLook"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerLook;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerLook> s_info(
            "trigger_look", "CTriggerLook", "CTriggerLook", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerLook = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerVolume;
struct CBase_GetEntityClass_CTriggerVolume { // src: server.dll:0x9761b0 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerVolume() { // src: server.dll:0x9761b0 (695 B) "CTriggerVolume"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerVolume;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerVolume> s_info(
            "trigger_transition", "CTriggerVolume", "CTriggerVolume", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerVolume = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CInfoTeleportDestination;
struct CBase_GetEntityClass_CInfoTeleportDestination { // src: server.dll:0x97bf00 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CInfoTeleportDestination() { // src: server.dll:0x97bf00 (688 B) "CInfoTeleportDestination"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CInfoTeleportDestination;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CInfoTeleportDestination> s_info(
            "info_teleport_destination", "CInfoTeleportDestination", "CInfoTeleportDestination", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CInfoTeleportDestination = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerToggleSave;
struct CBase_GetEntityClass_CTriggerToggleSave { // src: server.dll:0x97c1c0 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerToggleSave() { // src: server.dll:0x97c1c0 (695 B) "CTriggerToggleSave"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerToggleSave;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerToggleSave> s_info(
            "trigger_togglesave", "CTriggerToggleSave", "CTriggerToggleSave", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerToggleSave = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerSave;
struct CBase_GetEntityClass_CTriggerSave { // src: server.dll:0x97c570 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerSave() { // src: server.dll:0x97c570 (695 B) "CTriggerSave"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerSave;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerSave> s_info(
            "trigger_autosave", "CTriggerSave", "CTriggerSave", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerSave = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerGravity;
struct CBase_GetEntityClass_CTriggerGravity { // src: server.dll:0x97cbf0 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerGravity() { // src: server.dll:0x97cbf0 (695 B) "CTriggerGravity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerGravity;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerGravity> s_info(
            "trigger_gravity", "CTriggerGravity", "CTriggerGravity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerGravity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerProximity;
struct CBase_GetEntityClass_CTriggerProximity { // src: server.dll:0x980050 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerProximity() { // src: server.dll:0x980050 (695 B) "CTriggerProximity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerProximity;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerProximity> s_info(
            "trigger_proximity", "CTriggerProximity", "CTriggerProximity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerProximity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CLogicProximity;
struct CBase_GetEntityClass_CLogicProximity { // src: server.dll:0x980680 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CLogicProximity() { // src: server.dll:0x980680 (688 B) "CLogicProximity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CLogicProximity;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CLogicProximity> s_info(
            "logic_proximity", "CLogicProximity", "CLogicProximity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CLogicProximity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerPlayerMovement;
struct CBase_GetEntityClass_CTriggerPlayerMovement { // src: server.dll:0x9818c0 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerPlayerMovement() { // src: server.dll:0x9818c0 (695 B) "CTriggerPlayerMovement"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerPlayerMovement;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerPlayerMovement> s_info(
            "trigger_playermovement", "CTriggerPlayerMovement", "CTriggerPlayerMovement", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerPlayerMovement = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CServerRagdollTrigger;
struct CBase_GetEntityClass_CServerRagdollTrigger { // src: server.dll:0x981e10 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CServerRagdollTrigger() { // src: server.dll:0x981e10 (695 B) "CServerRagdollTrigger"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CServerRagdollTrigger;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CServerRagdollTrigger> s_info(
            "trigger_serverragdoll", "CServerRagdollTrigger", "CServerRagdollTrigger", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CServerRagdollTrigger = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerActiveWeaponDetect;
struct CBase_GetEntityClass_CTriggerActiveWeaponDetect { // src: server.dll:0x982440 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerActiveWeaponDetect() { // src: server.dll:0x982440 (695 B) "CTriggerActiveWeaponDetect"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerActiveWeaponDetect;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerActiveWeaponDetect> s_info(
            "trigger_active_weapon_detect", "CTriggerActiveWeaponDetect", "CTriggerActiveWeaponDetect", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerActiveWeaponDetect = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerPhysics;
struct CBase_GetEntityClass_CTriggerPhysics { // src: server.dll:0x982f90 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerPhysics() { // src: server.dll:0x982f90 (695 B) "CTriggerPhysics"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerPhysics;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerPhysics> s_info(
            "trigger_physics", "CTriggerPhysics", "CTriggerPhysics", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerPhysics = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerDetectBulletFire;
struct CBase_GetEntityClass_CTriggerDetectBulletFire { // src: server.dll:0x986630 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerDetectBulletFire() { // src: server.dll:0x986630 (695 B) "CTriggerDetectBulletFire"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerDetectBulletFire;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerDetectBulletFire> s_info(
            "trigger_detect_bullet_fire", "CTriggerDetectBulletFire", "CTriggerDetectBulletFire", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerDetectBulletFire = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CTriggerDetectExplosion;
struct CBase_GetEntityClass_CTriggerDetectExplosion { // src: server.dll:0x986a30 base "CBaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "trigger", "CBaseTrigger", "CBaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CTriggerDetectExplosion() { // src: server.dll:0x986a30 (695 B) "CTriggerDetectExplosion"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CTriggerDetectExplosion;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CTriggerDetectExplosion> s_info(
            "trigger_detect_explosion", "CTriggerDetectExplosion", "CTriggerDetectExplosion", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CTriggerDetectExplosion = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CVRHandModelOverride;
struct CBase_GetEntityClass_CVRHandModelOverride { // src: server.dll:0x98cfb0 base "CBaseVRHandAttachment"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "base_vr_hand_attachment", "CBaseVRHandAttachment", "CBaseVRHandAttachment", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CVRHandModelOverride() { // src: server.dll:0x98cfb0 (695 B) "CVRHandModelOverride"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CVRHandModelOverride;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CVRHandModelOverride> s_info(
            "vr_hand_model_override", "CVRHandModelOverride", "CVRHandModelOverride", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CVRHandModelOverride = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CBaseAttributableItem;
struct CBase_GetEntityClass_CBaseAttributableItem { // src: server.dll:0x9da8f0 base "CEconEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CEconEntity", "CEconEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CBaseAttributableItem() { // src: server.dll:0x9da8f0 (681 B) "CBaseAttributableItem"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CBaseAttributableItem;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CBaseAttributableItem> s_info(
            nullptr, "CBaseAttributableItem", "CBaseAttributableItem", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CBaseAttributableItem = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CFuncNavObstruction;
struct CBase_GetEntityClass_CFuncNavObstruction { // src: server.dll:0xa021f0 base "CBaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "CBaseModelEntity", "CBaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CFuncNavObstruction() { // src: server.dll:0xa021f0 (695 B) "CFuncNavObstruction"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CFuncNavObstruction;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CFuncNavObstruction> s_info(
            "func_nav_avoidance_obstacle", "CFuncNavObstruction", "CFuncNavObstruction", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CFuncNavObstruction = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CInfoSpawnGroupLandmark;
struct CBase_GetEntityClass_CInfoSpawnGroupLandmark { // src: server.dll:0xa6a820 base "CPointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CPointEntity", "CPointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CInfoSpawnGroupLandmark() { // src: server.dll:0xa6a820 (688 B) "CInfoSpawnGroupLandmark"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CInfoSpawnGroupLandmark;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CInfoSpawnGroupLandmark> s_info(
            "info_spawngroup_landmark", "CInfoSpawnGroupLandmark", "CInfoSpawnGroupLandmark", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CInfoSpawnGroupLandmark = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDevtestHierarchy;
struct CBase_GetEntityClass_CDevtestHierarchy { // src: server.dll:0xa6e680 base "CDynamicProp"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "prop_dynamic", "CDynamicProp", "CDynamicProp", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDevtestHierarchy() { // src: server.dll:0xa6e680 (695 B) "CDevtestHierarchy"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDevtestHierarchy;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDevtestHierarchy> s_info(
            "devtest_hierarchy", "CDevtestHierarchy", "CDevtestHierarchy", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDevtestHierarchy = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDevtestHierarchyChild;
struct CBase_GetEntityClass_CDevtestHierarchyChild { // src: server.dll:0xa6f2c0 base "CDynamicProp"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "prop_dynamic", "CDynamicProp", "CDynamicProp", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDevtestHierarchyChild() { // src: server.dll:0xa6f2c0 (695 B) "CDevtestHierarchyChild"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDevtestHierarchyChild;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDevtestHierarchyChild> s_info(
            "devtest_hierarchy_child", "CDevtestHierarchyChild", "CDevtestHierarchyChild", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDevtestHierarchyChild = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}

} // namespace ServerEntityClassInit
