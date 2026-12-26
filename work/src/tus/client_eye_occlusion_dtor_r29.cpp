// src: RTTI (.?AVIGenericInterface@@ at client.dll:0xd080e8, .?AVCSceneObject@@ at client.dll:0xd080f8)
// client.dll:0x7d20a0 (472 B, build 552) - eye occlusion CSceneObject subclass destructor
// Releases 3 render-target CStrongHandles (+0x448/+0x440/+0x438), CUtlVector (+0x420), and unregisters from scene system

#include <stddef.h>
#include <stdint.h>

#include "source2/interfaces/iscenesystem.h"
#include "source2/resource_strong_handle.h"
#include "source2/tier1/utlvector.h"

class IGenericInterface {
public:
    virtual ~IGenericInterface() {}
};

class CSceneObject : public IGenericInterface {
public:
    ~CSceneObject() {
        g_pSceneSystem->ShutdownSceneObject(this);
    }

    uint64_t m_nField08[131]; // +0x08..+0x41f
};
static_assert(sizeof(CSceneObject) == 0x420, "CSceneObject");

class __declspec(novtable) CEyeOcclusionSceneObjectDtor : public CSceneObject {
public:
    ~CEyeOcclusionSceneObjectDtor();

    CUtlVector<uint8_t> m_Extra;                                  // +0x420
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hRT;         // +0x438
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hDS;         // +0x440
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hPingPongRT; // +0x448
};
static_assert(offsetof(CEyeOcclusionSceneObjectDtor, m_Extra) == 0x420, "m_Extra");
static_assert(offsetof(CEyeOcclusionSceneObjectDtor, m_hRT) == 0x438, "m_hRT");
static_assert(offsetof(CEyeOcclusionSceneObjectDtor, m_hDS) == 0x440, "m_hDS");
static_assert(offsetof(CEyeOcclusionSceneObjectDtor, m_hPingPongRT) == 0x448, "m_hPingPongRT");

CEyeOcclusionSceneObjectDtor::~CEyeOcclusionSceneObjectDtor() {
}
