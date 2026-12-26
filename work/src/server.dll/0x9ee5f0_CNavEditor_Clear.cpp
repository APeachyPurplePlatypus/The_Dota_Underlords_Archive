// src: RTTI (.?AVCNavEditor@@), str "C:\buildworker\dac_rel_win64\build\src\game\server\nav_edit.cpp" (lines 0x1c0, 0x1eb);
//      server.dll:0x9ee480 (158 B), server.dll:0x9ee5f0 (161 B)
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

#include <stddef.h>
#include <stdint.h>
#include "source2/tier0_fastmutex.h"

// volatile: CThreadFastMutex global lock in nav_edit.cpp
extern volatile CThreadFastMutex g_NavEditMutex;

struct CNavEditor {
    uint64_t m_aFields00[9];
    void* m_pSelectedArea;
    uint64_t m_aFields50[2];
    void* m_pMarkedArea;
    void* m_pMarkedLadder;
    void* m_pLastSelectedArea;
    int32_t m_nEditMode;

    void ClearSelection(); // src: server.dll:0x9ee5f0 (161 B)
    void ClearMarked();    // src: server.dll:0x9ee480 (158 B)
};
static_assert(offsetof(CNavEditor, m_pSelectedArea) == 0x48, "m_pSelectedArea");
static_assert(offsetof(CNavEditor, m_pMarkedArea) == 0x60, "m_pMarkedArea");
static_assert(offsetof(CNavEditor, m_pMarkedLadder) == 0x68, "m_pMarkedLadder");
static_assert(offsetof(CNavEditor, m_pLastSelectedArea) == 0x70, "m_pLastSelectedArea");
static_assert(offsetof(CNavEditor, m_nEditMode) == 0x78, "m_nEditMode");

void CNavEditor::ClearSelection() {
    // volatile: CThreadFastMutex lock guard
    CAutoLockT<volatile CThreadFastMutex> lock(g_NavEditMutex, "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\nav_edit.cpp", 0x1eb);
    m_pSelectedArea = nullptr;
    m_nEditMode = 4;
    m_pLastSelectedArea = nullptr;
}

void CNavEditor::ClearMarked() {
    // volatile: CThreadFastMutex lock guard
    CAutoLockT<volatile CThreadFastMutex> lock(g_NavEditMutex, "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\nav_edit.cpp", 0x1c0);
    m_pLastSelectedArea = nullptr;
    m_pMarkedArea = nullptr;
    m_pMarkedLadder = nullptr;
}
