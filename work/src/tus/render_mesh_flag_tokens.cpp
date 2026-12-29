// src: str "m_bUseShadowFastPath".."m_bHasCullingData" (host.dll:0x2e6f88..0x2e70d8),
//      imp:vstdlib.dll!RegisterStringToken, MurmurHash2 (host.dll:0x2a1a80).
// Static dynamic initializer for the 12-entry render mesh scene-object boolean flag table:
//   - host.dll:0x002ad0 (907 B)
//   - server.dll:0x0943e0 (907 B)
//   - client.dll:0x064860 (907 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#include <stdint.h>

extern bool g_bRegisterStringTokens; // src: host.dll:0x3a8f9c
extern uint32_t MakeStringToken(const char* pszString, uint32_t nSeed); // src: host.dll:0x2a1a80
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszString, bool bCaseSensitive, bool bStore); // src: imp:vstdlib.dll!RegisterStringToken

struct CUtlStringTokenInit { // guess: wrapper for CUtlStringToken dynamic init
    uint32_t m_nHashCode;

    explicit CUtlStringTokenInit(const char* pszString) : m_nHashCode(0) {
        m_nHashCode = MakeStringToken(pszString, 0x31415926u);
        if (g_bRegisterStringTokens) {
            RegisterStringToken(m_nHashCode, pszString, false, true);
        }
    }
};

struct RenderMeshFlagDescriptor_t { // guess: name; stride 0x18 (host.dll:0x3a8e00..0x3a8f18)
    CUtlStringTokenInit m_Token; // +0x00
    const char* m_pszName;       // +0x08
    uint32_t m_nFlag;            // +0x10

    RenderMeshFlagDescriptor_t(const char* pszName, uint32_t nFlag)
        : m_Token(pszName), m_pszName(pszName), m_nFlag(nFlag) {}
};
static_assert(sizeof(RenderMeshFlagDescriptor_t) == 0x18, "RenderMeshFlagDescriptor_t size");

static RenderMeshFlagDescriptor_t s_RenderMeshFlagDescriptors[] = {
    RenderMeshFlagDescriptor_t("m_bUseShadowFastPath", 0x0001u),
    RenderMeshFlagDescriptor_t("m_bUseCompressedNormalTangent", 0x0002u),
    RenderMeshFlagDescriptor_t("m_bIsOccluder", 0x0004u),
    RenderMeshFlagDescriptor_t("m_bIsNotMatchedToMaterial", 0x0008u),
    RenderMeshFlagDescriptor_t("m_bHasBakedLightingFromVertexStream", 0x0010u),
    RenderMeshFlagDescriptor_t("m_bHasBakedLightingFromLightMap", 0x0020u),
    RenderMeshFlagDescriptor_t("m_bHasBakedLightingBasisInVertex", 0x0200u),
    RenderMeshFlagDescriptor_t("m_bCanBatchWithDynamicShaderConstants", 0x0040u),
    RenderMeshFlagDescriptor_t("m_bDrawLast", 0x0080u),
    RenderMeshFlagDescriptor_t("m_bDoNotDrawInFastShadowPath", 0x0400u),
    RenderMeshFlagDescriptor_t("m_bOnlyDrawInFastShadowPath", 0x0800u),
    RenderMeshFlagDescriptor_t("m_bHasCullingData", 0x1000u),
};

const RenderMeshFlagDescriptor_t* GetRenderMeshFlagDescriptors() {
    return s_RenderMeshFlagDescriptors;
}
