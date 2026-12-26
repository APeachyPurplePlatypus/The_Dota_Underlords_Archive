#pragma once
// Member bodies of CSchemaUtlVectorManipulator<VECTOR, ELEMENT> (class in schemasystem.h).
// src: server.dll vtable 0xc99920 (CUtlVector<CDAC_NPC*>): 0xa1280 GetCount (3 B), 0xa1270 GetElement (12 B),
//      0xc2570 Swap (42 B), 0xc2560 InsertBefore (16 B, `jmp InsertMultipleBefore`), 0xa11d0 RemoveMultiple (84 B),
//      0xc2540 SetCount (31 B, SetCountNonDestructively ending in `jmp InsertMultipleBefore`); all six byte-identical
//      for the pointer-element instantiation (work/notes/link-count-holders-lt3.md).
// Slot 3 calls InsertMultipleBefore directly and slot 5 reaches it again through SetCountNonDestructively, so a
// vector type with a manipulator keeps InsertMultipleBefore out of line in the whole module (server.dll:0xc3650 for
// pointer elements); a type without one gets it expanded (CUtlVector<uint64>, server.dll:0x44dbc0).
#include "schemasystem.h"
#include "../tier1/utlvector.h"

template <class VECTOR, class ELEMENT>
inline int CSchemaUtlVectorManipulator<VECTOR, ELEMENT>::GetCount(void* pCollection)
{
    return static_cast<VECTOR*>(pCollection)->Count();
}

template <class VECTOR, class ELEMENT>
inline void* CSchemaUtlVectorManipulator<VECTOR, ELEMENT>::GetElement(void* pCollection, int nIndex)
{
    return &static_cast<VECTOR*>(pCollection)->Element(nIndex);
}

template <class VECTOR, class ELEMENT>
inline void CSchemaUtlVectorManipulator<VECTOR, ELEMENT>::Swap(void* pCollection, int nIndexA, int nIndexB)
{
    VECTOR* pVector = static_cast<VECTOR*>(pCollection);
    ELEMENT temp = pVector->Element(nIndexA);
    pVector->Element(nIndexA) = pVector->Element(nIndexB);
    pVector->Element(nIndexB) = temp;
}

template <class VECTOR, class ELEMENT>
inline void CSchemaUtlVectorManipulator<VECTOR, ELEMENT>::InsertBefore(void* pCollection, int nIndex, int nCount)
{
    static_cast<VECTOR*>(pCollection)->InsertMultipleBefore(nIndex, nCount);
}

template <class VECTOR, class ELEMENT>
inline void CSchemaUtlVectorManipulator<VECTOR, ELEMENT>::RemoveMultiple(void* pCollection, int nIndex, int nCount)
{
    static_cast<VECTOR*>(pCollection)->RemoveMultiple(nIndex, nCount);
}

template <class VECTOR, class ELEMENT>
inline void CSchemaUtlVectorManipulator<VECTOR, ELEMENT>::SetCount(void* pCollection, int nCount)
{
    static_cast<VECTOR*>(pCollection)->SetCountNonDestructively(nCount);
}
