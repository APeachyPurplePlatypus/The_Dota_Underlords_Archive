// src: guess - dynamic initializer for global table with atexit destructor (host.dll:0x001720, 184 B)
#include <stdint.h>
#include <stdlib.h>

extern "C" {
    void __cdecl BlockPool_ctor_2a4180(void* self, int nInitBlocks, int nGrowSize);
    void __cdecl SymbolTable_ctor_2a3a50(void* self, int nGrowSize, int nInitSize, bool bCaseInsensitive);
    void __cdecl AtexitDtor_2cbbc0();
}

struct GlobalTableEntry {
    uint32_t m_nFlags;
    uint32_t m_nValue;
};

extern GlobalTableEntry* g_tableEntries_39a540;
extern int g_tableCount_39a548;
extern alignas(16) int64_t g_bias_39a560[2];
extern int g_state_39a570;
extern void* g_ptr_39a578;
extern void* g_ptr_39a580;
extern uint8_t g_pool_39a590[0x30];
extern uint8_t g_symtbl_39a5c0[0x80];
extern int g_vecSize_39a640;
extern void* g_vecMem_39a648;
extern int64_t g_vecAlloc_39a650;
extern int g_vecFlags_39a658;

// src: guess - dynamic initializer for global table (host.dll:0x001720, 184 B)
void __cdecl InitGlobalTable_001720() {
    for (int i = 0; i < g_tableCount_39a548; ++i) {
        g_tableEntries_39a540[i].m_nFlags = 0x80000000u;
    }
    g_state_39a570 = 0;
    g_ptr_39a578 = nullptr;
    g_ptr_39a580 = nullptr;
    BlockPool_ctor_2a4180(g_pool_39a590, 8, 0x800);
    g_bias_39a560[0] = -32;
    g_bias_39a560[1] = -40;
    SymbolTable_ctor_2a3a50(g_symtbl_39a5c0, 0, 16, true);
    g_vecSize_39a640 = 0;
    g_vecMem_39a648 = nullptr;
    g_vecAlloc_39a650 = 0;
    g_vecFlags_39a658 = 0;
    atexit(&AtexitDtor_2cbbc0);
}
