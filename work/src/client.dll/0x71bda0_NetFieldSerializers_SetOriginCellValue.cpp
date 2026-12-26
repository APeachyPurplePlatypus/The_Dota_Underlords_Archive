// src: str "celly" / "cellz" (value callbacks of the cell serializers, see 0x71c060_NetFieldSerializers_SetOriginCell.cpp);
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

// client.dll:0x71bda0, server.dll:0x768fc0 (229 B)
int SetOriginCellZ(NetFieldSerializeContext_t* pContext, void* pUnused, const NetFieldValue_t* pValue) {
    if (pValue->m_nType != NET_FIELD_VALUE_INT || pValue->m_nComponents != 1)
        return 0;

    CNetworkOriginCellCoordQuantizedVector* pOrigin = static_cast<CNetworkOriginCellCoordQuantizedVector*>(pContext->m_pTarget);
    uint16_t nCell = static_cast<uint16_t>(pValue->m_ulInteger);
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

// client.dll:0x71be90, server.dll:0x7690b0 (230 B)
int SetOriginCellY(NetFieldSerializeContext_t* pContext, void* pUnused, const NetFieldValue_t* pValue) {
    if (pValue->m_nType != NET_FIELD_VALUE_INT || pValue->m_nComponents != 1)
        return 0;

    CNetworkOriginCellCoordQuantizedVector* pOrigin = static_cast<CNetworkOriginCellCoordQuantizedVector*>(pContext->m_pTarget);
    uint16_t nCell = static_cast<uint16_t>(pValue->m_ulInteger);
    if (pOrigin->m_cellY != nCell) {
        pOrigin->m_cellY = nCell;
        ReportOriginChange(pOrigin, offsetof(CNetworkOriginCellCoordQuantizedVector, m_cellY));
    }
    float flWorld = (nCell - CELL_BASE) * CELL_WIDTH + QuantizedPosition(pOrigin->m_vecY);
    if (pOrigin->m_vecValue.y != flWorld) {
        pOrigin->m_vecValue.y = flWorld;
        pOrigin->UpdateCell(1);
        ReportOriginChange(pOrigin, offsetof(CNetworkOriginCellCoordQuantizedVector, m_vecY));
        ReportOriginChange(pOrigin, offsetof(CNetworkOriginCellCoordQuantizedVector, m_cellY));
    }
    return 1;
}
