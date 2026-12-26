// src: RTTI (.?AVCNavEditor@@), str "C:\buildworker\dac_rel_win64\build\src\game\server\nav_edit.cpp"
//      (lines 0x1b8, 0x1ae, 0x1ca, 0x22c), str "Validating navmesh\n";
//      server.dll:0x9ee300 (214 B), 0x9ee3e0 (158 B), 0x9ee520 (197 B), 0x9ee6a0 (290 B)
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

#include <stddef.h>
#include <stdint.h>
#include "source2/tier0_fastmutex.h"
#include "source2/tier1/convar.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg

static const char* const kNavEditCpp = "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\nav_edit.cpp";

struct CNavEditArea;

struct CNavEditMesh { // src: server.dll:0x9ee300, 0x9ee6a0 (virtual Validate at +0x30, m_nPendingEdits at +0x68)
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void Validate(); // slot 6 (+0x30)

    uint64_t m_aAreaTables[12]; // +0x08..+0x68
    int32_t m_nPendingEdits;    // +0x68
};
static_assert(offsetof(CNavEditMesh, m_nPendingEdits) == 0x68, "CNavEditMesh::m_nPendingEdits");

struct CNavDebugSystem { // src: guess: server.dll:0x9ee788 global at 0x12bdf98
    void DrawDebug();    // src: server.dll:0xa2e0b0
};

extern CThreadFastMutex g_NavEditMutex;      // src: server.dll:0x12937e8
extern ConVar g_NavEditConVar;               // src: server.dll:0x1290dc0 (m_pParent at 0x1290df8)
extern ConVar g_NavValidateConVar;           // src: server.dll:0x1290e50 (m_pParent at 0x1290e88)
extern ConVar g_NavDrawDebugConVar;          // src: server.dll:0x12955a0 (m_pParent at 0x12955d8)
extern CNavEditMesh* g_pTheNavMeshEdit;      // src: server.dll:0x1259f68
extern CNavDebugSystem* g_pNavDebugSystem;   // src: server.dll:0x12bdf98

struct CNavAreaValidator {
    static bool IsValidArea(const CNavEditArea* pArea); // src: server.dll:0xbbabb0
};

class CNavEditor {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void OnBeginReset(); // slot 6 (+0x30)
    virtual void OnEndReset();   // slot 7 (+0x38)

    void ResetEditState();        // src: server.dll:0x9ee300 (214 B)
    void ClearSelectedAreas();    // src: server.dll:0x9ee3e0 (158 B)
    void PruneInvalidAreas();     // src: server.dll:0x9ee520 (197 B)
    void UpdateEditMode();        // src: server.dll:0x9ee6a0 (290 B)
    void DrawEditOverlay();       // src: server.dll:0x9f47c0

    CNavEditMesh* m_pMesh;          // +0x08
    bool m_bEditing;                // +0x10
    uint8_t m_aEditFlags[3];        // +0x11..+0x13
    int32_t m_nHoverAreaID;         // +0x14
    uint64_t m_aMarkedVectors[3];   // +0x18..+0x2f
    uint32_t m_nMarkedCount;        // +0x30
    int32_t m_nSelectedAreaID;      // +0x34
    uint64_t m_aCursorState;        // +0x38
    uint32_t m_nCursorFlags;        // +0x40
    bool m_bSnapToGrid;             // +0x44
    CNavEditArea* m_pSelectedArea;  // +0x48
    CNavEditArea* m_pSecondaryArea; // +0x50
    CNavEditArea* m_pTertiaryArea;  // +0x58
    CNavEditArea* m_pMarkedArea;    // +0x60
    CNavEditArea* m_pMarkedLadder;  // +0x68
    CNavEditArea* m_pLastSelected;  // +0x70
    int32_t m_nEditMode;            // +0x78
    uint8_t m_aBrushSettings[0x80]; // +0x7c..+0xfb
    bool m_bIsPlacing;              // +0xfc
    int32_t m_nPlaceCount;          // +0x100
    uint8_t m_aPlaceHistory[0x2c];  // +0x104..+0x12f
    uint16_t m_nLastPlacedID;       // +0x130
    bool m_bLastPlacedValid;        // +0x132
};
static_assert(offsetof(CNavEditor, m_pSelectedArea) == 0x48, "m_pSelectedArea");
static_assert(offsetof(CNavEditor, m_nEditMode) == 0x78, "m_nEditMode");
static_assert(offsetof(CNavEditor, m_nLastPlacedID) == 0x130, "m_nLastPlacedID");
static_assert(offsetof(CNavEditor, m_bLastPlacedValid) == 0x132, "m_bLastPlacedValid");

void CNavEditor::ResetEditState() { // src: server.dll:0x9ee300 (214 B)
    OnBeginReset();
    {
        CAutoLockT<CThreadFastMutex> lock(g_NavEditMutex, kNavEditCpp, 0x1b8);
        m_nEditMode = 4;
    }
    OnEndReset();
    m_pMesh->m_nPendingEdits = 0;
    m_nPlaceCount = 0;
    m_bSnapToGrid = false;
    m_bIsPlacing = false;
    m_nSelectedAreaID = 0;
    m_nLastPlacedID = 0;
    m_bLastPlacedValid = false;
    m_nHoverAreaID = 0;
}

void CNavEditor::ClearSelectedAreas() { // src: server.dll:0x9ee3e0 (158 B)
    CAutoLockT<CThreadFastMutex> lock(g_NavEditMutex, kNavEditCpp, 0x1ae);
    m_pSelectedArea = nullptr;
    m_pSecondaryArea = nullptr;
    m_pTertiaryArea = nullptr;
}

void CNavEditor::PruneInvalidAreas() { // src: server.dll:0x9ee520 (197 B)
    CAutoLockT<CThreadFastMutex> lock(g_NavEditMutex, kNavEditCpp, 0x1ca);
    if (!CNavAreaValidator::IsValidArea(m_pSelectedArea)) {
        m_pSelectedArea = nullptr;
    }
    if (!CNavAreaValidator::IsValidArea(m_pSecondaryArea)) {
        m_pSecondaryArea = nullptr;
    }
    if (!CNavAreaValidator::IsValidArea(m_pTertiaryArea)) {
        m_pTertiaryArea = nullptr;
    }
}

void CNavEditor::UpdateEditMode() { // src: server.dll:0x9ee6a0 (290 B)
    CAutoLockT<CThreadFastMutex> lock(g_NavEditMutex, kNavEditCpp, 0x22c);
    if (g_NavEditConVar.GetBool()) {
        if (!m_bEditing) {
            m_pMesh->m_nPendingEdits = 0;
            m_nLastPlacedID = 0;
            m_bEditing = true;
        }
    } else if (m_bEditing) {
        m_bEditing = false;
    }
    if (g_NavValidateConVar.GetBool() && g_pTheNavMeshEdit) {
        Msg("Validating navmesh\n");
        g_pTheNavMeshEdit->Validate();
    }
    if (m_bEditing) {
        DrawEditOverlay();
    }
    if (g_NavDrawDebugConVar.GetBool() && g_pNavDebugSystem) {
        g_pNavDebugSystem->DrawDebug();
    }
}
