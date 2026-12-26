// src: RTTI (.?AVCGlobalState@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!g_pMemAlloc);
//      reads work/include/source2/server_global_state.h & tier0_memalloc.h read-only.
// Reconstructed Source 2 server CGlobalState methods (4 RVAs / 343 B):
//   GetIndex (0x864d80, 111 B), GetMapName (0x864e20, 66 B),
//   GetGlobalName (0x864e70, 65 B), Reset (0x864f70, 101 B).
// The implicit deleting destructor (0x864a90, 203 B) does not match yet, see work/notes/PARKED.md.
// The four methods override IGlobalEntityMgr (+0x10), so their this pointer is the interface.
// Compiler: MSVC 14.29.30148, profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_global_state.h"

// server.dll:0x864d80 (111 B)
int32_t CGlobalState::GetIndex(const char* pszGlobalName) {
    CGlobalStateSymbol sym = m_NameList.Find(pszGlobalName);
    if (sym.m_nId != 0xFFFFu) {
        for (int32_t i = m_List.Count() - 1; i >= 0; --i) {
            if (m_List[i].m_Name == sym.m_nId) {
                return i;
            }
        }
    }
    return -1;
}

// server.dll:0x864e20 (66 B)
const char* CGlobalState::GetMapName(int32_t nIndex) {
    if (nIndex >= 0 && nIndex < m_List.Count()) {
        CGlobalStateSymbol sym;
        sym.m_nId = m_List[nIndex].m_LevelName;
        return m_NameList.String(sym);
    }
    return nullptr;
}

// server.dll:0x864e70 (65 B)
const char* CGlobalState::GetGlobalName(int32_t nIndex) {
    if (nIndex >= 0 && nIndex < m_List.Count()) {
        CGlobalStateSymbol sym;
        sym.m_nId = m_List[nIndex].m_Name;
        return m_NameList.String(sym);
    }
    return nullptr;
}

// server.dll:0x864f70 (101 B)
void CGlobalState::Reset() {
    m_List.Purge();
    m_NameList.RemoveAll();
    ++g_nGlobalStateChangeCount;
}

// src: public SDK globalstate.cpp `static CGlobalState gGlobalState`. The class declares no destructor: the shipped
// scalar deleting destructor server.dll:0x864a90 (203 B) stores no CGlobalState vtable, so it is the implicit one.
static CGlobalState gGlobalState;
