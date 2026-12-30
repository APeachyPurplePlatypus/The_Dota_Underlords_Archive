// src: RTTI CBaseWorldPanel and CPanoramaWorldPanel, client.dll:0x077a80
#include "source2/client_worldpanel.h"
#include "source2/interfaces/iscenesystem.h"

WorldPanelSceneObjectHandle::~WorldPanelSceneObjectHandle() {
    CSceneObject* sceneObject = m_pSceneObject;
    m_pSceneObject = nullptr;
    if (sceneObject)
        g_pSceneSystem->DeleteSceneObject(sceneObject);
}

CBaseWorldPanel::~CBaseWorldPanel() {
    Unregister();
}

CPanoramaWorldPanel::~CPanoramaWorldPanel() {
    if (m_pWindow) {
        m_pWindow->Destroy();
        m_pWindow = nullptr;
    }
    m_pPanelRoot = nullptr;
    Unregister();
}
