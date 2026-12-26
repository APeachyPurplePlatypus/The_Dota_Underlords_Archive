#pragma once
// Direction vectors of an entity. src: public Source SDK game/server/baseentity.cpp CBaseEntity::GetVectors; the entity matrix
// carries the scale of the scene node, which is divided out.
#include "server_entities.h"

class CBaseEntityVectorOps : public CBaseEntity {
public:
    void GetVectors(Vector* pForward, Vector* pRight, Vector* pUp); // server.dll:0x3a95b0 (275 B, slot 64 of .?AVCBaseEntity@@)
};
static_assert(sizeof(CBaseEntityVectorOps) == sizeof(CBaseEntity), "CBaseEntityVectorOps adds no fields");
