// CDACGameRules: the map of the legendary units; the destructor of its tree
// src: ~CDACGameRules passes the member at +0x98 (server.dll:0x1a5d76); stored name in NewNode server.dll:0x1f00d0:
//      CUtlMap<unsigned int,struct LegendaryUnitData_t,int,class CDefLess<unsigned int> >. client.dll has no stored name for it: the client
//      twin is called by the destructor of the client's game rules (0x69b2ba), that it holds the same element is a guess.
// guess: member names of LegendaryUnitData_t
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlstring.h"

struct LegendaryUnitData_t {
    float m_flDuration = -1.0f;
    int m_nIndex = -1;
    unsigned m_nFlags = 0;
    CUtlString m_FirstName;
    CUtlString m_SecondName;
};

// server.dll:0x1f3f90, client.dll:0x6adfc0 (290 B)
typedef CUtlMap<uint32_t, LegendaryUnitData_t, int, CDefLess<uint32_t> > LegendaryUnitMap_t;
template CUtlRBTree<LegendaryUnitMap_t::Node_t, int, LegendaryUnitMap_t::CKeyLess>::~CUtlRBTree();
