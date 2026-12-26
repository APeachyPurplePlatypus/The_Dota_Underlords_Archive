// src: str `C:\buildworker\dac_rel_win64\build\src\game\client\hud.cpp` (line 0x14c, `GetHud`,
//      `GetHud called with NULL g_pHudGameSystem!`) and `CHudWeaponSelection` ConCommand handlers
//      in client.dll (`0x8ae600`..`0x8af5f0`, `0x8b14e0` — 18 functions, 88 .pdata rows).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /fp:fast /d2OptimizeMagicStatics- /Iwork/include`).

#include <stdint.h>
#include "source2/client_command_args.h"
#include "source2/tier1/convar.h"
#include "source2/tier1/utlmap.h"

namespace ClientHudWeaponSelection {

struct HudGlobalVars_t {
    float curtime; // +0x00 (CGlobalVarsBase::curtime)
};

// Base CHudElement (sizeof 0x50, matches client_hud_element.h; slots +0xc8..+0x180 from client.dll:0x8ae600..0x8af5f0)
class CHudElementBase {
public:
    virtual ~CHudElementBase() = 0;
    virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0;
    virtual void Slot07() = 0; virtual void Slot08() = 0; virtual void Slot09() = 0;
    virtual void Slot0a() = 0; virtual void Slot0b() = 0; virtual void Slot0c() = 0;
    virtual void Slot0d() = 0; virtual void Slot0e() = 0; virtual void Slot0f() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0;
    virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0;
    virtual void UserCmd_LastWeapon() = 0;                                             // +0xc8
    virtual void CycleToNextWeapon() = 0;                                              // +0xd0
    virtual void CycleToPrevWeapon() = 0;                                              // +0xd8
    virtual void CancelWeaponSelection() = 0;                                          // +0xe0
    virtual void Slot1d() = 0; virtual void Slot1e() = 0; virtual void Slot1f() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0;
    virtual void SelectWeapon() = 0;                                                   // +0x110
    virtual void Slot23() = 0; virtual void Slot24() = 0; virtual void Slot25() = 0;
    virtual void UserCmd_Slot0(const CCommandContext& context, const CCommand& args) = 0;  // +0x130
    virtual void UserCmd_Slot1(const CCommandContext& context, const CCommand& args) = 0;  // +0x138
    virtual void UserCmd_Slot2(const CCommandContext& context, const CCommand& args) = 0;  // +0x140
    virtual void UserCmd_Slot3(const CCommandContext& context, const CCommand& args) = 0;  // +0x148
    virtual void UserCmd_Slot4(const CCommandContext& context, const CCommand& args) = 0;  // +0x150
    virtual void UserCmd_Slot5(const CCommandContext& context, const CCommand& args) = 0;  // +0x158
    virtual void UserCmd_Slot6(const CCommandContext& context, const CCommand& args) = 0;  // +0x160
    virtual void UserCmd_Slot7(const CCommandContext& context, const CCommand& args) = 0;  // +0x168
    virtual void UserCmd_Slot8(const CCommandContext& context, const CCommand& args) = 0;  // +0x170
    virtual void UserCmd_Slot9(const CCommandContext& context, const CCommand& args) = 0;  // +0x178
    virtual void UserCmd_Slot10(const CCommandContext& context, const CCommand& args) = 0; // +0x180

    // src: public Source SDK game/client/hud_element.h fields (+0x08..+0x50)
    bool m_bActive;                   // +0x08
    int m_iHiddenBits;                // +0x0c
    int m_nSplitScreenPlayerSlot;     // +0x10
    bool m_bDisableHud;               // +0x14
    const char* m_pElementName;       // +0x18
    bool m_bNeedsRemove;              // +0x20
    bool m_bIsParentedToClientDLLRootPanel; // +0x21
    int m_nRenderGroup;               // +0x24
    void* m_pOwnerHud;                // +0x28
    void* m_pPanel;                   // +0x30
    int m_nElementFlags;              // +0x38
    int m_nPriority;                  // +0x3c
    void* m_pHudUserData;             // +0x40
    void* m_pReservedHudField;        // +0x48
};
static_assert(sizeof(CHudElementBase) == 0x50, "CHudElementBase size");

class CHudWeaponSelection : public CHudElementBase {
public:
    bool OpenSelection(); // src: client.dll:0x8b12b0

