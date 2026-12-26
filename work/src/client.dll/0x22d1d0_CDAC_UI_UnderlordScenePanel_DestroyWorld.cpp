// src: RTTI (.?AVCDAC_UI_UnderlordScenePanel@@ in client.dll:0x22d1d0, 132 B)
//      reuses IUnitSceneEngine / g_pUnitSceneEngine (0x118e828) and UnitScene_ResetWorldCleanup (0xbf6490)
//      from source2/client_ui_unit_scene_panel.h (same base scene-panel layout as CDAC_UI_UnitScenePanel).

#include "source2/client_ui_unit_scene_panel.h"

class CDAC_UI_UnderlordScenePanelReset {
public:
    virtual ~CDAC_UI_UnderlordScenePanelReset();

    uint8_t m_Opaque08[0x30];       // +0x008..+0x038 // RULE-EXCEPTION: filler-member, opaque scene panel prefix before world handle (+0x38)
    uint32_t m_nSceneWorldHandle;   // +0x038
    uint32_t m_nAlign3C;            // +0x03c
    CUnitScenePanelInner* m_pPanel; // +0x040
    uint8_t m_Opaque48[0x18];       // +0x048..+0x060 // RULE-EXCEPTION: filler-member, opaque scene panel fields before dirty flag (+0x60)
    bool m_bSceneDirty;             // +0x060
    uint8_t m_nAlign61[7];          // +0x061..+0x068 // RULE-EXCEPTION: filler-member, alignment padding before string (+0x68)
    uint64_t m_nStringA68;          // +0x068
    uint64_t m_nStringB70;          // +0x070
    uint8_t m_Opaque78[0x14];       // +0x078..+0x08c // RULE-EXCEPTION: filler-member, opaque fields before +0x8c
    int32_t m_nActiveId;            // +0x08c

    // src: guess - destroys scene world, resets string, releases inner subobject, clears id (client.dll:0x22d1d0)
    bool DestroySceneWorldAndReset();
};
static_assert(offsetof(CDAC_UI_UnderlordScenePanelReset, m_nSceneWorldHandle) == 0x38, "m_nSceneWorldHandle");
static_assert(offsetof(CDAC_UI_UnderlordScenePanelReset, m_pPanel) == 0x40, "m_pPanel");
static_assert(offsetof(CDAC_UI_UnderlordScenePanelReset, m_bSceneDirty) == 0x60, "m_bSceneDirty");
static_assert(offsetof(CDAC_UI_UnderlordScenePanelReset, m_nStringA68) == 0x68, "m_nStringA68");
static_assert(offsetof(CDAC_UI_UnderlordScenePanelReset, m_nStringB70) == 0x70, "m_nStringB70");
static_assert(offsetof(CDAC_UI_UnderlordScenePanelReset, m_nActiveId) == 0x8c, "m_nActiveId");

bool CDAC_UI_UnderlordScenePanelReset::DestroySceneWorldAndReset() {
    if (m_nSceneWorldHandle != 0) {
        g_pUnitSceneEngine->DestroySceneWorld(m_nSceneWorldHandle, 0);
        m_nSceneWorldHandle = 0;
        m_bSceneDirty = true;
        UnitScene_ResetWorldCleanup(&m_nStringA68, &m_nStringB70);
        if (m_pPanel->m_pWorldRef) {
            m_pPanel->m_pWorldRef->Release();
            m_pPanel->m_pWorldRef = nullptr;
        }
    }
    m_nActiveId = -1;
    return true;
}
