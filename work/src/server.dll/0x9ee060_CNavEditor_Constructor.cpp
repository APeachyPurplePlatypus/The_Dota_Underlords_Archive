// CNavEditor constructor. src: RTTI .?AVCNavEditor@@ (vtable server.dll:0xfac5f8), str "...\\game\\server\\nav_edit.cpp"
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/server_nav_editor.h"

// server.dll:0x9ee300 (214 B): recorded from 0x9ee300_CNavEditor_EditState.cpp; here because the constructor expands it
void CNavEditor::ClearEditState() {
    ClearAreas();
    ClearMarkedCorner();
    ClearLadders();
    m_pNavMesh->m_selectedSet.m_areas.RemoveAll();
    m_dragSelectionSet.RemoveAll();
    m_isPlacePainting = false;
    m_climbableSurface = false;
    m_navPlace = 0;
    m_isContinuouslySelecting = false;
    m_isContinuouslyDeselecting = false;
    m_bIsDragDeselecting = false;
    m_editMode = NORMAL;
}

// server.dll:0x9ee060 (374 B)
CNavEditor::CNavEditor(CNavMesh* pNavMesh) : m_pNavMesh(pNavMesh), m_isEditing(false), m_pUnknown140(nullptr) {
    ClearEditState();
}
