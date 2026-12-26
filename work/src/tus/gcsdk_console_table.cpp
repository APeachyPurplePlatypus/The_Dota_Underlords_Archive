// src: the caller server.dll:0x1cbc00 and the unit texts " MB" and " KB"; names are guesses, see the header. Area gcsdk.
#include "source2/gcsdk_console_table.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* psz1, const char* psz2);

namespace GCSDK {

// server.dll:0xb4e1b0, client.dll:0xa9db00
bool CConsoleTable::AddStringColumn(const char* pszName, int nWidth) {
    return AddColumn(pszName, k_EConsoleTableValue_String, nWidth) != nullptr;
}

// server.dll:0xb4e120, client.dll:0xa9da70
bool CConsoleTable::AddIntColumn(const char* pszName, int nWidth, int eUnit) {
    ConsoleTableColumn_t* pColumn = AddColumn(pszName, k_EConsoleTableValue_Int, nWidth);
    if (!pColumn)
        return false;
    if (eUnit == k_EConsoleTableUnit_Megabytes) {
        pColumn->m_sUnit = " MB";
        pColumn->m_nDivisor = 1024 * 1024;
        pColumn->m_eUnit = static_cast<uint8_t>(eUnit);
    } else if (eUnit == k_EConsoleTableUnit_Kilobytes) {
        pColumn->m_sUnit = " KB";
        pColumn->m_nDivisor = 1024;
        pColumn->m_eUnit = static_cast<uint8_t>(eUnit);
    }
    return true;
}

// server.dll:0xb4e2e0
bool CConsoleTable::AddUintColumn(const char* pszName, int nWidth, int eUnit) {
    ConsoleTableColumn_t* pColumn = AddColumn(pszName, k_EConsoleTableValue_Uint, nWidth);
    if (!pColumn)
        return false;
    if (eUnit == k_EConsoleTableUnit_Megabytes) {
        pColumn->m_sUnit = " MB";
        pColumn->m_nDivisor = 1024 * 1024;
        pColumn->m_eUnit = static_cast<uint8_t>(eUnit);
    } else if (eUnit == k_EConsoleTableUnit_Kilobytes) {
        pColumn->m_sUnit = " KB";
        pColumn->m_nDivisor = 1024;
        pColumn->m_eUnit = static_cast<uint8_t>(eUnit);
    }
    return true;
}

// server.dll:0xb4e0f0
bool CConsoleTable::AddFloatColumn(const char* pszName, int nWidth, int eUnit) {
    ConsoleTableColumn_t* pColumn = AddColumn(pszName, k_EConsoleTableValue_Float, nWidth);
    if (!pColumn)
        return false;
    pColumn->m_eUnit = static_cast<uint8_t>(eUnit);
    return true;
}

// server.dll:0xb508f0, client.dll:0xaa02b0
bool CConsoleTable::AddStringCell(const char* pszValue, const char* pszSuffix) {
    if (!IsNextCellOfType(k_EConsoleTableValue_String))
        return false;
    ConsoleTableCell_t* pCell = m_Row.AddCell();
    if (!pCell)
        return false;
    if (pszValue && pszValue[0] != '\0') {
        pCell->m_sValue = pszValue;
        pCell->m_sSuffix = pszSuffix;
        return true;
    }
    pCell->m_bEmpty = true;
    return true;
}

// server.dll:0xb4f840, client.dll:0xa9f090
bool CConsoleTable::AddIntCell(int64_t nValue, const char* pszSuffix) {
    if (IsNextCellOfType(k_EConsoleTableValue_Int)) {
        ConsoleTableCell_t* pCell = m_Row.AddCell();
        if (pCell) {
            pCell->m_nInt = nValue;
            pCell->m_sSuffix = pszSuffix;
            return true;
        }
    }
    return false;
}

// server.dll:0xb50990
bool CConsoleTable::AddUintCell(uint64_t unValue, const char* pszSuffix) {
    if (IsNextCellOfType(k_EConsoleTableValue_Uint)) {
        ConsoleTableCell_t* pCell = m_Row.AddCell();
        if (pCell) {
            pCell->m_unUint = unValue;
            pCell->m_sSuffix = pszSuffix;
            return true;
        }
    }
    return false;
}

// server.dll:0xb4f050
bool CConsoleTable::AddFloatCell(double flValue, const char* pszSuffix) {
    if (IsNextCellOfType(k_EConsoleTableValue_Float)) {
        ConsoleTableCell_t* pCell = m_Row.AddCell();
        if (pCell) {
            pCell->m_flFloat = flValue;
            pCell->m_sSuffix = pszSuffix;
            return true;
        }
    }
    return false;
}

// server.dll:0xb4efd0, client.dll:0xa9e890
int CConsoleTable::FindColumn(const char* pszName) const {
    for (int i = 0; i < m_vecColumns.Count(); ++i) {
        if (V_stricmp_fast(m_vecColumns[i].m_sName.Get(), pszName) == 0)
            return i;
    }
    return -1;
}

} // namespace GCSDK
