// src: public Source SDK 2013 game/client/glow_outline_effect.h (CGlowObject, CGlowObjectManager, GlowObjectDefinition_t);
//      client.dll:0x5d6f70 (349 B), callee CGlowProperty::SetGlowType (0x863150)
#include "source2/client_glow_object.h"

void CGlowObject::SetEntity(C_BaseModelEntity* pEntity) {
    GlowObjectManager().SetEntity(m_nGlowObjectHandle, pEntity);
}
