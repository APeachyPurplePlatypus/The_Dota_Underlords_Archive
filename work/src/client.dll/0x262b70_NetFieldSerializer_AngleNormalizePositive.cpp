// src: str "angle_normalize_positive" (client.dll:0x262bc0, server.dll:0x3adec0)
#include "source2/network_field_serializer_proxies.h"

float AngleNormalizePositive(float angle); // src: client.dll:0xad58c0, server.dll:0xb88b00

// client.dll:0x262b70, server.dll:0x3ade70 (51 B)
int GetAngleNormalizedPositive(NetFieldSerializeContext_t* pContext, void* pUnused, NetFieldValue_t* pOut) {
    pOut->SetFloat(AngleNormalizePositive(*static_cast<const float*>(pContext->m_pField)));
    return 1;
}
