#pragma once
// src: RTTI (.?AVC_PointHintUi@@, .?AVC_PointClientUIWorldPanel@@, .?AVC_BaseModelEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_PointClientUIWorldPanel sizeof 2344, C_PointHintUi sizeof 2496)
//      str "particles/gameui/particle_line_ui.vpcf" @ 0xd01f60,
//          "Attempted to find unknown particle system \"%s\"\n" @ 0xe8d3b8
//      imp tier0.dll!V_GetFileExtension, tier0.dll!Warning
// Canonical Source 2 C_PointHintUi header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_game_particle_manager.h" // ParticleIndex_t
#include "client_point_client_ui_hud.h" // C_BaseClientUIEntity
#include "client_worldpanel.h"          // CPanoramaWorldPanel

class ISchemaSystemTypeScope;

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* pszPath);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

class IHintResourcePrecacher {
public:
    virtual void v00(); virtual void v01();
    virtual void Precache(const char* pszName); // slot 2 (+0x10)
    virtual void v03(); virtual void v04();
    virtual bool IsComplete();                  // slot 5 (+0x28)
};

struct CHintEntitySystem {
    void* m_pReserved00;                           // +0x00
    IHintResourcePrecacher* m_pDefaultPrecacher;   // +0x08
};

struct CHintPrecacheContext {
    void* m_pKeyValues;                     // +0x00
    void* m_pReserved08;                    // +0x08
    IHintResourcePrecacher* m_pPrecacher;   // +0x10
};

extern CHintEntitySystem* g_pHintEntitySystem;                                             // src: client.dll:0x111b040
extern void HintEntityInstance_Precache(CEntityInstance* pEnt, CHintPrecacheContext* pCtx); // src: client.dll:0xa68790

template <typename Signature> class CUtlDelegate;
using WorldPanelRenderDelegate = CUtlDelegate<void(void*, bool)>;

// src: guess - client.dll:0x2527e0 registers a delegate with the render component.
extern void* RegisterRenderCallback(CRenderComponent* pRender, const WorldPanelRenderDelegate& callback, void* pUserData);

struct datamap_t;
class C_PointClientUIWorldPanel : public C_BaseClientUIEntity {
public:
    static datamap_t m_DataMap; // src: client.dll:0x1051d48 (the map the recorded data description of C_PointClientUIWorldPanel fills; named by its entity class info)
    C_PointClientUIWorldPanel(); // src: client.dll:0x7e820 (out of line; called by ops 2 and 4 of the schema class ops)
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    // Slots 212..231 (vtable client.dll:0xd062d8, 232 entries; 212..219 come from C_BaseClientUIEntity).
    virtual void v212(); virtual void v213(); virtual void v214(); virtual void v215(); virtual void v216();
    virtual void v217(); virtual void v218(); virtual void v219();
    virtual void EnableClientThink(); // slot 220: client.dll:0x84d50 guess: name, counterpart of slot 227
    virtual void v221();
    virtual void v222(); virtual void v223(); virtual void v224(); virtual void v225();
    virtual void RegisterRenderCallback(); // slot 226, client.dll:0x07f400 (guess: name)
    virtual void DisableClientThink(); // slot 227: client.dll:0x7f480 guess: name
    virtual void v228(); virtual void v229();
    virtual const char* GetDialogLayoutFile() const; // slot 230: client.dll:0x84f70 guess: name (m_DialogXMLName)
    virtual void OnOffScreenIndicatorCreated(class CPointOffScreenIndicatorUi* pIndicator); // slot 231: client.dll:0x84fa0 guess: name

    void OnRender(void* pContext, bool bEnabled); // src: guess - render delegate at client.dll:0x07ffd0

    void* m_hRenderCallback;                     // +0x720 guess: result of client.dll:0x2527e0
    bool m_bForceRecreateNextUpdate;             // +0x728 (1832)
    bool m_bMoveViewToPlayerNextThink;           // +0x729 (1833)
    bool m_bCheckCSSClasses;                     // +0x72a (1834)
    uint8_t m_nAlign72B;                         // +0x72b
    uint8_t m_matAnchorDelta[0x34];              // +0x72c..+0x760 (schema CTransform; stored raw)
    CPanoramaWorldPanel m_WorldPanel;            // +0x760 constructed by client.dll:0x77960 (RTTI of its vtable 0xd08178) guess: member name
    panorama::CPanel2D* m_pWorldPanelRoot;       // +0x880 cleared with the window by 0x7eda4, takes "Opening" at 0x8640a guess: name
    uint8_t m_Opaque888[0x40];                   // +0x888..+0x8c8 // RULE-EXCEPTION: filler-member, opaque rest of the world panel state
    class CPointOffScreenIndicatorUi* m_pOffScreenIndicator;          // +0x8c8 (2248)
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
    uint8_t m_vecCSSClasses[0x18];               // +0x900..+0x918 (2304, CUtlVector span)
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
};
static_assert(offsetof(C_PointClientUIWorldPanel, m_bForceRecreateNextUpdate) == 1832, "C_PointClientUIWorldPanel::m_bForceRecreateNextUpdate");
static_assert(offsetof(C_PointClientUIWorldPanel, m_pOffScreenIndicator) == 2248, "C_PointClientUIWorldPanel::m_pOffScreenIndicator");
static_assert(offsetof(C_PointClientUIWorldPanel, m_bIgnoreInput) == 2256, "C_PointClientUIWorldPanel::m_bIgnoreInput");
static_assert(offsetof(C_PointClientUIWorldPanel, m_vecCSSClasses) == 2304, "C_PointClientUIWorldPanel::m_vecCSSClasses");
static_assert(offsetof(C_PointClientUIWorldPanel, m_nExplicitImageLayout) == 2336, "C_PointClientUIWorldPanel::m_nExplicitImageLayout");
static_assert(sizeof(C_PointClientUIWorldPanel) == 2344, "C_PointClientUIWorldPanel size");

