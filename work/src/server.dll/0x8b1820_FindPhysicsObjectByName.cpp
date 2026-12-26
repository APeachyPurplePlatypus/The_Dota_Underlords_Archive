// src: str "entity %s at %s has physics attachment to more than one entity with the name %s!!!\n"; public Source SDK
//      game/server/physconstraint.cpp FindPhysicsObjectByName.
#include <string.h>
#include "source2/server_entity_name_search.h"
#include "source2/tier1/fmtstr.h"
#include "source2/server_phys_world.h"

__declspec(dllimport) void DevWarning(const char* pMsg, ...); // src: imp:tier0.dll!DevWarning (0xc4c840)

#define VecToString(v) (static_cast<const char*>(CFmtStr("(%f, %f, %f)", (v).x, (v).y, (v).z))) // public Source SDK fmtstr.h

inline const char* GetClassname(CBaseEntity* pEntity) { return pEntity->m_pEntity->GetClassname(); }

inline int V_strlen(const char* pStr) { return (int)strlen(pStr); } // public Source SDK strtools.h

// server.dll:0x8b1820 (615 B)
IPhysicsObjectBody* FindPhysicsObjectByName(const char* pName, CBaseEntity* pErrorEntity) {
    if (!pName || !V_strlen(pName))
        return nullptr;

    CBaseEntity* pEntity = nullptr;
    IPhysicsObjectBody* pBestObject = nullptr;
    while (1) {
        pEntity = FindEntityByName(pEntity, pName, pErrorEntity);
        if (!pEntity)
            break;
        if (EntityPhysicsObjectAggregate(pEntity)) {
            if (pBestObject) {
                const char* pErrorName = pErrorEntity ? GetClassname(pErrorEntity) : "Unknown";
                Vector origin = pErrorEntity ? pErrorEntity->m_pGameSceneNode->GetAbsOrigin() : vec3_origin;
                DevWarning("entity %s at %s has physics attachment to more than one entity with the name %s!!!\n", pErrorName, VecToString(origin), pName);
                while ((pEntity = FindEntityByName(pEntity, pName, pErrorEntity)) != nullptr) {
                    DevWarning("Found %s\n", GetClassname(pEntity));
                }
                break;
            }
            pBestObject = EntityPhysicsObjectAggregate(pEntity)->GetBody(0);
        }
    }
    return pBestObject;
}
