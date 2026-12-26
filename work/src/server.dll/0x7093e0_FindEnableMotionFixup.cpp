// src: public Source SDK game/server/props.cpp (the search for a CEnableMotionFixup among the children, CPhysicsProp::GetEnableMotionPosition);
//      str "point_enable_motion_fixup"; the caller 0x7090d0 reads the place of the result
#include "source2/server_entities.h"
#include "source2/entity_identity_match.h"
#include "source2/tier1/utlvector.h"

int GetAllChildren(CBaseEntity* pParent, CUtlVector<CBaseEntity*>& list); // server.dll:0x3ae1f0; public Source SDK hierarchy.h

inline bool FClassnameIs(CBaseEntity* pEntity, const char* szClassname) {
    return pEntity && IdentityClassMatches(pEntity->m_pEntity, szClassname);
}

// server.dll:0x7093e0 (218 B). guess: name
CBaseEntity* FindEnableMotionFixup(CBaseEntity* pEntity) {
    CUtlVector<CBaseEntity*> list;
    GetAllChildren(pEntity, list);
    for (int i = list.Count() - 1; i >= 0; --i) {
        if (FClassnameIs(list[i], "point_enable_motion_fixup"))
            return list[i];
    }
    return nullptr;
}
