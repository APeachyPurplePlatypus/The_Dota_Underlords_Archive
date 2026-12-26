#pragma once
// src: build 552 libmaterialsystem2.dylib CMaterial2 (RTTI verified); the material resource, reached through an HMaterial.
// The slots without a name are named by their number only.

#include "../resource_strong_handle.h"

class CUtlString;
struct CUtlStringToken; // tier1_containers.h

class IMaterial2 {
public:
    virtual void MatSlot0() = 0;
    virtual void MatSlot1() = 0;
    virtual void MatSlot2() = 0;
    virtual void MatSlot3() = 0;
    virtual bool IsLoaded() const = 0; // slot 4 (+0x20) guess: name; client.dll:0x8b6b85 uses the material only when it is true
    virtual void MatSlot5() = 0;
    // The attributes of the material by name; false and no change of the value without the attribute. guess: names;
    // client.dll:0x743cf0
    virtual bool GetBoolAttribute(bool* pValue, CUtlStringToken name) const = 0;         // slot 6 (+0x30)
    virtual bool GetIntAttribute(int* pValue, CUtlStringToken name) const = 0;           // slot 7 (+0x38)
    virtual void MatSlot8() = 0;
    virtual bool GetStringAttribute(CUtlString* pValue, CUtlStringToken name) const = 0; // slot 9 (+0x48)
    virtual void MatSlot10() = 0;
    virtual void MatSlot11() = 0;
    virtual void MatSlot12() = 0;
    virtual void MatSlot13() = 0;
    // slot 14 (+0x70) guess: name. The texture that stands for the material. src: client.dll:0x8b6bad
    virtual CWeakHandle<InfoForResourceTypeCTextureBase> GetRepresentativeTexture() const = 0;
    virtual void MatSlot15() = 0;
    virtual void MatSlot16() = 0;
    virtual void MatSlot17() = 0;
    // slot 18 (+0x90) guess: names. The size of the texture that stands for the material (its attribute 0x5d700411), or the
    // default size without one; at least 1 when bAtLeastOne is set. src: client.dll:0x89e3c1
    virtual void GetRepresentativeTextureSize(int* pWidth, int* pHeight, int nDefaultWidth, int nDefaultHeight, bool bAtLeastOne) const = 0;
};

// The material of a handle, null while the resource has no data (expanded at client.dll:0x89e391). guess: name
inline const IMaterial2* GetMaterialData(const CWeakHandle<InfoForResourceTypeIMaterial2>& hMaterial) {
    const ResourceHandle_t hBinding = hMaterial.m_pBinding;
    return (hBinding && hBinding->m_nRefCount > 0) ? static_cast<const IMaterial2*>(hBinding->m_pData) : nullptr;
}
