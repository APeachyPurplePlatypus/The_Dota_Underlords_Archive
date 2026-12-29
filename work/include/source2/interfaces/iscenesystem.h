#pragma once
// src: build 552 libscenesystem.dylib CSceneSystem (162 slots, RTTI verified) ("SceneSystem_002"); g_pSceneSystem = client.dll:0x111bd68.
//      Named slots were read in the implementing module and compared with their call sites in client.dll (45, 75, 104 and 106: call sites only).
//      THE single definition of the interface for the client: nine headers and seven sources had private ones.
// The slots without a name are named by their number only.

#include <functional>
#include <stdint.h>
#include "iapp_system.h"

class IRenderDevice;
class IRenderContext;
class ISceneObjectDesc;
class ISceneWorld;
class CSceneObject;      // scene_object.h
class CSceneLightObject;
class Vector;
class QAngle;
struct CUtlStringToken;
struct RenderVertexBinding_t; // guess: name
struct RenderIndexBinding_t;  // guess: name

template <class T>
class CWeakHandle; // resource_strong_handle.h
struct InfoForResourceTypeIMaterial2;
typedef CWeakHandle<InfoForResourceTypeIMaterial2> HMaterial;

// 8-byte non-aggregate handle wrapper returned via hidden sret on MSVC x64 (verified client.dll:0x748fcc & libscenesystem.dylib:0x118ed0)
struct SceneDefaultHandle_t {
    void* m_pHandle;
    SceneDefaultHandle_t() : m_pHandle(nullptr) {}
    explicit SceneDefaultHandle_t(void* p) : m_pHandle(p) {}
};
static_assert(sizeof(SceneDefaultHandle_t) == 8, "SceneDefaultHandle_t size");

class ISceneView;
struct CRenderAttributes;
using SceneViewFactoryFn = void (*)(ISceneView*, CRenderAttributes*);

// src: guess - client.dll:0x75c960 installs a callback and a thunk that forwards both arguments at 0x778920.
struct SceneViewFactoryCallbacks_t {
    SceneViewFactoryFn m_pfnCreate;
    void (*m_pfnInvoke)(SceneViewFactoryFn, ISceneView*, CRenderAttributes*);
};
static_assert(sizeof(SceneViewFactoryCallbacks_t) == 0x10, "SceneViewFactoryCallbacks_t size");
typedef const SceneViewFactoryCallbacks_t* SceneTemplateViewFactoryDelegate_t;

