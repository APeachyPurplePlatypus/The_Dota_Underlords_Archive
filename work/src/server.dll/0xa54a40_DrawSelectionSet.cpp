// src: RTTI .?AV?$_Func_impl_no_alloc@V?$reference_wrapper@VDrawSelectionSet@@@std@@W4NavSearchAreaResult_t@@AEAVCNavArea@@PEAUNavSearchAreaInfo_t@@@std@@;
//      str "nav_draw_limit"; public Source SDK game/server/nav_edit.cpp (class DrawSelectedSet)
// server.dll:0xa54a40 (265 B): the call operator, expanded in the std::function target
#include "source2/tier1/convar.h"
#include "source2/navlib_volumes.h"

#include <functional>

struct NavSearchAreaInfo_t;
enum NavSearchAreaResult_t : int { // as in nav_func_ref.h, which does not go with navlib_volumes.h
    NAV_SEARCH_AREA_STOP = 0,
    NAV_SEARCH_AREA_CONTINUE = 1
};

#define NDEBUG_PERSIST_TILL_NEXT_SERVER (0.01023f) // public SDK

// Draws an area; slot 0 draws the edges, slot 1 fills it (both are called at server.dll:0xa54aec / 0xa54b20). guess: names
class INavAreaDrawer {
public:
    virtual void DrawAreaEdges(const CNavArea* pArea, NavColor32_t color, float flDuration, int nMode, const NavVector3* pvOffset, float flHeight) = 0;
    virtual void DrawArea(const CNavArea* pArea, NavColor32_t color, float flDuration, int nMode, const NavVector3* pvOffset, float flHeight) = 0;
};
extern INavAreaDrawer* g_pNavAreaDrawer; // src: server.dll:0x125a1c8

extern ConVar nav_draw_limit; // src: server.dll:0x1291750

class DrawSelectionSet {
public:
    NavSearchAreaResult_t operator()(CNavArea& area, NavSearchAreaInfo_t*) {
        if (m_pSelectedSet->Find(&area) != m_pSelectedSet->InvalidIndex()) {
            NavColor32_t edgeColor = { 0xff, 0xff, 0xc8, 0x60 };
            NavColor32_t fillColor = { 0x64, 0x64, 0x00, 0xff };
            if (g_pNavAreaDrawer)
                g_pNavAreaDrawer->DrawAreaEdges(&area, edgeColor, NDEBUG_PERSIST_TILL_NEXT_SERVER, 1, &m_vShift, 0.0f);
            if (g_pNavAreaDrawer)
                g_pNavAreaDrawer->DrawArea(&area, fillColor, NDEBUG_PERSIST_TILL_NEXT_SERVER, 1, &m_vShift, 0.0f);
            ++m_nCount;
        }
        return m_nCount < nav_draw_limit.GetInt() ? NAV_SEARCH_AREA_CONTINUE : NAV_SEARCH_AREA_STOP;
    }

private:
    int m_nCount;                          // +0x00
    NavVector3 m_vShift;                   // +0x04
    CUtlVector<CNavArea*>* m_pSelectedSet; // +0x10
};

// server.dll:0xa54a40
template class std::_Func_impl_no_alloc<std::reference_wrapper<DrawSelectionSet>, NavSearchAreaResult_t, CNavArea&, NavSearchAreaInfo_t*>;
