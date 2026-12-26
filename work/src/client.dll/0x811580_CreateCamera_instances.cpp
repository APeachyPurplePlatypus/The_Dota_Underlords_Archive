// src: RTTI .?AVCBaseAnimatingCamera@@ (vtable client.dll:0xe770b8), .?AVCSimpleCamera@@ (vtable 0xe83788); the factories are
//      the function pointers of the camera registrations client.dll:0x045e20 and 0x0464a0 (LINK_CAMERA_TO_CLASS).
#include "../../include/source2/client_base_camera_ops.h"
#include "../../include/source2/client_simple_camera.h"

class CBaseAnimatingCamera : public CBaseCamera {
public:
    explicit CBaseAnimatingCamera(ICameraManager* pManager) : CBaseCamera(pManager), m_nUnknown80(-1) {}
    ~CBaseAnimatingCamera() override; // client.dll:0x811680

    int32_t m_nUnknown80; // +0x80 guess: an invalid entity handle
};
static_assert(sizeof(CBaseAnimatingCamera) == 0x88, "CBaseAnimatingCamera size");

// guess: factory template name, as in include/w211_camera_registration.h
template <class T>
ICamera* CreateCamera(ICameraManager* pManager)
{
    return new T(pManager);
}

template ICamera* CreateCamera<CBaseAnimatingCamera>(ICameraManager* pManager); // client.dll:0x811580 (241 B)
template ICamera* CreateCamera<CSimpleCamera>(ICameraManager* pManager);        // client.dll:0x816a20 (251 B)
