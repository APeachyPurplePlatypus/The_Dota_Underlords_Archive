// src: RTTI (.?AVCNewParticleEffect@@ in client.dll, vtable 0xcded98, slot 1)
// Reconstructed Source 2 client CNewParticleEffect::~CNewParticleEffect deleting destructor:
//   - CNewParticleEffect::`scalar deleting destructor' (client.dll:0xbc55b0, 378 B, 8 chunks)

#include "source2/interfaces/iscenesystem.h"
#include "source2/particleslib.h"
#include "source2/particleslib_prop.h"

// src: RTTI (.?AVCNewParticleEffect@@, client.dll:0xbc55b0, 378 B, 8 chunks)
CNewParticleEffect::~CNewParticleEffect() {
    m_nFlags &= ~0x20;
    IParticleControlPointData* pControlPointData = m_pControlPointData;
    if (pControlPointData) {
        delete pControlPointData;
        m_pControlPointData = nullptr;
    }
    if (m_pSceneObject) {
        m_pSceneObject->OnParticleSystemDestroyed(this);
    }
    if (m_pCollection) {
        if (CSceneObject* pSceneObj = m_pCollection->GetSceneObject()) {
            g_pSceneSystem->DeleteSceneObject(pSceneObj);
        } else {
            g_pParticleSystemMgr->DeleteParticleCollection(m_pCollection);
        }
        m_pCollection = nullptr;
    }
}
