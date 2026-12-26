#pragma once
// src: host.dll:0x1e42b0 (CResourceManifestPrerequisite::IsReady, 108B),
//      host.dll:0x1e4630..0x1e4724 (CResourceManifestPrerequisite::~CResourceManifestPrerequisite, 244B x3, 7 chunks);
//      RTTI (.?AVCResourceManifestPrerequisite@@ vtable 0x33d2e0, base .?AVIPrerequisite@@ vtable 0x33d318)
// Reconstructed Source 2 header: host_resource_manifest.h (standalone host/3-DLL prerequisite header).

#include <stddef.h>
#include <stdint.h>

#include "tier1/kv3.h"

class IResourceSystemManifest {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual bool IsResourceManifestLoaded(void* hManifest) = 0; // +0xd0 (slot 26)
    virtual void DestroyResourceManifest(void* hManifest) = 0;  // +0xd8 (slot 27)
};

extern IResourceSystemManifest* g_pResourceSystemManifest; // src: host.dll:0x3a7da0

// src: RTTI .?AVIPrerequisite@@ (host.dll vtable 0x33d318)
class IPrerequisite {
public:
    virtual ~IPrerequisite() {}
    void* m_pReserved08; // +0x08
};
static_assert(sizeof(IPrerequisite) == 0x10, "IPrerequisite size");

// src: RTTI .?AVCResourceManifestPrerequisite@@ (host.dll:0x1e42b0, 0x1e4630)
class CResourceManifestPrerequisite : public IPrerequisite {
public:
    virtual ~CResourceManifestPrerequisite(); // src: host.dll:0x1e4630 (244B x3, 7 chunks)

    CUtlVectorKV3<void*> m_vecManifests; // +0x10..+0x28

    int IsReady(); // src: host.dll:0x1e42b0 (108B)
};
static_assert(offsetof(CResourceManifestPrerequisite, m_vecManifests) == 0x10, "CResourceManifestPrerequisite::m_vecManifests");
static_assert(sizeof(CResourceManifestPrerequisite) == 0x28, "CResourceManifestPrerequisite size");
