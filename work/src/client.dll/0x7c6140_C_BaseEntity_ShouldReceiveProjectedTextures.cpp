// src: public Source SDK game/client/c_baseentity.cpp C_BaseEntity::ShouldReceiveProjectedTextures
#include "../../include/source2/client_entity_model.h"

enum { EF_NODRAW = 0x020, EF_NORECEIVESHADOW = 0x040 }; // public SDK const.h

// client.dll:0x7c6140 (160 B), slot 99
bool C_BaseEntity::ShouldReceiveProjectedTextures(int nFlags) {
    if (IsEffectActive(EF_NODRAW))
        return false;
    if (IsEffectActive(EF_NORECEIVESHADOW))
        return false;
    if (g_pModelInfo->GetModelType(GetEntityModel(this)) == mod_studio)
        return false;
    return true;
}