    float m_flSelectionTime; // +0x50
};
static_assert(offsetof(CHudWeaponSelection, m_flSelectionTime) == 0x50, "m_flSelectionTime offset");

struct CHud {
    int m_nSplitScreenSlot;                                          // +0x00
    float m_flHudScale;                                              // +0x04
    void* m_pOwnerSystem;                                            // +0x08
    CUtlMap<const char*, CHudWeaponSelection**, int> m_mapElements;  // +0x10
};
static_assert(offsetof(CHud, m_mapElements) == 0x10, "CHud::m_mapElements offset");

// IGameSystem base header (vtable +0x00, name +0x08, registered state +0x10 -> m_pHuds at +0x18)
struct CHudGameSystem {
    void* m_pVTable;          // +0x00
    const char* m_pszName;    // +0x08
    void* m_pNextSystem;      // +0x10
    CHud* m_pHuds[4];         // +0x18
};
static_assert(offsetof(CHudGameSystem, m_pHuds) == 0x18, "CHudGameSystem::m_pHuds offset");

extern CHudGameSystem* g_pHudGameSystem;
extern ConVar hud_fastswitch;
extern HudGlobalVars_t* gpGlobals;

CHud* GetHud(int nSlot);

// client.dll:0x8b14e0 (216 B, 3ch)
CHud* GetHud_Impl(int nSlot) {
    if (g_pHudGameSystem) {
        return g_pHudGameSystem->m_pHuds[(nSlot == -1) ? 0 : nSlot];
    }
    UTL_ERROR(
        "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\hud.cpp",
        0x14c,
        "GetHud",
        "GetHud called with NULL g_pHudGameSystem!");
    return nullptr;
}

#define DEFINE_HUD_SLOT_CMD(N) \
void UserCmd_Slot##N(const CCommandContext& context, const CCommand& args) { \
    if (!g_pHudGameSystem) \
        return; \
    CHud* pHud = GetHud(context.m_nPlayerSlot); \
    int idx = pHud->m_mapElements.FindKey("CHudWeaponSelection"); \
    if (idx != pHud->m_mapElements.InvalidIndex()) { \
        CHudWeaponSelection* pElem = *pHud->m_mapElements.Element(idx); \
        if (pElem) \
            pElem->UserCmd_Slot##N(context, args); \
    } \
}

// client.dll:0x8ae600..0x8af000 (11x 241 B, 5ch each = 55 rows)
DEFINE_HUD_SLOT_CMD(0)
DEFINE_HUD_SLOT_CMD(1)
DEFINE_HUD_SLOT_CMD(2)
DEFINE_HUD_SLOT_CMD(3)
DEFINE_HUD_SLOT_CMD(4)
DEFINE_HUD_SLOT_CMD(5)
DEFINE_HUD_SLOT_CMD(6)
DEFINE_HUD_SLOT_CMD(7)
DEFINE_HUD_SLOT_CMD(8)
DEFINE_HUD_SLOT_CMD(9)
DEFINE_HUD_SLOT_CMD(10)

// client.dll:0x8af100 (215 B, 5ch)
void UserCmd_LastWeapon(const CCommandContext& context, const CCommand& args) {
    (void)args;
    if (!g_pHudGameSystem)
        return;
    CHud* pHud = GetHud(context.m_nPlayerSlot);
    int idx = pHud->m_mapElements.FindKey("CHudWeaponSelection");
    if (idx != pHud->m_mapElements.InvalidIndex()) {
        CHudWeaponSelection* pElem = *pHud->m_mapElements.Element(idx);
        if (pElem)
            pElem->UserCmd_LastWeapon();
    }
}

