#pragma once
// src: disasm (client.dll:0x892750, 0x943360, 0x947470)
// Client zero-filler hierarchy depth helper and schema dispatch wrappers.

#include <stdint.h>

int32_t ComputeClientHierarchyParentDepth(int32_t nNodeIndex,
                                          const int32_t* pParentIndices); // src: client.dll:0x892750

class CClientSchemaDispatchA {
public:
    void InvokeWithContext(void* pArg1, void* pArg2, void* pArg3, void* pContext); // src: client.dll:0x943380
    void InvokeDefault(void* pArg1, void* pArg2, void* pArg3);                     // src: client.dll:0x943360
};

class CClientSchemaDispatchB {
public:
    void InvokeWithContext(void* pArg1, void* pArg2, void* pArg3, void* pContext); // src: client.dll:0x947490
    void InvokeDefault(void* pArg1, void* pArg2, void* pArg3);                     // src: client.dll:0x947470
};
