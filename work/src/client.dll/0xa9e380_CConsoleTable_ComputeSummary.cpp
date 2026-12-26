// src: guess - GCSDK::CConsoleTable summary aggregator (client.dll:0xa9e380, 616 B, 3-chunk chain);
//      column/cell layout matches work/include/source2/gcsdk_console_table.h (m_vecRows stores CConsoleTableRow*).
#include <stdint.h>
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

namespace GCSDK {

enum EConsoleTableValueType {
    k_EConsoleTableValue_String = 0,
    k_EConsoleTableValue_Int = 1,
    k_EConsoleTableValue_Uint = 2,
    k_EConsoleTableValue_Float = 3,
    k_EConsoleTableValue_Percent = 4,
    k_EConsoleTableValue_Time = 5,
};

enum EConsoleTableSummary {
    k_EConsoleTableSummary_None = 0,
    k_EConsoleTableSummary_Sum = 1,
    k_EConsoleTableSummary_Max = 2,
    k_EConsoleTableSummary_Min = 3,
    k_EConsoleTableSummary_Avg = 4,
    k_EConsoleTableSummary_Count = 5,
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
    bool m_bVisible;           // +0x30
};
static_assert(sizeof(ConsoleTableColumn_t) == 0x38, "ConsoleTableColumn_t size");

struct ConsoleTableCell_t {
    CUtlString m_sValue;  // +0x00
    CUtlString m_sSuffix; // +0x08
    int64_t m_nInt;       // +0x10
    uint64_t m_unUint;    // +0x18
    double m_flFloat;     // +0x20
    uint64_t m_nExtra;    // +0x28
    bool m_bEmpty;        // +0x30
};
static_assert(sizeof(ConsoleTableCell_t) == 0x38, "ConsoleTableCell_t size");

class CConsoleTableRow : public CUtlVector<ConsoleTableCell_t> {
};

class CConsoleTable {
public:
    bool ComputeColumnSummary(int nColumn, EConsoleTableSummary eSummary, int* peOutType, ConsoleTableCell_t* pOutCell) const;

private:
    CUtlVector<ConsoleTableColumn_t> m_vecColumns; // +0x00
    CUtlVector<CConsoleTableRow*> m_vecRows;       // +0x18
};

bool CConsoleTable::ComputeColumnSummary(int nColumn, EConsoleTableSummary eSummary, int* peOutType, ConsoleTableCell_t* pOutCell) const {
    const ConsoleTableColumn_t& col = m_vecColumns[nColumn];
    if (eSummary == k_EConsoleTableSummary_None) {
        return false;
    }

    bool bSuccess = true;
    if (eSummary == k_EConsoleTableSummary_Count) {
        *peOutType = k_EConsoleTableValue_Uint;
    } else {
        *peOutType = col.m_eValue;
    }

    uint32_t unValidCount = 0;
    for (CConsoleTableRow* pRow : m_vecRows) {
        if (nColumn >= pRow->Count()) {
            continue;
        }
        if ((*pRow)[nColumn].m_bEmpty) {
            continue;
        }

        ++unValidCount;
        switch (eSummary) {
        case k_EConsoleTableSummary_Sum:
        case k_EConsoleTableSummary_Avg:
            switch (col.m_eValue) {
            case k_EConsoleTableValue_Int:
                pOutCell->m_nInt = (unValidCount == 1) ? (*pRow)[nColumn].m_nInt : (pOutCell->m_nInt + (*pRow)[nColumn].m_nInt);
                break;
            case k_EConsoleTableValue_Uint:
                pOutCell->m_unUint = (unValidCount == 1) ? (*pRow)[nColumn].m_unUint : (pOutCell->m_unUint + (*pRow)[nColumn].m_unUint);
                break;
            case k_EConsoleTableValue_Float:
                pOutCell->m_flFloat = (unValidCount == 1) ? (*pRow)[nColumn].m_flFloat : (pOutCell->m_flFloat + (*pRow)[nColumn].m_flFloat);
                break;
            default:
                bSuccess = false;
                break;
            }
            break;

        case k_EConsoleTableSummary_Max:
            switch (col.m_eValue) {
            case k_EConsoleTableValue_Int:
            case k_EConsoleTableValue_Time:
                pOutCell->m_nInt = (unValidCount == 1) ? (*pRow)[nColumn].m_nInt : ((pOutCell->m_nInt > (*pRow)[nColumn].m_nInt) ? pOutCell->m_nInt : (*pRow)[nColumn].m_nInt);
                break;
            case k_EConsoleTableValue_Uint:
                pOutCell->m_unUint = (unValidCount == 1) ? (*pRow)[nColumn].m_unUint : ((pOutCell->m_unUint > (*pRow)[nColumn].m_unUint) ? pOutCell->m_unUint : (*pRow)[nColumn].m_unUint);
                break;
            case k_EConsoleTableValue_Float:
                pOutCell->m_flFloat = (unValidCount == 1) ? (*pRow)[nColumn].m_flFloat : (((*pRow)[nColumn].m_flFloat > pOutCell->m_flFloat) ? (*pRow)[nColumn].m_flFloat : pOutCell->m_flFloat);
                break;
            default:
                bSuccess = false;
                break;
            }
            break;

        case k_EConsoleTableSummary_Min:
            switch (col.m_eValue) {
            case k_EConsoleTableValue_Int:
            case k_EConsoleTableValue_Time:
                pOutCell->m_nInt = (unValidCount == 1) ? (*pRow)[nColumn].m_nInt : ((pOutCell->m_nInt < (*pRow)[nColumn].m_nInt) ? pOutCell->m_nInt : (*pRow)[nColumn].m_nInt);
                break;
            case k_EConsoleTableValue_Uint:
                pOutCell->m_unUint = (unValidCount == 1) ? (*pRow)[nColumn].m_unUint : ((pOutCell->m_unUint < (*pRow)[nColumn].m_unUint) ? pOutCell->m_unUint : (*pRow)[nColumn].m_unUint);
                break;
            case k_EConsoleTableValue_Float:
                pOutCell->m_flFloat = (unValidCount == 1) ? (*pRow)[nColumn].m_flFloat : (((*pRow)[nColumn].m_flFloat < pOutCell->m_flFloat) ? (*pRow)[nColumn].m_flFloat : pOutCell->m_flFloat);
                break;
            default:
                bSuccess = false;
                break;
            }
            break;

        case k_EConsoleTableSummary_Count:
            ++pOutCell->m_unUint;
            break;

        default:
            bSuccess = false;
            break;
        }
    }

    if (eSummary == k_EConsoleTableSummary_Avg && unValidCount > 0) {
        pOutCell->m_flFloat /= unValidCount;
        pOutCell->m_nInt /= unValidCount;
        pOutCell->m_unUint /= unValidCount;
    }

    return bSuccess;
}

} // namespace GCSDK
