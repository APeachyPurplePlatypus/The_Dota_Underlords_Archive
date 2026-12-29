#pragma once
// The nav mesh editor. In the public Source SDK 2013 (game/server/nav_edit.cpp, nav_mesh.h) these are members of CNavMesh; here they
// are a class of their own that points to the mesh.
// src: RTTI .?AVCNavEditor@@ (vtable server.dll:0xfac5f8), str "...\\game\\server\\nav_edit.cpp"; member names as in the SDK, offsets from
//      server.dll:0x9ee060 (constructor), 0x9ee300, 0x9ee3e0, 0x9ee480, 0x9ee5f0, 0x9f7b60, 0x9f7e20
// Include server_entities.h and server_timers.h needs GAME_DLL first (networkvar.h).
#include <stddef.h>
#include <stdint.h>
#include "source2/server_timers.h"
#include "source2/navlib_volumes.h"
#include "source2/tier0_fastmutex.h"
#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED // Vector, QAngle and Color come from server_entities.h
#endif
#include "source2/tier1/kv3.h" // Vector4D

enum NavCornerType { NORTH_WEST = 0, NORTH_EAST = 1, SOUTH_EAST = 2, SOUTH_WEST = 3, NUM_CORNERS }; // public SDK nav.h

struct CCommand;
struct CCommandContext;

class CNavEditor : public INavEditor {
public:
    enum EditModeType { // public SDK nav_mesh.h
        NORMAL,
        PLACE_PAINTING,
        CREATING_AREA,
        CREATING_LADDER,
        DRAG_SELECTING,
        SHIFTING_XY,
        SHIFTING_Z,
    };

    CNavEditor(CNavMesh* pNavMesh);     // src: server.dll:0x9ee060
    virtual void Destroy() override;    // slot 0: 0x9ee1e0; deletes this (guess: name)
    virtual void Update();              // slot 1: 0x9ee6a0; guess: name
    virtual void RemoveInvalidAreas();  // slot 2: 0x9ee520; guess: name
    virtual void EditorSlot3();         // slot 3: 0x951b0
    virtual void EditorSlot4();         // slot 4: 0x9dd1c0
    virtual void ClearEditState();      // slot 5: 0x9ee300; guess: name
    virtual void ClearAreas();          // slot 6: 0x9ee3e0; guess: name
    virtual void ClearLadders();        // slot 7: 0x9ee480; guess: name
    virtual void ClearMarked();         // slot 8: 0x9ee5f0; guess: name (SDK: SetMarkedArea(NULL), m_markedCorner = NUM_CORNERS)

    bool IsEditMode(EditModeType mode) const { return m_editMode == mode; }
    inline void SetEditMode(EditModeType mode);
    inline void ClearMarkedCorner();
    inline void PrintSelectedCount();
    bool FindActiveNavArea(); // src: server.dll:0x9efaf0
    CNavArea* GetMarkedArea() const { // public SDK nav_edit.cpp
        if (m_markedArea)
            return m_markedArea;
        if (m_pNavMesh->m_selectedSet.m_areas.Count() == 1)
            return m_pNavMesh->m_selectedSet.m_areas[0];
        return nullptr;
    }

    void CommandNavBeginDragSelecting();   // src: server.dll:0x9f7b60
    void CommandNavEndDragSelecting();     // src: server.dll:0x9f7e20
    void CommandNavBeginDragDeselecting(); // src: server.dll:0x9f7fa0
    void CommandNavEndDragDeselecting();   // src: server.dll:0x9f8260
    void CommandNavBeginShiftXY();         // src: server.dll:0x9f87d0
    void CommandNavEndShiftXY();           // src: server.dll:0x9f8a50
    void CommandNavTogglePlaceMode();      // src: server.dll:0x9fdd70
    void CommandNavDeleteMarked();         // src: server.dll:0x9f70d0
    void CommandNavStoreSelectedSet();     // src: server.dll:0x9f7810
    void CommandNavToggleInSelectedSet();  // src: server.dll:0x9f7a00
    void CommandNavSelectBlockedAreas();   // src: server.dll:0x9f8c00
    void CommandNavSelectObstructedAreas(); // src: server.dll:0x9f8db0
    void CommandNavSelectStairs();         // src: server.dll:0x9f8f60
    void CommandNavSplice();               // src: server.dll:0x9fd680
    void CommandNavCornerSelect();         // src: server.dll:0x9ff880
    void CommandNavCornerRaise(const CCommandContext& context, const CCommand& args);         // src: server.dll:0x9ffa00
    void CommandNavCornerLower(const CCommandContext& context, const CCommand& args);         // src: server.dll:0x9ffd10
    void CommandNavCornerPlaceOnGround(const CCommandContext& context, const CCommand& args); // src: server.dll:0xa00020
    void CommandNavDeleteAllHull(int nHull); // src: server.dll:0x9f72a0; guess: name (command nav_delete_all_hull)
    void CommandNavToggleSelectedSet();    // src: server.dll:0x9f7550
    void CommandNavWarpToMark();           // src: server.dll:0xa00320
    void CommandNavSplit();                // src: server.dll:0x9f9300 (command nav_split)
    void CommandNavSplitAA();              // src: server.dll:0x9f9100 (command nav_split_aa; CommandNavSplit in the SDK)
    void CommandNavToggleAttribute(uint64_t attribute); // src: server.dll:0x9fdb60
    void DoToggleAttribute(CNavArea* area, uint64_t attribute); // src: server.dll:0x9fd830

