// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utllinkedlist.h` (client.dll:0xb024d0, 601 B, 5 chunks)
//      __FUNCTION__ text "CUtlLinkedList<class CUtlString,int,0,int,class CUtlMemory<struct UtlLinkedListElem_t<class CUtlString,int>,int> >::AllocInternal"
// Area recipe: panorama/tier1 (14.29.30037, --profile valve, no extra flags).
// Uses include/utllinkedlist_reserve.h: the shipped AllocInternal stores InvalidIndex links when bReserve is set.
#include <stdint.h>
#include "include/utllinkedlist_reserve.h"
#include "../../include/source2/tier1_containers.h"

template int CUtlLinkedList<class CUtlString,int,false,int,class CUtlMemory<struct UtlLinkedListElem_t<class CUtlString,int>,int>>::AllocInternal(bool);
