#pragma once
// Something that a loop mode waits for before the game starts, and the form of it that waits for resource manifests.
// src: RTTI .?AVCResourceManifestPrerequisite@@, .?AVIPrerequisite@@ (vtable client.dll:0xd79528)
#include <stdint.h>

#include "tier1/utlvector.h"

class IPrerequisite {
public:
    virtual ~IPrerequisite() {}
    virtual void AddRef();        // slot 1 (+0x08): client.dll:0x2f6f70 guess: name
    virtual void Release();       // slot 2 (+0x10): client.dll:0x2f6fc0, deletes the object with the last reference; guess: name
    virtual int IsReady();        // slot 3 (+0x18)
    virtual const char* GetName(); // slot 4 (+0x20): client.dll:0x2f7050 guess: name; 0x2f6f80 prints it

    int32_t m_nRefCount; // +0x08
};

class CResourceManifestPrerequisite : public IPrerequisite {
public:
    ~CResourceManifestPrerequisite() override; // src: client.dll:0x2f6e40
    int IsReady() override;                    // src: client.dll:0x2f6fe0
    const char* GetName() override;

    // guess: name; expanded in client.dll:0x83db60 and 0x73a2e6
    void AddManifest(void* hManifest) {
        if (hManifest)
            m_vecManifests.AddToTail(hManifest);
    }

    CUtlVector<void*> m_vecManifests; // +0x10
};
static_assert(sizeof(CResourceManifestPrerequisite) == 0x28, "CResourceManifestPrerequisite size");

class IPrerequisiteRegistry { // guess: name
public:
    virtual void RegisterPrerequisite(IPrerequisite* pPrerequisite) = 0; // guess: name
};