    // Expanded in the console commands server.dll:0x9e02a0..0x9e1c70; names and bodies as in the public SDK
    inline void CommandNavRecallSelectedSet();
    inline void CommandNavAddToSelectedSet();
    inline void CommandNavAddToSelectedSetByID(const CCommand& args);
    inline void CommandNavRemoveFromSelectedSet();
    inline void CommandNavClearSelectedSet();
    inline void CommandNavBeginSelecting();
    inline void CommandNavEndSelecting();
    inline void CommandNavToggleSelecting(bool playSound = true);
    inline void CommandNavBeginDeselecting();
    inline void CommandNavToggleDeselecting(bool playSound = true);
    inline void CommandNavUnmark();
    inline void CommandNavLadderFlip();

    template <typename Functor> inline bool ForAllSelectedAreas(Functor& func); // expanded in nav_shift (server.dll:0x9e25f8)

    CNavMesh* m_pNavMesh;              // +0x08
    bool m_isEditing;                  // +0x10
    EditModeType m_editMode;           // +0x14
    CountdownTimer m_showAreaInfoTimer; // +0x18
    Vector m_editCursorPos;            // +0x28
    uint32_t m_navPlace;               // +0x34
    uint64_t m_aReserved38;            // +0x38
    uint32_t m_nReserved40;            // +0x40
    bool m_isPlacePainting;            // +0x44 guess: which of the two SDK flags this and +0xfc are
    CNavArea* m_markedArea;            // +0x48
    CNavArea* m_selectedArea;          // +0x50
    CNavArea* m_lastSelectedArea;      // +0x58
    CNavLadder* m_selectedLadder;      // +0x60
    CNavLadder* m_lastSelectedLadder;  // +0x68
    CNavLadder* m_markedLadder;        // +0x70
    NavCornerType m_markedCorner;      // +0x78
    uint32_t m_aReserved7c[6];         // +0x7c..+0x94
    bool m_splitAlongX;                // +0x94 SDK name
    float m_splitEdge;                 // +0x98 SDK name
    uint32_t m_nReserved9c;            // +0x9c
    Vector4D m_splitPoint;             // +0xa0 a point on the split line (server.dll:0x9f9300). guess: name
    Vector4D m_splitDirection;         // +0xb0 its direction. guess: name
    uint32_t m_aReservedC0[12];        // +0xc0..+0xf0
    Vector m_anchor;                   // +0xf0
    bool m_climbableSurface;           // +0xfc guess: see m_isPlacePainting
    CUtlVector<CNavArea*> m_dragSelectionSet; // +0x100
    CUtlVector<uint32_t> m_storedSelectedSet; // +0x118 SDK name, the IDs of areas (server.dll:0x9f7810)
    bool m_isContinuouslySelecting;    // +0x130
    bool m_isContinuouslyDeselecting;  // +0x131
    bool m_bIsDragDeselecting;         // +0x132
    int m_nDragSelectionVolumeZMax;    // +0x134
    int m_nDragSelectionVolumeZMin;    // +0x138
    void* m_pUnknown140;               // +0x140
    uint64_t m_nReserved148;           // +0x148 (allocation size 0x150 at server.dll:0xa18c79 and 0x9ee2dc)
};
static_assert(offsetof(CNavEditor, m_editCursorPos) == 0x28, "CNavEditor::m_editCursorPos");
static_assert(offsetof(CNavEditor, m_markedArea) == 0x48, "CNavEditor::m_markedArea");
static_assert(offsetof(CNavEditor, m_markedCorner) == 0x78, "CNavEditor::m_markedCorner");
static_assert(offsetof(CNavEditor, m_splitPoint) == 0xa0, "CNavEditor::m_splitPoint");
static_assert(offsetof(CNavEditor, m_anchor) == 0xf0, "CNavEditor::m_anchor");
static_assert(offsetof(CNavEditor, m_dragSelectionSet) == 0x100, "CNavEditor::m_dragSelectionSet");
static_assert(offsetof(CNavEditor, m_isContinuouslySelecting) == 0x130, "CNavEditor::m_isContinuouslySelecting");
static_assert(offsetof(CNavEditor, m_pUnknown140) == 0x140, "CNavEditor::m_pUnknown140");
static_assert(sizeof(CNavEditor) == 0x150, "CNavEditor size");

extern CThreadFastMutex g_NavEditMutex; // src: server.dll:0x12937e8; guess: name

#define NAV_EDIT_LOCK(nLine) \
    CAutoLockT<CThreadFastMutex> lock(g_NavEditMutex, "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\server\\nav_edit.cpp", nLine)

inline void CNavEditor::ClearMarkedCorner() {
    NAV_EDIT_LOCK(0x1b8);
    m_markedCorner = NUM_CORNERS;
}

inline void CNavEditor::SetEditMode(EditModeType mode) {
    NAV_EDIT_LOCK(0x1e2);
    ClearEditState();
    m_editMode = mode;
}
