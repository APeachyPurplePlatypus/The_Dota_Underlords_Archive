// src: public Source SDK baseflex_shared.cpp / baseflex.h, CBaseFlex::StartChoreoScene
// server.dll:0x3af070 (311 B, 4 chunks)
#include "source2/server_entities.h"

void CBaseFlex::StartChoreoScene(CChoreoScene* scene)
{
    if (m_ActiveChoreoScenes.Find(scene) != m_ActiveChoreoScenes.InvalidIndex())
        return;

    m_ActiveChoreoScenes.AddToTail(scene);
    m_bUpdateLayerPriorities = true;
}
