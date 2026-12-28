// src: data description of CBreakable (0x840420, input "SetMass"); str "Tried to call SetMass() on %s but it has no physics.\n"
#include "source2/server_breakable.h"
#include "source2/server_physics_object.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

// src: public Source SDK baseentity.h CBaseEntity::GetEntityName; same form as in server.dll:0x901690
inline CUtlSymbolLarge GetEntityName(const CBaseEntity* pEntity) { return CUtlSymbolLarge(pEntity->m_pEntity->m_name); }

// server.dll:0x8426e0 (215 B)
void CBreakable::InputSetMass(inputdata_t& inputdata) {
    IPhysicsObjectBody* pPhysicsObject = VPhysicsGetObject(this);
    if (pPhysicsObject)
        pPhysicsObject->SetMass(InputValueFloat(inputdata.value));
    else
        Warning("Tried to call SetMass() on %s but it has no physics.\n", GetEntityName(this).String());
}
