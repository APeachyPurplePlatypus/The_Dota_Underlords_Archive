#pragma once
// point_playermoveconstraint. src: RTTI .?AVCPointPlayerMoveConstraint@@; schema CPointPlayerMoveConstraint (server.dll);
//      public Source SDK game/server/point_playermoveconstraint.cpp
#include "server_entities.h"
#include "tier1/utlvector.h"

struct inputdata_t;

class CPointPlayerMoveConstraint : public CBaseEntity {
public:
    void ConstraintThink();                    // server.dll:0x8ffb30 (628 B)
    void InputTurnOff(inputdata_t& inputdata); // server.dll:0x8ffa30 (249 B)

    float m_flRadius;                                   // +0x440
    float m_flConstraintWidth;                          // +0x444
    float m_flSpeedFactor;                              // +0x448
    float m_flRadiusSquared;                            // +0x44c
    CUtlVector<CHandle<CBaseEntity>> m_hConstrainedPlayers; // +0x450
    CEntityOutput m_OnConstraintBroken;                 // +0x468
};
static_assert(offsetof(CPointPlayerMoveConstraint, m_hConstrainedPlayers) == 0x450, "CPointPlayerMoveConstraint::m_hConstrainedPlayers");
static_assert(sizeof(CPointPlayerMoveConstraint) == 0x490, "CPointPlayerMoveConstraint size");
