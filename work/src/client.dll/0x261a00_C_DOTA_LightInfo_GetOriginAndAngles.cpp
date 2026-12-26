// src: RTTI (.?AVC_DOTA_LightInfo@@ in client.dll:0x261a00)
// src: guess - get entity origin and angles from attached physics object or abs transform
// Reconstructed C_DOTA_LightInfo::GetOriginAndAngles (client.dll:0x261a00, 305 B).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"

struct LightInfoPhysicsObj {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61();
    virtual const Vector& GetOrigin(Vector* pOut); // slot 62 (+0x1f0)
    virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66();
    virtual const Vector& GetAngles(Vector* pOut); // slot 67 (+0x218)
};

struct LightInfoPhysicsList {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual int32_t GetCount();                    // slot 12 (+0x60)
    virtual void v13();
    virtual LightInfoPhysicsObj* GetItem(int32_t); // slot 14 (+0x70)
};

struct LightInfoPhysicsHolder {
    uint8_t m_bHolderHeader[0x250];      // +0x00..+0x250 // RULE-EXCEPTION: filler-member, opaque physics holder prefix
    LightInfoPhysicsList* m_pObjects;    // +0x250
};

struct LightInfoSceneNode {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08();
    virtual LightInfoPhysicsHolder* GetPhysicsHolder(); // slot 9 (+0x48)
};

struct LightInfoBodyComponent {
    void* m_pVTable;              // +0x00
    LightInfoSceneNode* m_pNode;  // +0x08
};

extern void Entity_CalcAbsOrigin(void* pEnt); // src: client.dll:0x7cace0

class C_DOTA_LightInfo {
public:
    virtual void v00();

    uint8_t m_bPrefix08[0x40];           // +0x08..+0x48 // RULE-EXCEPTION: filler-member, opaque C_BaseEntity prefix
    LightInfoBodyComponent* m_pBody;     // +0x48
    uint8_t m_bBodyToOrigin[0x2d0];      // +0x50..+0x320 // RULE-EXCEPTION: filler-member, opaque C_BaseEntity span
    Vector m_vecAbsOrigin;               // +0x320
    uint8_t m_bOriginToMoveType[0x81];   // +0x32c..+0x3ad // RULE-EXCEPTION: filler-member, opaque C_BaseEntity span
    uint8_t m_nMoveType;                 // +0x3ad
    uint8_t m_bMoveTypeToAngles[0xce];   // +0x3ae..+0x47c // RULE-EXCEPTION: filler-member, opaque C_BaseEntity span
    Vector m_angAbsRotation;             // +0x47c

    void GetOriginAndAngles(Vector* pOrigin, Vector* pAngles);
};
static_assert(offsetof(C_DOTA_LightInfo, m_pBody) == 0x48, "m_pBody");
static_assert(offsetof(C_DOTA_LightInfo, m_vecAbsOrigin) == 0x320, "m_vecAbsOrigin");
static_assert(offsetof(C_DOTA_LightInfo, m_nMoveType) == 0x3ad, "m_nMoveType");
static_assert(offsetof(C_DOTA_LightInfo, m_angAbsRotation) == 0x47c, "m_angAbsRotation");

void C_DOTA_LightInfo::GetOriginAndAngles(Vector* pOrigin, Vector* pAngles) {
    if (m_nMoveType == 6 && m_pBody) {
        LightInfoPhysicsHolder* pHolder = m_pBody->m_pNode->GetPhysicsHolder();
        if (pHolder) {
            LightInfoPhysicsList* pList = pHolder->m_pObjects;
            if (pList && pList->GetCount() > 0) {
                LightInfoPhysicsObj* pObj = pList->GetItem(0);
                if (pObj) {
                    if (pOrigin) {
                        Vector tmp;
                        *pOrigin = pObj->GetOrigin(&tmp);
                    }
                    if (pAngles) {
                        Vector tmp;
                        *pAngles = pObj->GetAngles(&tmp);
                    }
                    return;
                }
            }
        }
    }
    if (pOrigin) {
        Entity_CalcAbsOrigin(this);
        *pOrigin = m_vecAbsOrigin;
    }
    if (pAngles) {
        Vector tmp = m_angAbsRotation;
        pAngles->x = tmp.z;
        pAngles->y = tmp.x;
        pAngles->z = tmp.y;
    }
}
