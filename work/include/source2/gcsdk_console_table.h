#pragma once
// src: guess for every name. server.dll:0x1cbc00 prints the players with it: AddUintColumn("Slot", 5), AddIntColumn("Health"),
//      ... AddStringColumn("Connected", 5), then one cell per column and player; server.dll:0xb4e370 (AddColumn) splits the
//      header text at a line break.
#include <stddef.h>
#include <stdint.h>

#include "source2/steamclientpublic.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

namespace GCSDK {

enum EConsoleTableValue {
    k_EConsoleTableValue_String = 0,
    k_EConsoleTableValue_Int = 1,
    k_EConsoleTableValue_Uint = 2,
    k_EConsoleTableValue_Float = 3,
};

enum EConsoleTableUnit {
    k_EConsoleTableUnit_None = 0,
    k_EConsoleTableUnit_Kilobytes = 1,
    k_EConsoleTableUnit_Megabytes = 2,
};

struct ConsoleTableColumn_t {
    CUtlString m_sName;        // +0x00
    CUtlString m_sHeaderLine1; // +0x08
    CUtlString m_sHeaderLine2; // +0x10
    CUtlString m_sUnit;        // +0x18
    int m_eValue;              // +0x20
    int m_nWidth;              // +0x24
    uint8_t m_eUnit;           // +0x28
    int m_nDivisor;            // +0x2c
    bool m_bUnk30;             // +0x30 starts true
};
static_assert(sizeof(ConsoleTableColumn_t) == 0x38, "ConsoleTableColumn_t size");

struct ConsoleTableCell_t {
    ConsoleTableCell_t() : m_nInt(0), m_unUint(0), m_flFloat(0.0), m_bEmpty(false) {}

    CUtlString m_sValue;  // +0x00
    CUtlString m_sSuffix; // +0x08
    int64_t m_nInt;       // +0x10
    uint64_t m_unUint;    // +0x18
    double m_flFloat;     // +0x20
    CSteamID m_steamID;   // +0x28 src: the bit fields that server.dll:0xb4e298..0xb4e2c5 clears; not read yet
    bool m_bEmpty;        // +0x30
};
static_assert(sizeof(ConsoleTableCell_t) == 0x38, "ConsoleTableCell_t size");

class CConsoleTableRow : public CUtlVector<ConsoleTableCell_t> {
public:
    ConsoleTableCell_t* AddCell(); // server.dll:0xb4e1d0, client.dll:0xa9db20
    void Clear() {
        for (int i = m_Size; --i >= 0;)
            Destruct(&Element(i));
        m_Size = 0;
    }
};

class CConsoleTable {
public:
    CConsoleTable(); // client.dll:0xa9d650
    ~CConsoleTable(); // server.dll:0xb4de10, client.dll:0xa9d760
    void SetTitle(const char* pszTitle); // src: guess - client.dll:0xaa00f0 assigns the string at +0x48
    void SortByColumn(int nColumn); // client.dll:0xaa0110
    void Print(int nLimit, bool bShowHeader); // client.dll:0xa9fed0

    bool AddStringColumn(const char* pszName, int nWidth);             // server.dll:0xb4e1b0, client.dll:0xa9db00
    bool AddIntColumn(const char* pszName, int nWidth, int eUnit);     // server.dll:0xb4e120, client.dll:0xa9da70
    bool AddUintColumn(const char* pszName, int nWidth, int eUnit);    // server.dll:0xb4e2e0
    bool AddFloatColumn(const char* pszName, int nWidth, int eUnit);   // server.dll:0xb4e0f0

    bool AddStringCell(const char* pszValue, const char* pszSuffix);   // server.dll:0xb508f0, client.dll:0xaa02b0
    bool AddIntCell(int64_t nValue, const char* pszSuffix);            // server.dll:0xb4f840, client.dll:0xa9f090
    bool AddUintCell(uint64_t unValue, const char* pszSuffix);         // server.dll:0xb50990
    bool AddFloatCell(double flValue, const char* pszSuffix);          // server.dll:0xb4f050

    int FindColumn(const char* pszName) const;                         // server.dll:0xb4efd0, client.dll:0xa9e890
    bool EndRow();                                                     // server.dll:0xb4e890, client.dll:0xa9e150

private:
    ConsoleTableColumn_t* AddColumn(const char* pszName, int eValue, int nWidth); // server.dll:0xb4e370
    bool IsNextCellOfType(int eValue) const { return m_Row.Count() < m_vecColumns.Count() && m_vecColumns[m_Row.Count()].m_eValue == eValue; }

    CUtlVector<ConsoleTableColumn_t> m_vecColumns; // +0x00
    CUtlVector<CConsoleTableRow*> m_vecRows;       // +0x18
    CConsoleTableRow m_Row;                        // +0x30 the row that gets cells
    CUtlString m_sTitle;                           // +0x48
};
static_assert(sizeof(CConsoleTable) == 0x50, "CConsoleTable size");

} // namespace GCSDK
