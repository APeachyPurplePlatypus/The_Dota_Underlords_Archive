// src: RTTI .?AVCBaseRecipeComponent@CEconTool_ItemDynamicRecipe@@;
//      server.dll:0x9c2d80 (166 B), twin client.dll:0x91b160 (166 B).
// Canonical game recipe: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"
#include "source2/utlbuffer_char_ops_g17.h"

void __cdecl operator delete(void* pMem, size_t nSize) noexcept;

extern template CUtlVector<OwnedMemPair16_t>::~CUtlVector();

class CEconTool_ItemDynamicRecipe {
public:
    class CBaseRecipeComponent {
    public:
        CBaseRecipeComponent();
        virtual ~CBaseRecipeComponent();

        uint64_t m_ullHeader08;                                // +0x08
        uint64_t m_ullHeader10;                                // +0x10
        CUtlVector<uint64_t, CUtlMemory<uint64_t, int>> m_vecEntries; // +0x18..+0x2f
        uint64_t m_ullMiddle30;                                // +0x30
        uint64_t m_ullMiddle38;                                // +0x38
        uint64_t m_ullMiddle40;                                // +0x40
        CUtlVector<OwnedMemPair16_t> m_vecOwnedPairs;          // +0x48..+0x5f
        uint64_t m_ullTail60;                                  // +0x60..+0x67
    };
};
static_assert(offsetof(CEconTool_ItemDynamicRecipe::CBaseRecipeComponent, m_vecEntries) == 0x18, "m_vecEntries");
static_assert(offsetof(CEconTool_ItemDynamicRecipe::CBaseRecipeComponent, m_vecOwnedPairs) == 0x48, "m_vecOwnedPairs");
static_assert(sizeof(CEconTool_ItemDynamicRecipe::CBaseRecipeComponent) == 0x68, "CBaseRecipeComponent size");

CEconTool_ItemDynamicRecipe::CBaseRecipeComponent::CBaseRecipeComponent() {}

CEconTool_ItemDynamicRecipe::CBaseRecipeComponent::~CBaseRecipeComponent() {}
