// src: RTTI CSimpleCamera (client.dll 0x811270): registers a child object with the camera,
// back-linking it to the camera and appending it to the camera's child pointer vector (+0x08).
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/tier1/utlvector.h"

class CSimpleCameraChild {
public:
    void* unk00;
    class CSimpleCamera* m_pCamera;
};

class CSimpleCamera {
public:
    void AddChild(CSimpleCameraChild* pChild);

    void* unk00;
    CUtlVector<CSimpleCameraChild*> m_Children;
};
static_assert(offsetof(CSimpleCamera, m_Children) == 0x8, "m_Children offset");

void CSimpleCamera::AddChild(CSimpleCameraChild* pChild) {
    pChild->m_pCamera = this;
    m_Children.AddToTail(pChild);
}
