// src: guess - mesh position attribute beside the mesh_calculate_curvature settings.
// The "position" and empty strings are set by CUtlString::Set. The registered
// destructor frees them in reverse order (client 0xc881c0, host 0x2cc7b0,
// server 0xc4a0d0). Scalar names and the split of paired zero stores are inferred.
#include "source2/tier1/utlstring.h"

struct MeshAttributeDesc_t {
    CUtlString m_Name;
    CUtlString m_Semantic;
    int m_nSemanticIndex;
    int m_nOffset;
    int m_nComponents;
    bool m_bNormalized;
    bool m_bIndexed;
    int m_nFormat;
};

MeshAttributeDesc_t g_MeshPositionAttribute = { "position", "", 0, 0, 3, false, false, 42 };
