#pragma once
// src: RTTI (.?AVCBodyComponent@@, .?AVC_BodyComponentBaseAnimatingOverlay@@ in client.dll)
//      str ("CBodyComponent", "AddVelocity", "AddImpulseAtPosition" in client.dll:0x249f37)
//      disasm client.dll:0x24b610, 0x24b6c0, 0x24b800, 0x24b890, 0x24b900 (5 roots / 13 .pdata rows, 586 B)
// Canonical Source 2 CBodyComponent physics & sequence script methods
// (reads client_body_component_base_animating.h, client_entities.h, client_base_animating_controller.h 100% read-only; 0 ODR collisions).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_body_component_base_animating.h"

// Physics body interface for CBodyComponent::AddVelocity / AddImpulseAtPosition (0x24b610, 0x24b6c0 — exact-refs!)
class IBodyPhysicsObject {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60();
    virtual void AddLinearVelocity(const Vector& vel);                       // slot 61 (+0x1e8)
    virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65();
    virtual void AddAngularVelocity(const Vector& angVel);                   // slot 66 (+0x210)
    virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71();
    virtual void v72();
    virtual void AddImpulseAtPosition(const Vector& impulse, const Vector& pos); // slot 73 (+0x248)
};

class IBodyPhysicsAggregate {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual int32_t GetBodyCount();                   // slot 12 (+0x60)
    virtual void v13();
    virtual IBodyPhysicsObject* GetBody(int32_t idx); // slot 14 (+0x70)
};

// Extended animation controller slots (+0xa8 SequenceDuration, +0xb8 SetSequenceWithReset)
class IBodyAnimControllerVTable {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual float GetSequenceDuration(int32_t nSeq);             // slot 21 (+0xa8)
    virtual void v22();
    virtual void SetSequenceReset(int32_t nSeq, int32_t nReset); // slot 23 (+0xb8)
};

struct CBodySequenceHandle {
    int32_t m_nValue;
    CBodySequenceHandle() {}
    explicit CBodySequenceHandle(int32_t v) : m_nValue(v) {}
};
static_assert(sizeof(CBodySequenceHandle) == 4, "CBodySequenceHandle size");

class CBodyComponentPhysicsOps : public CBodyComponent {
public:
    void AddVelocity(const Vector& vel, const Vector& angVel);               // src: client.dll:0x24b610 (7ch, exact-refs)
    void AddImpulseAtPosition(const Vector& impulse, const Vector& pos);     // src: client.dll:0x24b6c0 (3ch, exact-refs)
    void ResetSequenceByName(const char* pszName);                           // src: client.dll:0x24b800 (1ch)
    float GetSequenceDurationByName(const char* pszName);                    // src: client.dll:0x24b890 (1ch)
    CBodySequenceHandle LookupSequenceByName(const char* pszName);           // src: client.dll:0x24b900 (1ch)
};
