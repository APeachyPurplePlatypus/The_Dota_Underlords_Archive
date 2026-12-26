// src: schema CNetworkOriginCellCoordQuantizedVector; the counterpart of the field setters in 0x71c060_NetFieldSerializers_SetOriginCell.cpp.
#include "source2/client_entities.h"

// Tells the owner of the vector which member changed. guess: name
inline void ReportOriginChange(CNetworkOriginCellCoordQuantizedVector& origin, const void* pMember) {
    if (origin.m_pChainEntity)
        origin.m_pChainEntity->NetworkStateChanged(&origin, static_cast<uint32_t>(static_cast<const uint8_t*>(pMember) - reinterpret_cast<const uint8_t*>(&origin)), -1, -1);
}

// guess: name. Assigns a world position; every changed axis reports its quantized float and its cell.
// client.dll:0x71d9a0, server.dll:0x76b210 (249 B)
CNetworkOriginCellCoordQuantizedVector& NetworkOrigin_Assign(CNetworkOriginCellCoordQuantizedVector& origin, const Vector& vecValue) {
    for (int nAxis = 0; nAxis < 3; ++nAxis) {
        if (origin.m_vecValue[nAxis] != vecValue[nAxis]) {
            origin.m_vecValue[nAxis] = vecValue[nAxis];
            origin.UpdateCell(nAxis);
            ReportOriginChange(origin, (nAxis == 0) ? origin.m_vecX : (nAxis == 1) ? origin.m_vecY : origin.m_vecZ);
            ReportOriginChange(origin, (nAxis == 0) ? &origin.m_cellX : (nAxis == 1) ? &origin.m_cellY : &origin.m_cellZ);
        }
    }
    return origin;
}