// src: schema client.dll CPointOffScreenIndicatorUi (sizeof 2360), the panel that points to a hint out of view
class CPointOffScreenIndicatorUi : public C_PointClientUIWorldPanel {
public:
    void SetDefaultText(); // src: client.dll:0x80500 guess: name; sets "HintText" to "[ ! ]"

    bool m_bBeenEnabled;                       // +0x928 (2344)
    bool m_bHide;                              // +0x929 (2345)
    float m_flSeenTargetTime;                  // +0x92c (2348)
    C_PointClientUIWorldPanel* m_pTargetPanel; // +0x930 (2352)
};
static_assert(offsetof(CPointOffScreenIndicatorUi, m_pTargetPanel) == 2352, "CPointOffScreenIndicatorUi::m_pTargetPanel");
static_assert(sizeof(CPointOffScreenIndicatorUi) == 2360, "CPointOffScreenIndicatorUi size");

class C_PointHintUi : public C_PointClientUIWorldPanel {
public:
    C_PointHintUi(); // called by ops 2 and 4 of the schema class ops client.dll:0x866a0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    void* m_pAutoListVTable;                        // +0x928 IPointHintUiAutoList base (RTTI), stored as its table pointer
    uint64_t m_nAutoList930;                        // +0x930 guess: the list state of that base
    uint32_t m_nReserved938;                        // +0x938 no reader known
    ParticleIndex_t m_nHighlightParticle;           // +0x93c guess: name
    CBaseHandle m_hHighlightModel;                  // +0x940 guess: name; C_PointHintUIHighlightModel (0x86331 writes its m_bVisible)
    ParticleIndex_t m_nLineParticle;                // +0x944 guess: name
    uint8_t m_Opaque948[0x10];                      // +0x948..+0x958 // RULE-EXCEPTION: filler-member, opaque hint ui fields before m_pszLessonName
    const char* m_pszLessonName;                    // +0x958 (2392)
    const char* m_pszCaption;                       // +0x960 (2400)
    Vector m_vOffset;                               // +0x968 (2408)
    int32_t m_attachType;                           // +0x974 (2420)
    CBaseHandle m_hIconTarget;                      // +0x978 (2424)
    uint32_t m_nAlign97C;                           // +0x97c
    const char* m_szTargetAttachmentName;           // +0x980 (2432)
    const char* m_pszCustomLayoutFile;              // +0x988 (2440)
    int32_t m_nTrackedDeviceIndex;                  // +0x990 (2448)
    CBaseHandle m_hHighlightHand;                   // +0x994 (2452)
    const char* m_pszHighlightControllerComponent;  // +0x998 (2456)
    Vector m_vecLocalHighlightPoint;                // +0x9a0 (2464)
    uint32_t m_nAlign9AC;                           // +0x9ac
    const char* m_pszHighlightOtherEntityName;      // +0x9b0 (2480)
    bool m_bUseOffScreenIndicator;                  // +0x9b8 (2488)
    uint8_t m_nAlign9B9[7];                         // +0x9b9..+0x9c0

    void Precache(CHintPrecacheContext* pCtx);
    void UpdateOnRemove();             // slot 10: client.dll:0x84810
    void EnableClientThink() override;  // slot 220: client.dll:0x84d50
    void DisableClientThink() override; // slot 227: client.dll:0x848d0
    void SetCaptionText(const char* pszCaption); // client.dll:0x84e00 guess: name
    void OnOffScreenIndicatorCreated(CPointOffScreenIndicatorUi* pIndicator) override; // slot 231: client.dll:0x84fa0
    virtual void SetHintVisible(bool bVisible);  // slot 232: client.dll:0x861d0 guess: name
};
static_assert(offsetof(C_PointHintUi, m_pszLessonName) == 2392, "C_PointHintUi::m_pszLessonName");
static_assert(offsetof(C_PointHintUi, m_bUseOffScreenIndicator) == 2488, "C_PointHintUi::m_bUseOffScreenIndicator");
static_assert(sizeof(C_PointHintUi) == 2496, "C_PointHintUi size");
