// src: RTTI (.?AVCPointWorldTextPreviewer@@ in client.dll:0x87dc30)
// Reconstructed CPointWorldTextPreviewer::CreatePreview.

#include "../../include/source2/client_point_world_text_previewer.h"

void* CPointWorldTextPreviewer::CreatePreview(void* pEnt, void* pWorld) {
    void* pObj = PointWorldText_CreateSceneObj(pWorld, &m_DescData14);
    if (pObj) {
        PointWorldText_InitSceneObj(pObj, pEnt, m_bFlag10);
    }
    return pObj;
}
