// src: RTTI std::_Func_impl_no_alloc<std::reference_wrapper<BreadthFirstSearchVolumeCollector>, NavSearchAreaResult_t, CNavArea&, NavSearchAreaInfo_t*>
#include <functional>
#include "../../include/source2/tier1_containers.h"
class CNavArea;
struct NavSearchAreaInfo_t;
enum NavSearchAreaResult_t { NAV_SEARCH_STOP = 0, NAV_SEARCH_CONTINUE = 1 };

class BreadthFirstSearchVolumeCollector {
public:
    CUtlVector<CNavArea*>* m_pAreas;
    int m_nMaxAreas;
    NavSearchAreaResult_t operator()(CNavArea& area, NavSearchAreaInfo_t*) {
        if (m_pAreas->Count() < m_nMaxAreas) {
            CUtlVector<CNavArea*>* pAreas = m_pAreas;
            int n = pAreas->m_Size;
            if (n == pAreas->m_Memory.NumAllocated())
                pAreas->m_Memory.Grow(1);
            ++pAreas->m_Size;
            pAreas->Element(n) = &area;
            return NAV_SEARCH_CONTINUE;
        }
        return NAV_SEARCH_STOP;
    }
};
std::function<NavSearchAreaResult_t(CNavArea&, NavSearchAreaInfo_t*)> MakeCollector(BreadthFirstSearchVolumeCollector& c)
{
    return std::function<NavSearchAreaResult_t(CNavArea&, NavSearchAreaInfo_t*)>(std::ref(c));
}
