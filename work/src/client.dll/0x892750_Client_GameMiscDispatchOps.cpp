// src: disasm (client.dll:0x892750, 0x943360, 0x947470)
// Client zero-filler hierarchy depth helper and schema dispatch wrappers.

#include "source2/client_game_misc_dispatch_ops.h"

int32_t ComputeClientHierarchyParentDepth(int32_t nNodeIndex, const int32_t* pParentIndices) {
    int32_t nParent = pParentIndices[nNodeIndex];
    if (nParent == -1) {
        return 0;
    }
    return ComputeClientHierarchyParentDepth(nParent, pParentIndices) + 1;
}

void CClientSchemaDispatchA::InvokeDefault(void* pArg1, void* pArg2, void* pArg3) {
    InvokeWithContext(pArg1, pArg2, pArg3, nullptr);
}

void CClientSchemaDispatchB::InvokeDefault(void* pArg1, void* pArg2, void* pArg3) {
    InvokeWithContext(pArg1, pArg2, pArg3, nullptr);
}
