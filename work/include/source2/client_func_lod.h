#pragma once
// src: schema (work/schemas/client.dll.json: C_Func_LOD sizeof 0x6f0 [2 fields])
//      RTTI (.?AVC_Func_LOD@@ in client.dll:0x7f85a0)
// Canonical Source 2 C_Func_LOD header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_networkvar.h"

extern void FuncLod_BaseOnDataChanged(C_BaseModelEntity* pEnt, int32_t nUpdateType); // src: client.dll:0x7ca2b0

class C_Func_LOD : public C_BaseModelEntity {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    // src: inline constructor in the schema class ops client.dll:0x7f8690 (5000 / 5800)
    C_Func_LOD() {
        m_nDisappearMinDist = 5000;
        m_nDisappearMaxDist = 5800;
    }

    CNetworkVarBase<int32_t> m_nDisappearMinDist; // +0x06e8
    CNetworkVarBase<int32_t> m_nDisappearMaxDist; // +0x06ec

    void OnDataChanged(int32_t nUpdateType); // src: client.dll:0x7f85a0
};
static_assert(offsetof(C_Func_LOD, m_nDisappearMinDist) == 0x6e8, "C_Func_LOD::m_nDisappearMinDist");
static_assert(offsetof(C_Func_LOD, m_nDisappearMaxDist) == 0x6ec, "C_Func_LOD::m_nDisappearMaxDist");
static_assert(sizeof(C_Func_LOD) == 0x6f0, "C_Func_LOD size");
