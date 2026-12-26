// src: schema CGameSceneNode.m_flZOffset (+0x14c); setter callback registered for the
//      CInterpolatedVarProcedural<float> built in client.dll:0x716b90 (getter 0x71b5b0 reads +0x14c).
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_entities.h"

extern void EntityStateChanged(void* pOwner, int nChangeType); // src: client.dll:0x262c50 guess: name

class CGameSceneNodeZOffset : public CGameSceneNode {
public:
    void SetZOffset(const float* pValue);
};

void CGameSceneNodeZOffset::SetZOffset(const float* pValue) {
    if (*pValue != m_flZOffset) {
        m_flZOffset = *pValue;
        EntityStateChanged(m_pOwner, 2);
        InvalidateRecursive(1);
    }
}
