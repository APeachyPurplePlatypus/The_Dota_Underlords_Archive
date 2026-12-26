#pragma once
// src: RTTI (.?AVCDAC_UI_RewardItemScenePanel@@ in client.dll:0x1e2530, 0x1e34f0, 0x1f00b0)
// Canonical Source 2 CDAC_UI_RewardItemScenePanel header (reads tier1_containers.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "tier1_containers.h"
#include "world_group_id.h"

namespace panorama { struct MouseData_t; class CPanoramaSymbol; }

class IRewardSceneWorldRef {
public:
    virtual void v00();
    virtual void Release(); // slot 1 (+0x08)
};

struct CRewardScenePanelInner {
    uint8_t m_Opaque00[0x988];       // +0x000..+0x988 // RULE-EXCEPTION: filler-member, opaque Panorama scene panel prefix before world ref ptr (+0x988)
    IRewardSceneWorldRef* m_pWorldRef; // +0x988
};
static_assert(offsetof(CRewardScenePanelInner, m_pWorldRef) == 0x988, "CRewardScenePanelInner::m_pWorldRef");

class IRewardSceneEngine {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094();
    virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129();
    virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133();
    virtual void DestroySceneWorld(uint32_t nWorldHandle, int32_t nFlags); // slot 134 (+0x430)
};

struct CRewardSceneCameraState { // guess: a PID controller (convars dac_reward_preview_pid_p/i/d_factor, client.dll:0x1e262a)
    CRewardSceneCameraState(float flProportional, float flIntegral, float flDerivative) {
        Reset();
        m_flProportionalGain = flProportional;
        m_flIntegralGain = flIntegral;
        m_flDerivativeGain = flDerivative;
    }
    void Reset() {
        m_flErrorSum = 0.0f;
        m_flPreviousError = 0.0f;
    }

    float m_flProportionalGain; // +0x00
    float m_flIntegralGain;     // +0x04
    float m_flDerivativeGain;   // +0x08
    float m_flErrorSum;         // +0x0c guess: name
    float m_flPreviousError;    // +0x10 guess: name
};
static_assert(sizeof(CRewardSceneCameraState) == 0x14, "CRewardSceneCameraState size");

struct CRewardSceneOwnedString {
    char* m_pString;
    void Set(const char* value); // src: guess - assigns camera_set at client.dll:0xbf6550
    ~CRewardSceneOwnedString() {
        if (m_pString) {
            RewardScene_FreeString(this);
        }
    }
    static void RewardScene_FreeString(CRewardSceneOwnedString* pStr); // src: client.dll:0xaf4d00
};

struct RewardSceneMouseData_t { // guess: names (panorama MouseData_t)
    int32_t m_nEvent;  // +0x00
    int32_t m_nButton; // +0x04 0 = left
};

class CDAC_UI_RewardItemScenePanelBase {
public:
    bool OnMouseUp(const panorama::MouseData_t& code); // src: client.dll:0x074440
    virtual ~CDAC_UI_RewardItemScenePanelBase(); // src: client.dll:0x1ed360

