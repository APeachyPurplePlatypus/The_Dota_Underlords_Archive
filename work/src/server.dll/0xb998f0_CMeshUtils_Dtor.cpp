// src: str "meshUtilsKeyValues" (ctor 0xb99840); guess - CMeshUtils::~CMeshUtils() (server.dll:0xb998f0)
#include <stdint.h>
#include "source2/tier1/keyvalues.h"
#include "source2/tier1/utlvector.h"

#pragma pack(push, 1)
struct CMeshUtilsKeyValuesHolder {
    uint8_t m_nTag;         // +0x00
    KeyValues m_KeyValues;  // +0x01..+0x14
};
#pragma pack(pop)
static_assert(sizeof(CMeshUtilsKeyValuesHolder) == 0x15, "CMeshUtilsKeyValuesHolder size");

class CMeshUtils {
public:
    ~CMeshUtils();
    void Cleanup(); // src: server.dll:0xb999d0

    void* m_pVertices;                      // +0x00
    void* m_pMaterials;                     // +0x08
    void* m_pIndices;                       // +0x10
    int32_t m_nVertexCount;                 // +0x18
    int32_t m_nVertexStride;                // +0x1c
    int32_t m_nMaterialCount;               // +0x20
    int32_t m_nIndexCount;                  // +0x24
    CUtlVector<int> m_vecTriangleMaterials; // +0x28..+0x3f
    CUtlVector<int> m_vecSurfaceProps;      // +0x40..+0x57
    bool m_bHasVertexNormals;               // +0x58
    char m_szName[260];                     // +0x59..+0x15c
    void* m_pCollisionData;                 // +0x160
    int32_t m_nUniqueId;                    // +0x168
    uint16_t m_nMeshFlags;                  // +0x16c
    void* m_pPhysicsShape;                  // +0x170
    void* m_pUserData;                      // +0x178
    CMeshUtilsKeyValuesHolder m_KeyValues;  // +0x180..+0x194
    float m_flScale;                        // +0x198
    void* m_pExtraData;                     // +0x1a0
    bool m_bOwnsArrays;                     // +0x1a8
};

static_assert(offsetof(CMeshUtils, m_vecTriangleMaterials) == 0x28, "m_vecTriangleMaterials offset");
static_assert(offsetof(CMeshUtils, m_vecSurfaceProps) == 0x40, "m_vecSurfaceProps offset");
static_assert(offsetof(CMeshUtils, m_KeyValues) == 0x180, "m_KeyValues offset");
static_assert(offsetof(CMeshUtils, m_flScale) == 0x198, "m_flScale offset");
static_assert(offsetof(CMeshUtils, m_bOwnsArrays) == 0x1a8, "m_bOwnsArrays offset");

CMeshUtils::~CMeshUtils() {
    Cleanup();
}
