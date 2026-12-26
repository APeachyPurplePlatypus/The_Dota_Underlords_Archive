// src: str "CUtlSortVector<class CDAC_NPC *,class CUtlSortVectorDefaultLess<class CDAC_NPC *>,class CUtlVector<class CDAC_NPC *,class CUtlMemory<class CDAC_NPC *,int> > >::Insert"
//      (assert record server.dll:0xd61548 -> 0xd4be70, FindLessOrEqual 0xd4bfd0 -> 0xd4bf20);
//      server.dll:0x26a990 (392 B, 5 chunks).
#include "source2/tier1/utlsortvector.h"

class CDAC_NPC;

template <class T>
class CUtlSortVectorDefaultLess {
public:
    bool Less(const T& lhs, const T& rhs, void*) { return lhs < rhs; }
};

template int CUtlSortVector<CDAC_NPC*, CUtlSortVectorDefaultLess<CDAC_NPC*> >::Insert(CDAC_NPC* const&);