    uint8_t m_Opaque08[0x30];           // +0x008..+0x038 // RULE-EXCEPTION: filler-member, opaque Panorama scene panel base prefix before scene world handle (+0x38)
    uint32_t m_nSceneWorldHandle;       // +0x038
    uint32_t m_nAlign3C;                // +0x03c
    CRewardScenePanelInner* m_pPanel;   // +0x040
    uint32_t m_nUnknown48;              // +0x048
    WorldGroupId_t m_worldGroupId;      // +0x04c guess: name; the world group of the scene (client.dll:0x1e2902)
    uint8_t m_Opaque50[0x10];           // +0x050..+0x060 // RULE-EXCEPTION: filler-member, opaque Panorama scene panel fields before dirty flag (+0x60)
    bool m_bSceneDirty;                 // +0x060
    uint8_t m_nAlign61[7];              // +0x061..+0x068
    uint64_t m_nWorldCleanupA;          // +0x068
    uint64_t m_nWorldCleanupB;          // +0x070
    uint8_t m_Opaque78[0x10];           // +0x078..+0x088 // RULE-EXCEPTION: filler-member, opaque Panorama scene panel fields before m_bItemChanged (+0x88)
    bool m_bItemChanged;                // +0x088 guess: name (set after another item was given to the panel, client.dll:0x9b759)
    uint8_t m_nAlign89[3];              // +0x089..+0x08c
    CBaseHandle m_hPreviewEntity;       // +0x08c the shown C_DAC_Reward_Preview (client.dll:0x1e3f70 looks it up); guess: name
    // src: guess - mouse down (0x1e25b0), move (0x1e2690) and release (0x1e2740).
    bool m_bDragging;                   // +0x090
    union { bool m_bFirstMove; bool m_bDragStarted; };      // +0x091
    union { bool m_bDragSuppressed; bool m_bDragMoved; };   // +0x092
    uint8_t m_nAlign93;                 // +0x093
    union { float m_flDragState94; float m_flDragTime; };   // +0x094
    union { bool m_bDragState98; bool m_bDragSpinning; };   // +0x098
    float m_flStartX;                   // +0x09c
    float m_flStartY;                   // +0x0a0
    float m_flLastX;                    // +0x0a4
    float m_flLastY;                    // +0x0a8
    struct DragDelta {
        float x, y;
    };
    union {
        DragDelta m_DragDelta; // +0x0ac, reset together on left button down
        struct { float m_flDeltaX, m_flDeltaY; };
        struct { float m_flDragDeltaX, m_flDragDeltaY; };
    };
    union { float m_flSpin; float m_flYaw; };               // +0x0b4
    union { float m_flTargetSpin; float m_flTargetYaw; };   // +0x0b8
    float m_flTargetPitch;              // +0x0bc
    uint8_t m_OpaqueC0[0x08];           // +0x0c0..+0x0c8 // RULE-EXCEPTION: filler-member, opaque Panorama scene panel fields before m_nItemDefIndex (+0xc8)
    uint32_t m_nItemDefIndex;           // +0x0c8 guess: name; the shown item (client.dll:0x9b712)
    uint8_t m_nUnknownCC;               // +0x0cc, purpose unknown
    bool m_bUserRotated;                // +0x0cd
    uint8_t m_nAlignCE[2];              // +0x0ce..+0x0d0
    CRewardSceneCameraState* m_pCamState; // +0x0d0
    union { float m_flLastUpdateTime; float m_flDragStartTime; }; // +0x0d8
    uint8_t m_OpaqueDC[0x14]; // RULE-EXCEPTION: filler-member, unknown scene fields before preview settings
    // src: str - property keys in client.dll:0x1e58f0
    float m_flPreviewModelScale;
    float m_flCameraOffsetX, m_flCameraOffsetY, m_flCameraOffsetZ;
    bool m_bUse3DPreview;
    bool m_bUseInventoryImageIf3DPreviewNotFound;
    uint8_t m_nUnknown102; // +0x102, purpose unknown
    bool m_bEnableSoundEffects;
    bool m_bUsePortraitBackgrounds;
    bool m_bUsePortraitLighting;
    bool m_bUsePortraitCamera;
    uint8_t m_Opaque107[0x11]; // RULE-EXCEPTION: filler-member, unclassified fields preceding camera_set

