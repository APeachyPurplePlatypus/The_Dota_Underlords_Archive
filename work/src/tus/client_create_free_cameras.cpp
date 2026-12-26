// src: client.dll, the factory of the camera registration 0x045fb0 (camera_free). Area game.
#include "source2/client_free_camera.h"

// guess: factory template name, as in work/src/client.dll/0x811580_CreateCamera_instances.cpp
template <class T>
ICamera* CreateCamera(ICameraManager* pManager) {
    return new T(pManager);
}

template ICamera* CreateCamera<CFreeCamera>(ICameraManager* pManager); // client.dll:0x8118c0
