// src: RTTI (.?AVCInfoData@@);
//      disasm server.dll:0x43de40 (54 B, Track B legacy src=None rebind, str "QueryVector" @ 0x43eb6a).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/server_info_data_g13.h"

Vector CInfoData::QueryVector(CUtlStringToken tok, Vector defaultVal) { // src: server.dll:0x43de40 (54 B)
    return m_VectorMap.QueryValue(tok.m_nHashCode, defaultVal);
}
