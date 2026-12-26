// src: CBaseEntity data-description table (server.dll 0x7d22c0): inputs "SetParentAttachment" (0x7da210) and
//      "SetParentAttachmentMaintainOffset" (0x7da280); str "SetParentAttachment", "SetParentAttachmentMaintainOffset".
// Source SDK form: both inputs forward the attachment name to SetParentAttachment, the second keeping the offset.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast (+ /Iwork/include).
#include "include/w165_variant_string.h" // shared CBaseEntity (server_entities.h) + VariantString

void CBaseEntity::InputSetParentAttachment(inputdata_t& inputdata)
{
    SetParentAttachment("SetParentAttachment", VariantString(inputdata.value), false);
}

void CBaseEntity::InputSetParentAttachmentMaintainOffset(inputdata_t& inputdata)
{
    SetParentAttachment("SetParentAttachmentMaintainOffset", VariantString(inputdata.value), true);
}
