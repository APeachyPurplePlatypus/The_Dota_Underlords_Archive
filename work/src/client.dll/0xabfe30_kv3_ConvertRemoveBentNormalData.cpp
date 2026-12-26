// src: str "BentNormalData"; client.dll:0xabfe30, server.dll:0xb73010 (218 B x2) KV3 ModelDoc format conversion
// Same translation unit as work/src/tus/kv3_modeldoc_conversions.cpp (RemoveKV3ObjectsOfClass host 0x2942a0 /
// client 0xac3490): the TU is included unchanged so the helper is defined here, as in the shipped build, where it is
// inlined one level into this conversion. The call is written plainly; the inlining comes from the area recipe.
// Recipe: tier1 area, 14.29 valve /Ob3 /fp:fast (work/notes/recipe-adoption-2026-11-28.md); without /Ob3: 30 B call.
// Replaces the hand-expanded copy in work/src/tus/tier1_kv3_buf_p23.cpp (coordinator rebind spec
// work/cal/i1/rebind_bent.json).

#include "../tus/kv3_modeldoc_conversions.cpp"

int ConvertRemoveBentNormalData(CKV3FormatConversionContext* pCtx) {
    RemoveKV3ObjectsOfClass(pCtx->m_pRoot, "BentNormalData");
    return 1;
}