// client.dll:0x8af1e0 (268 B, 5ch)
void UserCmd_NextWeapon(const CCommandContext& context, const CCommand& args) {
    (void)args;
    if (!g_pHudGameSystem)
        return;
    CHud* pHud = GetHud(context.m_nPlayerSlot);
    int idx = pHud->m_mapElements.FindKey("CHudWeaponSelection");
    if (idx != pHud->m_mapElements.InvalidIndex()) {
        CHudWeaponSelection* pElem = *pHud->m_mapElements.Element(idx);
        if (pElem && pElem->OpenSelection()) {
            pElem->CycleToNextWeapon();
            if (hud_fastswitch.GetInt() > 0)
                pElem->SelectWeapon();
            pElem->m_flSelectionTime = gpGlobals->curtime;
        }
    }
}

// client.dll:0x8af2f0 (268 B, 5ch)
void UserCmd_PrevWeapon(const CCommandContext& context, const CCommand& args) {
    (void)args;
    if (!g_pHudGameSystem)
        return;
    CHud* pHud = GetHud(context.m_nPlayerSlot);
    int idx = pHud->m_mapElements.FindKey("CHudWeaponSelection");
    if (idx != pHud->m_mapElements.InvalidIndex()) {
        CHudWeaponSelection* pElem = *pHud->m_mapElements.Element(idx);
        if (pElem && pElem->OpenSelection()) {
            pElem->CycleToPrevWeapon();
            if (hud_fastswitch.GetInt() > 0)
                pElem->SelectWeapon();
            pElem->m_flSelectionTime = gpGlobals->curtime;
        }
    }
}

// client.dll:0x8af400 (230 B, 5ch)
void UserCmd_CancelSelect(const CCommandContext& context, const CCommand& args) {
    (void)args;
    if (!g_pHudGameSystem)
        return;
    CHud* pHud = GetHud(context.m_nPlayerSlot);
    int idx = pHud->m_mapElements.FindKey("CHudWeaponSelection");
    if (idx != pHud->m_mapElements.InvalidIndex()) {
        CHudWeaponSelection* pElem = *pHud->m_mapElements.Element(idx);
        if (pElem && pElem->OpenSelection())
            pElem->CancelWeaponSelection();
    }
}

// client.dll:0x8af4f0 (255 B, 5ch)
void UserCmd_NextWeaponFast(const CCommandContext& context, const CCommand& args) {
    (void)args;
    if (!g_pHudGameSystem)
        return;
    CHud* pHud = GetHud(context.m_nPlayerSlot);
    int idx = pHud->m_mapElements.FindKey("CHudWeaponSelection");
    if (idx != pHud->m_mapElements.InvalidIndex()) {
        CHudWeaponSelection* pElem = *pHud->m_mapElements.Element(idx);
        if (pElem && pElem->OpenSelection()) {
            pElem->CycleToNextWeapon();
            pElem->SelectWeapon();
            pElem->m_flSelectionTime = gpGlobals->curtime;
        }
    }
}

// client.dll:0x8af5f0 (255 B, 5ch)
void UserCmd_PrevWeaponFast(const CCommandContext& context, const CCommand& args) {
    (void)args;
    if (!g_pHudGameSystem)
        return;
    CHud* pHud = GetHud(context.m_nPlayerSlot);
    int idx = pHud->m_mapElements.FindKey("CHudWeaponSelection");
    if (idx != pHud->m_mapElements.InvalidIndex()) {
        CHudWeaponSelection* pElem = *pHud->m_mapElements.Element(idx);
        if (pElem && pElem->OpenSelection()) {
            pElem->CycleToPrevWeapon();
            pElem->SelectWeapon();
            pElem->m_flSelectionTime = gpGlobals->curtime;
        }
    }
}

} // namespace ClientHudWeaponSelection
