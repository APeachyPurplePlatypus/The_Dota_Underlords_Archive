// src: str "cellx" / "cellz" (client.dll:0x7141b0, 0x7142d0);
//      schema CNetworkOriginCellCoordQuantizedVector
#include "source2/network_field_serializer_proxies.h"
#include "source2/quantized_origin_setter_g14.h"

// The origin is sent as a cell number plus the position inside the cell.
enum { CELL_WIDTH = 1024, CELL_BASE = 16 };

// Tells the owner of the vector which member changed. guess: name
inline void ReportOriginChange(CNetworkOriginCellCoordQuantizedVector* pOrigin, uint32_t nOffset) {
    if (pOrigin->m_pChainEntity)
        pOrigin->m_pChainEntity->NetworkStateChanged(pOrigin, nOffset, -1, -1);
}

inline float QuantizedPosition(const uint8_t* pQuantizedFloat) {
    return reinterpret_cast<const CQuantizedFloatSlot*>(pQuantizedFloat)->m_flValue;
}

// client.dll:0x71c250, server.dll:0x7697d0 (187 B)
int SetOriginCellX(NetFieldSerializeContext_t* pContext, void* pUnused, const uint16_t* pValue) {
    CNetworkOriginCellCoordQuantizedVector* pOrigin = static_cast<CNetworkOriginCellCoordQuantizedVector*>(pContext->m_pTarget);
    uint16_t nCell = *pValue;
    if (pOrigin->m_cellX != nCell) {
        pOrigin->m_cellX = nCell;
        ReportOriginChange(pOrigin, offsetof(CNetworkOriginCellCoordQuantizedVector, m_cellX));
    }
    float flWorld = (nCell - CELL_BASE) * CELL_WIDTH + QuantizedPosition(pOrigin->m_vecX);
    if (pOrigin->m_vecValue.x != flWorld) {
        pOrigin->m_vecValue.x = flWorld;
        pOrigin->UpdateCell(0);
        ReportOriginChange(pOrigin, offsetof(CNetworkOriginCellCoordQuantizedVector, m_vecX));
        ReportOriginChange(pOrigin, offsetof(CNetworkOriginCellCoordQuantizedVector, m_cellX));
    }
    return 1;
}

// client.dll:0x71c060, server.dll:0x769280 (192 B)
int SetOriginCellZ(NetFieldSerializeContext_t* pContext, void* pUnused, const uint16_t* pValue) {
    CNetworkOriginCellCoordQuantizedVector* pOrigin = static_cast<CNetworkOriginCellCoordQuantizedVector*>(pContext->m_pTarget);
    uint16_t nCell = *pValue;
    if (pOrigin->m_cellZ != nCell) {
        pOrigin->m_cellZ = nCell;
        ReportOriginChange(pOrigin, offsetof(CNetworkOriginCellCoordQuantizedVector, m_cellZ));
    }
    float flWorld = (nCell - CELL_BASE) * CELL_WIDTH + QuantizedPosition(pOrigin->m_vecZ);
    if (pOrigin->m_vecValue.z != flWorld) {
        pOrigin->m_vecValue.z = flWorld;
        pOrigin->UpdateCell(2);
        ReportOriginChange(pOrigin, offsetof(CNetworkOriginCellCoordQuantizedVector, m_vecZ));
        ReportOriginChange(pOrigin, offsetof(CNetworkOriginCellCoordQuantizedVector, m_cellZ));
    }
    return 1;
}
