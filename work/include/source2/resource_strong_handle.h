#pragma once
// Source 2 resource binding, handle-utils interface and strong resource handle.
// src: public Source 2 SDK (alliedmodders hl2sdk cs2 public/resourcefile/resourcetype.h: ResourceBindingBase_t,
//      ResourceBindingFlags_t, ResourceHandle_t; s2sdk public/resourcesystem/resourcehandle.h: IResourceHandleUtils
//      slot order; resourcesystemtypes.h: ResourceLeakTrackingGroup_t; public/interfaces/interfaces.h:
//      "ResourceHandleUtils001" -> g_pResourceHandleUtils).
// src: str "ResourceHandleUtils001" in the interface tables client.dll:0xcb76c0 -> 0x111bc68 and
//      server.dll:0xc72e30 -> 0x1254368 (the pointer every inline CStrongHandle release reads).
// Behaviour: the 128 B atexit destructors of global handles (client.dll 0xc6ffa0.., server.dll 0xc39050..):
// TRACKLEAKS (0x20) -> slot 4 (binding, 2 = RLTG_STRONGHANDLE, &handle); interlocked decrement of +0x18; re-read,
// zero -> slot 2 (binding); handle cleared. Implementation check: resourcesystem.dll CResourceSystem vtable for the
// IResourceHandleUtils base (+0x30) forwards slots 3/4 to the leak tracker's slots 0/1.

#include <intrin.h>
#include <stdint.h>

enum ResourceBindingFlags_t {
    RESOURCE_BINDING_LOADED = 0x1,
    RESOURCE_BINDING_ERROR = 0x2,
    RESOURCE_BINDING_UNLOADABLE = 0x4,
    RESOURCE_BINDING_PROCEDURAL = 0x8,
    RESOURCE_BINDING_TRACKLEAKS = 0x20,
    RESOURCE_BINDING_IS_ERROR_BINDING_FOR_TYPE = 0x40,
    RESOURCE_BINDING_HAS_EVER_BEEN_LOADED = 0x80,
    RESOURCE_BINDING_ANONYMOUS = 0x100,
};

enum ResourceLeakTrackingGroup_t {
    RLTG_GENERAL_REFERENCE = 0,
    RLTG_MANIFEST_REFERENCE,
    RLTG_STRONGHANDLE,
    RLTG_SCHEMA_REFERENCE,
};

// src: public SDK tier0/threadtools.h CInterlockedIntT<int> (volatile value, interlocked decrement, plain read)
class CInterlockedInt {
public:
    int operator++() { return _InterlockedIncrement(&m_value); }
    int operator--() { return _InterlockedDecrement(&m_value); }
    operator int() const { return m_value; }

    volatile long m_value; // volatile: public SDK tier0/threadtools.h CInterlockedIntT; client.dll:0x8aa844 decrements and reads it again
};

struct ResourceNameInfo_t;
typedef const ResourceNameInfo_t* ResourceNameHandle_t;
typedef uint16_t LoadingResourceIndex_t;
typedef char ResourceTypeIndex_t;
typedef uint32_t ExtRefIndex_t;

struct ResourceBindingBase_t {
    void* m_pData;                              // +0x00
    ResourceNameHandle_t m_Name;                // +0x08
    uint16_t m_nFlags;                          // +0x10 ResourceBindingFlags_t (0x20 tested before release)
    uint16_t m_nReloadCounter;                  // +0x12
    ResourceTypeIndex_t m_nTypeIndex;           // +0x14
    LoadingResourceIndex_t m_nLoadingResource;  // +0x16
    mutable CInterlockedInt m_nRefCount;        // +0x18 (lock dec through a const handle)
    ExtRefIndex_t m_nExtRefHandle;              // +0x1c
};
static_assert(sizeof(ResourceBindingBase_t) == 0x20, "ResourceBindingBase_t size");

typedef const ResourceBindingBase_t* ResourceHandle_t;

