#pragma once
// src: RTTI (.?AVC_PointClientUIWorldPanel@@, .?AVC_BaseClientUIEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_PointClientUIWorldPanel sizeof 2344, base C_BaseClientUIEntity)
// Module-local header for C_PointClientUIWorldPanel think control while shared
// work/include/source2/client_point_hint_ui.h is claimed by another worker.

#include <stddef.h>
#include <stdint.h>

#include "source2/client_point_client_ui_hud.h"

struct CWorldPanelThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};

extern CWorldPanelThinkList g_WorldPanelThinkList; // src: client.dll:0x10bda30
extern void WorldPanel_ClientThinkThunk();         // src: client.dll:0x08fbfc

class C_PointClientUIWorldPanel : public C_BaseClientUIEntity {
public:
    void* m_pWorldPanelSceneObject;              // +0x720
    bool m_bForceRecreateNextUpdate;             // +0x728 (1832)
    bool m_bMoveViewToPlayerNextThink;           // +0x729 (1833)
    bool m_bCheckCSSClasses;                     // +0x72a (1834)
    uint8_t m_nAlign72B;                         // +0x72b
    uint8_t m_matAnchorDelta[0x19c];             // +0x72c..+0x8c8 (schema span before m_pOffScreenIndicator)
    void* m_pOffScreenIndicator;                 // +0x8c8 (2248)
    bool m_bIgnoreInput;                         // +0x8d0 (2256)
    bool m_bLit;                                 // +0x8d1 (2257)
    bool m_bFollowPlayerAcrossTeleport;          // +0x8d2 (2258)
    uint8_t m_nAlign8D3;                         // +0x8d3
    float m_flWidth;                             // +0x8d4 (2260)
    float m_flHeight;                            // +0x8d8 (2264)
    float m_flDPI;                               // +0x8dc (2268)
    float m_flInteractDistance;                  // +0x8e0 (2272)
    float m_flDepthOffset;                       // +0x8e4 (2276)
    uint32_t m_unOwnerContext;                   // +0x8e8 (2280)
    uint32_t m_unHorizontalAlign;                // +0x8ec (2284)
    uint32_t m_unVerticalAlign;                  // +0x8f0 (2288)
    uint32_t m_unOrientation;                    // +0x8f4 (2292)
    bool m_bAllowInteractionFromAllSceneWorlds;  // +0x8f8 (2296)
    uint8_t m_nAlign8F9[7];                      // +0x8f9..+0x900
    CClientUIHudCSSClassVec m_vecCSSClasses;     // +0x900 (2304)
    bool m_bOpaque;                              // +0x918 (2328)
    bool m_bNoDepth;                             // +0x919 (2329)
    bool m_bRenderBackface;                      // +0x91a (2330)
    bool m_bUseOffScreenIndicator;               // +0x91b (2331)
    bool m_bExcludeFromSaveGames;                // +0x91c (2332)
    bool m_bGrabbable;                           // +0x91d (2333)
    bool m_bOnlyRenderToTexture;                 // +0x91e (2334)
    bool m_bDisableMipGen;                       // +0x91f (2335)
    int32_t m_nExplicitImageLayout;              // +0x920 (2336)
    uint32_t m_nAlign924;                        // +0x924

    // src: guess - cancels client thinking via SetNextClientThink(CLIENT_THINK_NEVER) (client.dll:0x07f480, vtable 0xd062d8 slot 227)
    void DisableClientThink();
};
static_assert(offsetof(C_PointClientUIWorldPanel, m_bForceRecreateNextUpdate) == 1832, "C_PointClientUIWorldPanel::m_bForceRecreateNextUpdate");
static_assert(offsetof(C_PointClientUIWorldPanel, m_pOffScreenIndicator) == 2248, "C_PointClientUIWorldPanel::m_pOffScreenIndicator");
static_assert(offsetof(C_PointClientUIWorldPanel, m_bIgnoreInput) == 2256, "C_PointClientUIWorldPanel::m_bIgnoreInput");
static_assert(offsetof(C_PointClientUIWorldPanel, m_vecCSSClasses) == 2304, "C_PointClientUIWorldPanel::m_vecCSSClasses");
static_assert(offsetof(C_PointClientUIWorldPanel, m_nExplicitImageLayout) == 2336, "C_PointClientUIWorldPanel::m_nExplicitImageLayout");
static_assert(sizeof(C_PointClientUIWorldPanel) == 2344, "C_PointClientUIWorldPanel size");
