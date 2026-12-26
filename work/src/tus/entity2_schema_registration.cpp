// src: RTTI (.?AVCSchemaRegistration_entity2@@); str "entity2";
//      disasm server.dll:0xb3e7c0 & client.dll:0xa6fe20 (274 B, 64 insns, 2-DLL twin = 548 B).
// Canonical recipe: area=engine (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/entity2_schema_registration.h"

bool CSchemaRegistration_entity2::ProcessRegistrationPhase(ISchemaSystemEntity2* pSchema, int nPhase, void* pArg) {
    const char* pszMod = GetEntity2SchemaModule();
    if (nPhase == 0) {
        Entity2_InitVariantSchemaTypes();
    } else if (nPhase == 1) {
        pSchema->RegisterPhase1A(pszMod, "entity2", g_aEntity2SchemaTypes, 43, &g_Entity2DescA);
        pSchema->RegisterPhase1B(pszMod, "entity2", g_aEntity2SchemaTypes, 43, &g_Entity2DescB);
    } else if (nPhase == 2) {
        if (!pSchema->RegisterPhase2(pszMod, "entity2", g_aEntity2SchemaTypes, 43, &g_Entity2DescC, pArg)) {
            return false;
        }
    } else if (nPhase == 3) {
        pSchema->RegisterPhase3(&g_Entity2DescC);
    }
    ++g_nEntity2SchemaPhase;
    return true;
}