struct CResourceName;
typedef uint64_t ResourceId_t;
typedef uint64_t ResourceType_t; // up to eight characters, the first one lowest; client.dll:0xa53b00 returns the five of "vpost", 0x6e85c8, 0x260f26 and 0x260f42 compare 64 bits
enum ResourceStatus_t {
    RESOURCE_STATUS_UNKNOWN = 0,
    RESOURCE_STATUS_KNOWN_BUT_NOT_RESIDENT,
    RESOURCE_STATUS_PARTIALLY_RESIDENT,
    RESOURCE_STATUS_RESIDENT,
};

class IResourceHandleUtils {
public:
    virtual ResourceHandle_t FindOrRegisterResourceByName(const CResourceName& name) = 0;                                   // slot 0
    virtual ResourceHandle_t FindResourceById(ResourceId_t id, ResourceType_t nType) = 0;                                    // slot 1
    virtual void DeleteResource(ResourceHandle_t hResource) = 0;                                                             // slot 2
    virtual void ResourceReferenceLeakTracking_AddRef(ResourceHandle_t hResource, ResourceLeakTrackingGroup_t eGroup, uintptr_t nContext) = 0;   // slot 3
    virtual void ResourceReferenceLeakTracking_Release(ResourceHandle_t hResource, ResourceLeakTrackingGroup_t eGroup, uintptr_t nContext) = 0;  // slot 4
    virtual void ResourceReferenceLeakTracking_ReportReferences(ResourceHandle_t hResource) = 0;                            // slot 5
    virtual ResourceStatus_t GetResourceStatus(ResourceHandle_t hResource) = 0;                                              // slot 6
    virtual ResourceType_t GetResourceHandleType(ResourceHandle_t hResource) = 0;                                            // slot 7
};

extern IResourceHandleUtils* g_pResourceHandleUtils; // src: client.dll:0x111bc68, server.dll:0x1254368

// Resource-type tags of the handles (opaque; names from the Source 2 InfoForResourceType<T> convention).
struct InfoForResourceTypeIMaterial2;
struct InfoForResourceTypeCTextureBase;
struct InfoForResourceTypeIParticleSystemDefinition;

// Names a resource without holding a reference (public Source 2 SDK resourcehandle.h CWeakHandle).
template <class T>
class CWeakHandle {
public:
    CWeakHandle() : m_pBinding(nullptr) {}
    CWeakHandle(ResourceHandle_t hResource) : m_pBinding(hResource) {}
    CWeakHandle(const CWeakHandle& other) : m_pBinding(other.m_pBinding) {}

    ResourceHandle_t m_pBinding;
};

template <class T>
class CStrongHandle {
public:
    CStrongHandle() : m_pBinding(nullptr) {} // server.dll:0x3f604e..0x3f6060 (four members, one store each)
    CStrongHandle(const CWeakHandle<T>& hResource) : m_pBinding(hResource.m_pBinding) // expanded at client.dll:0x8aa77c
    {
        if (m_pBinding) {
            if (m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_AddRef(m_pBinding, RLTG_STRONGHANDLE, (uintptr_t)this);
            ++m_pBinding->m_nRefCount;
        }
    }

    CStrongHandle& operator=(const CWeakHandle<T>& hResource) // expanded at client.dll:0x7fb6b4
    {
        ResourceHandle_t hNew = hResource.m_pBinding;
        Release();
        m_pBinding = hNew;
        if (m_pBinding) {
            if (m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_AddRef(m_pBinding, RLTG_STRONGHANDLE, (uintptr_t)this);
            ++m_pBinding->m_nRefCount;
        }
        return *this;
    }

    ~CStrongHandle() { Release(); }

    void Release() // guess: name; the public SDK's destructor body
    {
        if (m_pBinding && g_pResourceHandleUtils) {
            if (m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(m_pBinding, RLTG_STRONGHANDLE, (uintptr_t)this);
            --m_pBinding->m_nRefCount;
            if (g_pResourceHandleUtils && m_pBinding->m_nRefCount == 0)
                g_pResourceHandleUtils->DeleteResource(m_pBinding);
            m_pBinding = nullptr;
        }
    }

    ResourceHandle_t m_pBinding;
};