    bool BSetProperty(panorama::CPanoramaSymbol name, const char* value); // src: guess - CDAC_UI_ScenePanel property fallback, client.dll:0x1f0160
};
static_assert(offsetof(CDAC_UI_RewardItemScenePanelBase, m_nSceneWorldHandle) == 0x38, "m_nSceneWorldHandle");
static_assert(offsetof(CDAC_UI_RewardItemScenePanelBase, m_pPanel) == 0x40, "m_pPanel");
static_assert(offsetof(CDAC_UI_RewardItemScenePanelBase, m_worldGroupId) == 0x4c, "m_worldGroupId");
static_assert(offsetof(CDAC_UI_RewardItemScenePanelBase, m_bSceneDirty) == 0x60, "m_bSceneDirty");
static_assert(offsetof(CDAC_UI_RewardItemScenePanelBase, m_hPreviewEntity) == 0x8c, "m_hPreviewEntity");
static_assert(offsetof(CDAC_UI_RewardItemScenePanelBase, m_nItemDefIndex) == 0xc8, "m_nItemDefIndex");
static_assert(offsetof(CDAC_UI_RewardItemScenePanelBase, m_flDeltaX) == 0xac, "m_flDeltaX");
static_assert(offsetof(CDAC_UI_RewardItemScenePanelBase, m_flTargetSpin) == 0xb8, "m_flTargetSpin");
static_assert(offsetof(CDAC_UI_RewardItemScenePanelBase, m_flLastUpdateTime) == 0xd8, "m_flLastUpdateTime");
static_assert(offsetof(CDAC_UI_RewardItemScenePanelBase, m_pCamState) == 0xd0, "m_pCamState");
static_assert(offsetof(CDAC_UI_RewardItemScenePanelBase, m_flPreviewModelScale) == 0xf0, "m_flPreviewModelScale");
static_assert(offsetof(CDAC_UI_RewardItemScenePanelBase, m_bUsePortraitCamera) == 0x106, "m_bUsePortraitCamera");
static_assert(sizeof(CDAC_UI_RewardItemScenePanelBase) == 0x118, "CDAC_UI_RewardItemScenePanelBase size");

extern IRewardSceneEngine* g_pRewardSceneEngine;                                      // src: client.dll:0x118e828
extern void RewardScene_BaseOnSceneLoaded(CDAC_UI_RewardItemScenePanelBase* pPanel, uint32_t nHandle); // src: client.dll:0x1efdf0
extern void* RewardScene_GetPreviewEntity(CDAC_UI_RewardItemScenePanelBase* pPanel);  // src: client.dll:0x1ee2f0
extern void RewardScene_BindEntityPreview(void* pPreviewState, void* pEnt);           // src: client.dll:0x63df20
extern void RewardScene_ResetWorldCleanup(uint64_t* pA, uint64_t* pB);                // src: client.dll:0xbf6490

extern bool RewardScene_BaseOnMouseButton(CDAC_UI_RewardItemScenePanelBase* pPanel, const RewardSceneMouseData_t& data); // src: client.dll:0x74440 (returns false)

class CDAC_UI_RewardItemScenePanel : public CDAC_UI_RewardItemScenePanelBase {
public:
    virtual ~CDAC_UI_RewardItemScenePanel() override; // src: client.dll:0x1e2530

    CRewardSceneOwnedString m_sCameraSet; // +0x118
    uint8_t m_PreviewState[0x48];          // +0x120..+0x168 // RULE-EXCEPTION: filler-member, opaque reward preview state tail

    bool BSetProperty(panorama::CPanoramaSymbol name, const char* value); // src: client.dll:0x1e58f0
    bool OnSceneLoaded(uint32_t nWorldHandle); // src: client.dll:0x1e34f0
    bool OnMouseUp(const panorama::MouseData_t& code); // src: client.dll:0x1e2740
    bool OnSetPreviewsToMute(bool bMute);      // src: client.dll:0x1e3f70 event "DACSetPreviewsToMute"
    bool DestroyScene();                       // src: client.dll:0x1f00b0
    bool OnMouseButtonDown(const RewardSceneMouseData_t& data); // vtable slot 14 (+0x70): client.dll:0x1e25b0
    bool OnMouseButtonUp(const RewardSceneMouseData_t& data);   // vtable slot 15 (+0x78): client.dll:0x1e2740
    bool OnDACMainUpdate();                    // src: client.dll:0x1e28f0 guess: name; handler of the event DACMainUpdate
    void ShowItem();                           // src: client.dll:0x1e2a10 guess: name; builds the preview of m_nItemDefIndex
    void UpdateRotation();                     // src: client.dll:0x1e3540 guess: name
};
static_assert(offsetof(CDAC_UI_RewardItemScenePanel, m_sCameraSet) == 0x118, "m_sCameraSet");
static_assert(offsetof(CDAC_UI_RewardItemScenePanel, m_PreviewState) == 0x120, "m_PreviewState");
static_assert(offsetof(CDAC_UI_RewardItemScenePanel, m_bUserRotated) == 0xcd, "m_bUserRotated");
static_assert(sizeof(CDAC_UI_RewardItemScenePanel) == 0x168, "CDAC_UI_RewardItemScenePanel size");