class ISceneSystem : public IAppSystem {
public:
    virtual void ScnSlot11() = 0;
    virtual CSceneObject* CreateSceneObject(ISceneObjectDesc* pDesc, const char* pszName, ISceneWorld* pWorld, uint32_t nFlags) = 0; // slot 12 (+0x60) guess: name and pszName; asks the description for an object and initialises it
    virtual void ScnSlot13() = 0;
    virtual CSceneObject* CreateMeshSceneObject(ISceneWorld* pWorld, RenderVertexBinding_t* pVertexBinding, RenderIndexBinding_t* pIndexBinding, HMaterial hMaterial, int nVertexCount, int nIndexCount, const Vector& vecMins, const Vector& vecMaxs, int nPrimitiveType, void* pUnknown, bool bUnknown) = 0; // slot 14 (+0x70) guess: names; client.dll:0x89e481. Overload pair 13/14: the other one starts with a description
    virtual void ScnSlot15() = 0;
    virtual void ScnSlot16() = 0;
    virtual void DeleteSceneObject(CSceneObject* pSceneObject) = 0; // slot 17 (+0x88) src: str "virtual void CSceneSystem::DeleteSceneObject(CSceneObject *)"; deletes the attached children first
    virtual void ScnSlot18() = 0;
    virtual void ScnSlot19() = 0;
    virtual void ScnSlot20() = 0;
    virtual void BeginRenderingViews(IRenderDevice* pDevice, bool bUnk) = 0; // slot 21 (+0xa8) src: str "virtual void CSceneSystem::BeginRenderingViews(IRenderDevice *, bool)"
    virtual void ScnSlot22() = 0;
    virtual void ScnSlot23() = 0;
    virtual void ScnSlot24() = 0;
    virtual void ScnSlot25() = 0;
    virtual void FinishRenderingViews(float flTime) = 0; // slot 26 (+0xd0) src: str "virtual void CSceneSystem::FinishRenderingViews(float)"
    virtual void ScnSlot27() = 0;
    virtual void ScnSlot28() = 0;
    virtual void SetObjectBounds(CSceneObject* pSceneObject, const Vector& vecMins, const Vector& vecMaxs) = 0; // slot 29 (+0xe8) guess: name
    virtual void ScnSlot30(CSceneObject* object) = 0; // slot 30 (+0xf0)
    virtual void GetObjectBounds(CSceneObject* pSceneObject, Vector& vecMins, Vector& vecMaxs) = 0; // slot 31 (+0xf8) guess: name
    virtual void ScnSlot32() = 0;
    virtual void ScnSlot33() = 0;
    virtual CSceneLightObject* CreateLight(const void* pLightDesc, ISceneWorld* pWorld, int nFlags) = 0; // slot 34 (+0x110) guess: name; switches on the light type at +0x00 of the description
    virtual CSceneObject* CreateSkyBox(HMaterial hMaterial, ISceneWorld* pWorld) = 0; // slot 35 (+0x118) guess: name; src: str "scenesystem\skybox.cpp", makes a CSceneSkyBoxObject
    virtual CSceneObject* CreateLightProbeVolume(ISceneWorld* pWorld) = 0; // slot 36 (+0x120) guess: name; makes a CSceneLightProbeVolumeObject
    virtual void ScnSlot37() = 0;
    virtual void ScnSlot38() = 0;
    virtual ISceneWorld* CreateSceneWorld(const char* pszName) = 0; // slot 39 (+0x138) guess: name; client.dll:0x2c232b
    virtual void DestroySceneWorld(ISceneWorld* pWorld) = 0; // slot 40 (+0x140) guess: name; null-safe; client.dll:0x2c209d clears the pointer after it
    virtual RenderVertexBinding_t* GetStaticVertexBinding(int nType) = 0; // slot 41 (+0x148) guess: names; returns [this+0x5ba0+8*nType]
    virtual RenderIndexBinding_t* GetStaticIndexBinding(int nType) = 0; // slot 42 (+0x150) guess: names; returns [this+0x5b68+8*nType]
    virtual void* GetStaticShaderBinding(int nType, int nVariant) = 0; // slot 43 (+0x158) guess: name; returns [this+0x5be0+40*nType+8*nVariant]
    virtual void ScnSlot44() = 0;
    virtual SceneDefaultHandle_t GetDefaultSceneResource(int nIndex) = 0; // slot 45 (+0x168) guess: name; returns this+0x5ef8[nIndex] via sret
    virtual void ScnSlot46() = 0;
    virtual void ScnSlot47() = 0;
    virtual void* GetDefaultLayerResource(int nType) = 0; // slot 48 (+0x180) guess: name; returns &[this+0x5eb0+24*nType]
    virtual void ScnSlot49() = 0;
    virtual void ScnSlot50() = 0;
    virtual void ScnSlot51() = 0;
    virtual void ScnSlot52() = 0;
    virtual void ScnSlot53() = 0;
    virtual void ScnSlot54() = 0;
    virtual void ScnSlot55() = 0;
    virtual void ScnSlot56() = 0;
    virtual void ScnSlot57() = 0;
    virtual void ScnSlot58() = 0;
    virtual void ScnSlot59() = 0;
    virtual void ScnSlot60() = 0;
    virtual void ScnSlot61() = 0;
    virtual void ScnSlot62() = 0;
    virtual void ScnSlot63() = 0;
    virtual void ScnSlot64() = 0;
    virtual void ScnSlot65() = 0;
    virtual void ScnSlot66() = 0;
    virtual void ScnSlot67() = 0;
    virtual void ScnSlot68() = 0;
    virtual void ScnSlot69() = 0;
    virtual void ScnSlot70() = 0;
    virtual void ScnSlot71() = 0;
    virtual void ScnSlot72() = 0;
    virtual void ScnSlot73() = 0;
    virtual void ScnSlot74() = 0;
    virtual uint32_t GetSceneFrameCounter() = 0; // slot 75 (+0x258) guess: name; returns dword [this+0x5b60]
    virtual void BindTransformSlot(IRenderContext* pRenderContext, int nSlot, uint32_t nTransform) = 0; // slot 76 (+0x260) guess: name; binds the instance stream at 4*nTransform
    virtual void ScnSlot77() = 0;
    virtual void ScnSlot78() = 0;
    virtual void ScnSlot79() = 0;
    virtual void ScnSlot80() = 0;
    virtual void ScnSlot81() = 0;
    virtual void ScnSlot82() = 0;
    virtual void ScnSlot83() = 0;
    virtual void SetSceneObjectLayer(CSceneObject* pSceneObject, const CUtlStringToken& nLayer) = 0; // slot 84 (+0x2a0) guess: name; client.dll:0x849e23
    virtual void ScnSlot85() = 0;
    virtual void ScnSlot86() = 0;
    virtual void ScnSlot87() = 0;
    virtual int GetSceneObjectTypeID(const char* pszTypeName) = 0; // slot 88 (+0x2c0) guess: name; one byte per type name, client.dll:0x82515e
    virtual void SetSceneObjectTypeID(CSceneObject* pSceneObject, uint8_t nTypeID) = 0; // slot 89 (+0x2c8) guess: name; stores the byte at +0x33 of the object
    virtual void ScnSlot90() = 0;
    virtual void ScnSlot91() = 0;
    virtual void InitSceneObject(CSceneObject* pSceneObject) = 0; // slot 92 (+0x2e0) guess: name; called by the constructor of CSceneObject
    virtual void ShutdownSceneObject(CSceneObject* pSceneObject) = 0; // slot 93 (+0x2e8) guess: name; called by the destructor of CSceneObject
    virtual void ScnSlot94() = 0;
    virtual void ScnSlot95() = 0;
    virtual void ScnSlot96() = 0;
    virtual void ScnSlot97() = 0;
    virtual void ScnSlot98() = 0;
    virtual void ScnSlot99() = 0;
    virtual void ScnSlot100() = 0;
    virtual void ScnSlot101() = 0;
    virtual void ScnSlot102() = 0;
    virtual void ScnSlot103() = 0;
    virtual void InstallTemplateViewFactory(const char* pszName, SceneTemplateViewFactoryDelegate_t pDelegate) = 0; // slot 104 (+0x340) src: str "virtual void CSceneSystem::InstallTemplateViewFactory(const char *, SceneTemplateViewFactoryDelegate_t)"
    virtual void ScnSlot105() = 0;
    virtual void QueueUpdate(const std::function<void()>& update) = 0; // slot 106 (+0x350) guess: name; client.dll:0x27d49f
    virtual void ScnSlot107() = 0;
    virtual void ScnSlot108() = 0;
    virtual void ScnSlot109() = 0;
    virtual void ScnSlot110() = 0;
    virtual void ScnSlot111() = 0;
    virtual void ScnSlot112() = 0;
    virtual void AllocateExtraData(CSceneObject* pSceneObject) = 0; // slot 113 (+0x388) guess: name; fills the pointer at +0x78 when it is null, client.dll:0x7c03e9
    virtual void ScnSlot114() = 0;
    virtual void ScnSlot115(CSceneObject* object) = 0; // slot 115 (+0x398)
    virtual void ScnSlot116() = 0;
    virtual void ScnSlot117() = 0;
    virtual void ScnSlot118() = 0;
    virtual void ScnSlot119() = 0;
    virtual void SetViewMask(CSceneObject* object, int mask) = 0; // slot 120 (+0x3c0) guess: name; client.dll:0x2822e1
    virtual void ScnSlot121() = 0;
    virtual void ScnSlot122() = 0;
    virtual void ScnSlot123() = 0;
    virtual void UpdateSceneObjectRenderState(CSceneObject* pSceneObject) = 0; // slot 124 (+0x3e0) guess: name; walks the children list of the extra data
    virtual void ScnSlot125() = 0;
    virtual void SetSceneObjectLightGroup(CSceneObject* pSceneObject, CUtlStringToken nLightGroup) = 0; // slot 126 (+0x3f0) guess: name; stores the token at +0x450 of the extra data, client.dll:0x7440c1
    virtual void ScnSlot127() = 0;
    virtual void ScnSlot128() = 0;
    virtual void UpdateSceneObjectFlags(CSceneObject* pSceneObject) = 0; // slot 129 (+0x408) guess: name; sceneobject_methods.cpp, called after a change of the flags at +0x90
    virtual void ScnSlot130() = 0;
    virtual float GetCurrentTime() = 0; // slot 131 (+0x418) guess: name; returns [this+0x5930]
    virtual void ScnSlot132() = 0;
    virtual void ScnSlot133() = 0;
    virtual uint8_t GetSceneObjectTypeFlag(const CSceneObject* pSceneObject) = 0; // slot 134 (+0x430) guess: name; returns [this+0x70f8+type id of the object]
    virtual void ScnSlot135() = 0;
    virtual void ScnSlot136() = 0;
    virtual void ScnSlot137() = 0;
    virtual void ScnSlot138() = 0;
    virtual bool IsCubemapFogEnabled() = 0; // slot 139 (+0x458) guess: name; client.dll:0x2724f2 (CEnvCubemapFogSystem)
    virtual void ScnSlot140() = 0;
    virtual void ScnSlot141() = 0;
    virtual void ScnSlot142() = 0;
    virtual void ScnSlot143() = 0;
    virtual void ScnSlot144() = 0;
    virtual void ScnSlot145() = 0;
    virtual void ScnSlot146() = 0;
    virtual void ScnSlot147() = 0;
    virtual void ScnSlot148() = 0;
    virtual void ScnSlot149() = 0;
    virtual void ScnSlot150() = 0;
    virtual void ScnSlot151() = 0;
    virtual void ScnSlot152() = 0;
    virtual void ScnSlot153() = 0;
    virtual uint32_t AddCullingBox(ISceneWorld* pWorld, int nMode, const Vector& vecOrigin, const QAngle& angRotation, Vector vecSize) = 0; // slot 154 (+0x4d0) guess: name; client.dll:0x28c1b9 (C_InfoVisibilityBox)
    virtual void RemoveCullingBox(ISceneWorld* pWorld, uint32_t nBox) = 0; // slot 155 (+0x4d8) guess: name; client.dll:0x28c211
};

extern ISceneSystem* g_pSceneSystem; // src: client.dll:0x111bd68
