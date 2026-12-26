#pragma once
// src: RTTI (.?AVCDAC_UI_UnitScenePanel@@ in client.dll:0x236e10)
// Canonical Source 2 CDAC_UI_UnitScenePanel header.

#include <stddef.h>
#include <stdint.h>
#include "panorama/panorama_types.h"

class IUnitSceneWorldRef {
public:
    virtual void v00();
    virtual void Release(); // slot 1 (+0x08)
};

struct CUnitScenePanelInner {
    uint8_t m_Opaque00[0x988];       // +0x000..+0x988 // RULE-EXCEPTION: filler-member, opaque Panorama scene panel prefix before world ref ptr (+0x988)
    IUnitSceneWorldRef* m_pWorldRef; // +0x988
};
static_assert(offsetof(CUnitScenePanelInner, m_pWorldRef) == 0x988, "CUnitScenePanelInner::m_pWorldRef");

class IUnitSceneEngine {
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

extern IUnitSceneEngine* g_pUnitSceneEngine;                            // src: client.dll:0x118e828
extern void UnitScene_ResetWorldCleanup(uint64_t* pA, uint64_t* pB);    // src: client.dll:0xbf6490

class CDAC_UI_UnitScenePanel {
public:
    virtual ~CDAC_UI_UnitScenePanel(); // src: client.dll:0x2365b0

    uint8_t m_Opaque08[0x30];           // +0x008..+0x038 // RULE-EXCEPTION: filler-member, opaque Panorama scene panel prefix before world handle (+0x38)
    uint32_t m_nSceneWorldHandle;       // +0x038
    uint32_t m_nAlign3C;                // +0x03c
    CUnitScenePanelInner* m_pPanel;     // +0x040
    uint8_t m_Opaque48[0x18];           // +0x048..+0x060 // RULE-EXCEPTION: filler-member, opaque Panorama scene panel fields before dirty flag (+0x60)
    bool m_bSceneDirty;                 // +0x060
    uint8_t m_nAlign61[7];              // +0x061..+0x068
    uint64_t m_nWorldCleanupA;          // +0x068
    uint64_t m_nWorldCleanupB;          // +0x070
    int32_t m_nField78;
    int32_t m_nField7C;
    bool m_bField80, m_bField81, m_bField82; // CDAC_UI_ScenePanel ends at +0x88
    alignas(8) int32_t m_nUnitID;
    int32_t m_nUnitLevel;
    void* m_pUnitData;
    int32_t m_nUnitEntityHandle;
    void* m_pPortraitSettings;
    bool m_bUsePortraitData;
    bool m_bUsePortraitCamera;
    bool m_bUsePortraitLighting;
    bool m_bUseDisabledLighting;
    float m_flCameraDistance;
    float m_flCameraUp;
    float m_flCameraLeft;
    float m_flUnitYaw;
    float m_flCameraOrthographicSize;

    // Scene panel vtable through slot 81 (see client_dac_ui_underlord_scene_panel.h).
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30();
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50();
    virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60();
    virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65();
    virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70();
    virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75();
    virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80();
    virtual void OnSceneLoaded(); // +0x288
    void SetUnit(int unitID, int level); // src: guess - client.dll:0x2366f0 compares both at +0x88/+0x8c

    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue); // src: client.dll:0x238a60
    bool DestroyScene(); // src: client.dll:0x236e10
};
static_assert(offsetof(CDAC_UI_UnitScenePanel, m_nSceneWorldHandle) == 0x38, "CDAC_UI_UnitScenePanel::m_nSceneWorldHandle");
static_assert(offsetof(CDAC_UI_UnitScenePanel, m_pPanel) == 0x40, "CDAC_UI_UnitScenePanel::m_pPanel");
static_assert(offsetof(CDAC_UI_UnitScenePanel, m_nUnitEntityHandle) == 0x98, "CDAC_UI_UnitScenePanel::m_nUnitEntityHandle");

static_assert(offsetof(CDAC_UI_UnitScenePanel, m_nUnitID) == 0x88, "unitID");
static_assert(offsetof(CDAC_UI_UnitScenePanel, m_bUsePortraitData) == 0xa8, "usePortraitData");
static_assert(offsetof(CDAC_UI_UnitScenePanel, m_flCameraOrthographicSize) == 0xbc, "cameraOrthographicSize");

extern "C" __declspec(dllimport) int V_atoi(const char*);
extern "C" __declspec(dllimport) double V_atof(const char*);
namespace panorama {
    bool ParseBool(const char*, bool*); // src: guess - client.dll:0xb3bdc0
}
// src: guess - CDAC_UI_ScenePanel::BSetProperty (client.dll:0x1f0160), explicit this for the flattened base.
bool ScenePanel_BSetProperty(CDAC_UI_UnitScenePanel*, panorama::CPanoramaSymbol, const char*);
