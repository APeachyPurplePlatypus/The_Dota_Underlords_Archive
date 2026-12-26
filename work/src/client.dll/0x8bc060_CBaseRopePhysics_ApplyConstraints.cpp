// src: RTTI (.?AVCBaseRopePhysics@@, client.dll:0x8bc060 cat=engine cls=CBaseRopePhysics),
//      Source SDK 2013 game/client/rope_physics.cpp (CBaseRopePhysics::ApplyConstraints),
//      shared layout in work/include/source2/client_rope_keyframe.h.

#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/client_rope_keyframe.h"

class CSimplePhysicsHelper {
public:
    virtual void GetNodeForces(CSimplePhysics::CNode* pNodes, int iNode, Vector* pAccel) = 0;
    virtual void ApplyConstraints(CSimplePhysics::CNode* pNodes, int nNodes) = 0;
};

inline Vector Vector::operator-(const Vector& v) const {
    return { x - v.x, y - v.y, z - v.z };
}

inline Vector Vector::operator*(float fl) const {
    return { x * fl, y * fl, z * fl };
}

static inline Vector operator*(float fl, const Vector& v) {
    return { fl * v.x, fl * v.y, fl * v.z };
}

void CBaseRopePhysics::ApplyConstraints(CSimplePhysics::CNode* pNodes, int nNodes) {
    for (int iIter = 0; iIter < 3; ++iIter) {
        for (int i = 0; i < m_nNodes - 1; ++i) {
            CRopeSpring* pSpring = &m_pSprings[i];
            Vector vTo = pSpring->m_pNode1->m_vPos - pSpring->m_pNode2->m_vPos;
            float flDistSqr = vTo.x * vTo.x + vTo.y * vTo.y + vTo.z * vTo.z;

            float flMaxDistSqr = (m_flNodeDist != 0.0f) ? m_flNodeDist : m_flNodeDistances[i];
            if (flDistSqr > flMaxDistSqr) {
                float flScale = 1.0f - (m_flTotalLength / sqrtf(flDistSqr));
                pSpring->m_pNode1->m_vPos -= (flScale * vTo) * 0.5f;
                pSpring->m_pNode2->m_vPos += (flScale * vTo) * 0.5f;
            }
        }

        if (m_pDelegate) {
            static_cast<CSimplePhysicsHelper*>(m_pDelegate)->ApplyConstraints(pNodes, nNodes);
        }
    }
}
