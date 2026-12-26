// src: RTTI (.?AVCGrid@panorama@@, vtable client.dll:0xcd87a0 slots 63 and 64); str "CGrid::MoveSelection",
//      "GridFocusBumperTimeout".
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_dispatch_event.h"
#include "include/panorama_grid_visible_children.h"

extern "C" __declspec(dllimport) double V_atof(const char* pStr); // src: imp:tier0.dll!V_atof

namespace panorama {

struct GridDirectionalMove {};
// client.dll:0xb992d0, recorded from 0xb54640_DispatchEvent_PanelEvents.cpp
extern template bool DispatchEvent<GridDirectionalMove>(GridDirectionalMove, IUIPanelClient*);

// guess: name; expanded in client.dll:0xb9d8a0, 0xb9ee50 and 0xb9f060.
// Whether a move in the direction leaves the row or the column of the item.
inline bool IsAtEdge(CGrid* pGrid, EGridMove eDirection, int nItem) {
    switch (eDirection) {
    case k_eGridMove_Up:
        if (pGrid->m_nScrollAxis == 0)
            return nItem % pGrid->m_nMaxVisibleCols == 0;
        else if (nItem - pGrid->m_nMaxVisibleRows < 0)
            return true;
        break;
    case k_eGridMove_Down:
        if (pGrid->m_nScrollAxis == 0) {
            if (nItem % pGrid->m_nMaxVisibleCols == pGrid->m_nMaxVisibleCols - 1 || nItem == pGrid->GetVisibleChildCount() - 1)
                return true;
        } else if (pGrid->GetVisibleChildCount() - nItem <= pGrid->m_nMaxVisibleRows) {
            return true;
        }
        break;
    case k_eGridMove_Left:
        if (pGrid->m_nScrollAxis == 0)
            return nItem - pGrid->m_nMaxVisibleCols < 0;
        else if (nItem % pGrid->m_nMaxVisibleRows == 0)
            return true;
        break;
    case k_eGridMove_Right:
        if (pGrid->m_nScrollAxis == 0)
            return pGrid->GetVisibleChildCount() - nItem <= pGrid->m_nMaxVisibleCols;
        else if (nItem % pGrid->m_nMaxVisibleRows == pGrid->m_nMaxVisibleRows - 1 || nItem == pGrid->GetVisibleChildCount() - 1)
            return true;
        break;
    }
    return false;
}

// client.dll:0xb9d8a0 (not matched yet: 732 of 731 B, see PARKED.md)
// Moves the focus by one cell. At the edge of the grid the focus stays while the key repeats and for a short time after
// the last move (half of it for the same direction); false lets the parent take the move.
bool CGrid::MoveSelection(EGridMove eDirection, int nRepeats) {
    VPROF_BUDGET("CGrid::MoveSelection", "PanoramaUI");

    int nItem = GetItemCount();
    if (m_eWrapDirection != eDirection && IsAtEdge(this, eDirection, nItem)) {
        // The shipped code asks for the same boundary in both cases.
        if ((m_pPanel->GetSelectionPosVerticalBoundary() && (eDirection == k_eGridMove_Up || eDirection == k_eGridMove_Down)) ||
            (m_pPanel->GetSelectionPosVerticalBoundary() && (eDirection == k_eGridMove_Left || eDirection == k_eGridMove_Right))) {
            if (nRepeats > 0)
                return true;
            float flSinceLastMove = UIEngine()->GetCurrentFrameTime() - m_flLastMoveTime;
            float flTimeout = V_atof(GetLayoutDefine("GridFocusBumperTimeout"));
            if (m_eLastMove == eDirection) {
                if (flSinceLastMove < flTimeout * 0.5f)
                    return true;
            } else {
                if (flSinceLastMove < flTimeout)
                    return true;
            }
        }
        return false;
    }

    if (m_nScrollAxis == 0) {
        switch (eDirection) {
        case k_eGridMove_Up:
            nItem--;
            break;
        case k_eGridMove_Down:
            nItem++;
            break;
        case k_eGridMove_Left:
            nItem -= m_nMaxVisibleCols;
            break;
        case k_eGridMove_Right:
            nItem += m_nMaxVisibleCols;
            break;
        }
    } else {
        switch (eDirection) {
        case k_eGridMove_Up:
            nItem -= m_nMaxVisibleRows;
            break;
        case k_eGridMove_Down:
            nItem += m_nMaxVisibleRows;
            break;
        case k_eGridMove_Left:
            nItem--;
            break;
        case k_eGridMove_Right:
            nItem++;
            break;
        }
    }

    m_eLastMove = eDirection;
    if (nItem >= 0 && nItem < GetVisibleChildCount()) {
        GetItem(nItem)->m_pPanel->UpdateFocusInContext();
        DispatchEvent(GridDirectionalMove(), this);
    }
    return true;
}

// client.dll:0xb9ee50 (not matched yet: 523 of 527 B, see PARKED.md)
bool CGrid::OnMoveLeft(int nRepeats) {
    if (!m_pPanel->IsEnabled())
        return true;
    return MoveSelection(k_eGridMove_Left, nRepeats);
}

// client.dll:0xb9f060
bool CGrid::OnMoveRight(int nRepeats) {
    if (!m_pPanel->IsEnabled())
        return true;
    return MoveSelection(k_eGridMove_Right, nRepeats);
}

} // namespace panorama
