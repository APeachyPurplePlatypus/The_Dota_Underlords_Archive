// src: RTTI .?AVCBaseCamera@@: the body the scalar deleting destructor client.dll:0x810fe0 (vtable 0xe76e78 slot 0) calls.
#include "../../include/source2/client_base_camera_ops.h"

// client.dll:0x811020 (292 B)
CBaseCamera::~CBaseCamera()
{
    for (int i = 0; i < m_vecChildren.Count(); i++)
        m_vecChildren[i]->m_pCamera = nullptr;
    m_vecChildren.PurgeAndDeleteElements();
}
