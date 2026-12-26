// src: schema CNavVolumeSphericalShell (sizeof=0x90, scope=navlib, base=CNavVolumeSphere -> CNavVolume);
//      ops dispatcher server.dll:0xbad770 (356 B)
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/navlib_volumes.h"

extern void* operator new(size_t nSize);

struct CSchemaClassBinding;

class CNavVolumeSchemaBase {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0 (+0x00)
    virtual ~CNavVolumeSchemaBase();                      // slot 1 (+0x08)

    CNavVolumeSchemaBase& operator=(const CNavVolumeSchemaBase& rhs); // src: server.dll:0x44d5d0

    CNavMesh* m_pNavMesh;      // +0x08
    uint32_t m_nFlags;         // +0x10
    uint32_t m_nSearchLimit;   // +0x14
    int m_nDebugLevel;         // +0x18
    bool m_bHasFilter;         // +0x1c
    NavAreaFilter_t m_Filter;  // +0x20..+0x78
};
static_assert(sizeof(CNavVolumeSchemaBase) == 0x78, "CNavVolumeSchemaBase size");

class CNavVolumeSphereSchema : public CNavVolumeSchemaBase {
public:
    NavVector3 m_vCenter; // +0x78
    float m_flRadius;     // +0x84
};
static_assert(sizeof(CNavVolumeSphereSchema) == 0x88, "CNavVolumeSphereSchema size");

class CNavVolumeSphericalShellSchema : public CNavVolumeSphereSchema {
public:
    CNavVolumeSphericalShellSchema(
        CNavMesh* pMesh = nullptr,
        uint32_t nFlags = 7,
        const NavVector3& vCenter = g_vNavVec3Origin,
        float flOuterRadius = 0.0f,
        float flInnerRadius = 0.0f); // src: server.dll:0xbad8e0

    float m_flRadiusInner; // +0x88
};
static_assert(offsetof(CNavVolumeSphericalShellSchema, m_flRadiusInner) == 0x88, "m_flRadiusInner");
static_assert(sizeof(CNavVolumeSphericalShellSchema) == 0x90, "CNavVolumeSphericalShellSchema size");

void* CNavVolumeSphericalShell_SchemaClassOps(int nOp, void* pDst, const void* pSrc) {
    switch (nOp) {
    case 1:
        *static_cast<CNavVolumeSphericalShellSchema*>(pDst) =
            *static_cast<const CNavVolumeSphericalShellSchema*>(pSrc);
        return pDst;
    case 2:
        return new CNavVolumeSphericalShellSchema();
    case 3:
        delete static_cast<CNavVolumeSphericalShellSchema*>(pDst);
        return reinterpret_cast<void*>(1);
    case 4:
        return ::new (pDst) CNavVolumeSphericalShellSchema();
    case 5:
        static_cast<CNavVolumeSphericalShellSchema*>(pDst)->~CNavVolumeSphericalShellSchema();
        return reinterpret_cast<void*>(1);
    case 6:
        return static_cast<CNavVolumeSphericalShellSchema*>(pDst)->Schema_DynamicBinding();
    default:
        return nullptr;
    }
}
