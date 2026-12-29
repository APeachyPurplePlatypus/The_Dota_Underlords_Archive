// src: RTTI (.?AVCSource2ServerSerializers@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!_V_strncpy).
// Reconstructed Source 2 server CSource2ServerSerializers method (1 RVA / 69 B):
//   GetSerializerName (0x748e00, 69 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_serializers.h"

// server.dll:0x748e00 (69 B)
void CSource2ServerSerializers::GetSerializerName(int32_t nIndex, char* pBuf, int32_t nBufLen, ServerSerializerDescPayload_t* pOutPayload) {
    ServerSerializerEntry_t* pEntry = m_vecSerializers[nIndex];
    _V_strncpy(pBuf, pEntry->m_pszName, nBufLen);
    *pOutPayload = pEntry->m_Payload;
}
