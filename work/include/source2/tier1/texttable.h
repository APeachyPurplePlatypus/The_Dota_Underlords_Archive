#pragma once
// Table of strings that is printed with aligned columns.
// guess: all names; from use (server.dll:0xbf8f90 formats every cell with " %%-%d.%ds " or " %%%d.%ds " by column width
//        and alignment, callers 0x739410 and 0x7494e6 fill one row per entry).

#include <stddef.h>
#include <stdint.h>

#include "utlsymbollarge.h"
#include "utlvector.h"

struct TextTableColumn_t {
    CUtlSymbolLarge m_Name;  // +0x00
    int m_nWidth;            // +0x08, -1: no limit
    uint8_t m_nAlignment;    // +0x0c
    bool m_bUnknown0d;       // +0x0d
    bool m_bUnknown0e;       // +0x0e

    TextTableColumn_t() : m_nWidth(-1), m_nAlignment(0), m_bUnknown0d(false), m_bUnknown0e(false) {}
};
static_assert(sizeof(TextTableColumn_t) == 0x10, "TextTableColumn_t size");

class CTextTable {
public:
    void SetColumnName(int nColumn, const char* pszName);          // src: server.dll:0xbfa100
    void SetColumnAlignment(int nColumn, uint8_t nAlignment);      // src: server.dll:0xbfa180
    void SetCell(int nRow, int nColumn, const char* pszText);      // src: server.dll:0xbfa1d0

private:
    void EnsureColumnCount(int nCount); // src: server.dll:0xbf8e90

    CUtlVector<CUtlVector<CUtlSymbolLarge> > m_Rows; // +0x00
    CUtlVector<TextTableColumn_t> m_Columns;         // +0x18
    CUtlSymbolTableLarge m_Strings;                  // +0x30
};
