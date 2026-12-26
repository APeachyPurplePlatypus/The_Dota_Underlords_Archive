#pragma once
// src: public tier1/utlstringmap.h CUtlStringMap<T>: `CUtlVector<T> m_Vector; CUtlSymbolTable m_SymbolTable;`, the symbol
//      being the index of the element. Layout and construction: client.dll:0x8c20a1..0x8c20f3 (vector +0x00 with init size
//      0x20, symbol table +0x18 built with (0, 0x20, case insensitive)); destruction: server.dll:0xc3d3f0 (symbol table,
//      then vector).
// source2/modifier_factory_dictionary.h has an older CUtlStringMap over its own memory classes; the two headers cannot be
// used in one translation unit.
#include "utlvector.h"
#include "utlsymbol.h"

template <class T>
class CUtlStringMap {
public:
    explicit CUtlStringMap(bool bCaseInsensitive = true, int nInitSize = 32)
        : m_Vector(0, nInitSize), m_SymbolTable(0, nInitSize, bCaseInsensitive)
    {
    }

    // Get data by the string itself:
    T& operator[](const char* pString) {
        CUtlSymbol symbol = m_SymbolTable.AddString(pString);
        int index = (int)(UtlSymId_t)symbol;
        if (m_Vector.Count() <= index)
            m_Vector.EnsureCount(index + 1);
        return m_Vector[index];
    }

    // Get data by the string's symbol table ID - only used to retrieve a pre-existing symbol, not create a new one!
    T& operator[](UtlSymId_t n) { return m_Vector[n]; }
    const T& operator[](UtlSymId_t n) const { return m_Vector[n]; }

    // guess: name; not in the public texts, whose operator[] and AddString begin the same way. A string that is already there
    // keeps its value. src: server.dll:0x2d7660, 0x9ca780; client.dll:0x920cd0.
    // Not proven byte for byte: every instruction agrees with 0x2d7660, but shipped aligns the label behind EnsureCount (the trace
    // of a removed loop), as in the EnsureCapacity functions listed in PARKED.md.
    UtlSymId_t Insert(const char* pString, const T& value) {
        CUtlSymbol symbol = m_SymbolTable.AddString(pString);
        UtlSymId_t index = symbol;
        if (m_Vector.Count() <= index) {
            if (m_Vector.Count() == index) {
                m_Vector.AddToTail(value);
            } else {
                m_Vector.EnsureCount(index + 1);
                m_Vector[index] = value;
            }
        }
        return index;
    }

    UtlSymId_t Find(const char* pString) const { return m_SymbolTable.Find(pString); }
    static UtlSymId_t InvalidIndex() { return UTL_INVAL_SYMBOL; }

    CUtlVector<T> m_Vector;        // +0x00
    CUtlSymbolTable m_SymbolTable; // +0x18
};
static_assert(sizeof(CUtlStringMap<void*>) == 0x98, "CUtlStringMap size");
