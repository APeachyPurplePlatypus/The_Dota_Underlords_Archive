// src: public SDK vphysics/constraints.h constraint_lengthparams_t::InitWorldspace (same body); called by
//      CPhysLength's constraint creation (server.dll:0x8abb14) after the SDK defaults of the break parameters.
#include "source2/server_phys_hinge.h"
#include "source2/mathlib/vector_inlines.h"

class IPhysicsObjectSpace {
public:
    virtual void ObjectSlot0(); virtual void ObjectSlot1(); virtual void ObjectSlot2(); virtual void ObjectSlot3(); virtual void ObjectSlot4();
    virtual void ObjectSlot5(); virtual void ObjectSlot6(); virtual void ObjectSlot7(); virtual void ObjectSlot8(); virtual void ObjectSlot9();
    virtual void ObjectSlot10(); virtual void ObjectSlot11(); virtual void ObjectSlot12(); virtual void ObjectSlot13(); virtual void ObjectSlot14();
    virtual void ObjectSlot15(); virtual void ObjectSlot16(); virtual void ObjectSlot17(); virtual void ObjectSlot18(); virtual void ObjectSlot19();
    virtual void ObjectSlot20(); virtual void ObjectSlot21(); virtual void ObjectSlot22(); virtual void ObjectSlot23(); virtual void ObjectSlot24();
    virtual void ObjectSlot25(); virtual void ObjectSlot26(); virtual void ObjectSlot27(); virtual void ObjectSlot28(); virtual void ObjectSlot29();
    virtual void ObjectSlot30(); virtual void ObjectSlot31(); virtual void ObjectSlot32(); virtual void ObjectSlot33(); virtual void ObjectSlot34();
    virtual void ObjectSlot35(); virtual void ObjectSlot36(); virtual void ObjectSlot37(); virtual void ObjectSlot38(); virtual void ObjectSlot39();
    virtual void ObjectSlot40(); virtual void ObjectSlot41(); virtual void ObjectSlot42(); virtual void ObjectSlot43(); virtual void ObjectSlot44();
    virtual void ObjectSlot45(); virtual void ObjectSlot46(); virtual void ObjectSlot47(); virtual void ObjectSlot48(); virtual void ObjectSlot49();
    virtual void ObjectSlot50(); virtual void ObjectSlot51(); virtual void ObjectSlot52(); virtual void ObjectSlot53(); virtual void ObjectSlot54();
    virtual void ObjectSlot55(); virtual void ObjectSlot56(); virtual void ObjectSlot57(); virtual void ObjectSlot58(); virtual void ObjectSlot59();
    virtual void ObjectSlot60(); virtual void ObjectSlot61(); virtual void ObjectSlot62(); virtual void ObjectSlot63(); virtual void ObjectSlot64();
    virtual void ObjectSlot65(); virtual void ObjectSlot66(); virtual void ObjectSlot67(); virtual void ObjectSlot68(); virtual void ObjectSlot69();
    virtual void ObjectSlot70(); virtual void ObjectSlot71(); virtual void ObjectSlot72(); virtual void ObjectSlot73(); virtual void ObjectSlot74();
    virtual void ObjectSlot75(); virtual void ObjectSlot76(); virtual void ObjectSlot77(); virtual void ObjectSlot78(); virtual void ObjectSlot79();
    virtual void ObjectSlot80(); virtual void ObjectSlot81(); virtual void ObjectSlot82(); virtual void ObjectSlot83(); virtual void ObjectSlot84();
    virtual void ObjectSlot85(); virtual void ObjectSlot86(); virtual void ObjectSlot87(); virtual void ObjectSlot88(); virtual void ObjectSlot89();
    virtual void ObjectSlot90(); virtual void ObjectSlot91(); virtual void ObjectSlot92(); virtual void ObjectSlot93(); virtual void ObjectSlot94();
    virtual void ObjectSlot95(); virtual void ObjectSlot96(); virtual void ObjectSlot97(); virtual void ObjectSlot98(); virtual void ObjectSlot99();
    virtual void ObjectSlot100(); virtual void ObjectSlot101(); virtual void ObjectSlot102(); virtual void ObjectSlot103(); virtual void ObjectSlot104();
    virtual void ObjectSlot105(); virtual void ObjectSlot106(); virtual void ObjectSlot107(); virtual void ObjectSlot108(); virtual void ObjectSlot109();
    virtual void ObjectSlot110();
    virtual Vector WorldToLocal(const Vector& vecWorldPosition) const; // slot 111 (+0x378)
};

struct constraint_lengthparams_t {
    void InitWorldspace(const IPhysicsObjectSpace* pRef, const IPhysicsObjectSpace* pAttached, const Vector& refPosition, const Vector& attachedPosition, bool rigid);

    constraint_breakableparams_t constraint; // +0x00
    Vector objectPosition[2];                // +0x18 the two attachment points in object space
    float totalLength;                       // +0x30
    float minLength;                         // +0x34
};
static_assert(offsetof(constraint_lengthparams_t, totalLength) == 0x30, "constraint_lengthparams_t::totalLength");

static inline float DistanceBetween(const Vector& a, const Vector& b) {
    Vector delta;
    delta.x = a.x - b.x;
    delta.y = a.y - b.y;
    delta.z = a.z - b.z;
    return FastSqrt(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
}

// server.dll:0xbcf220
void constraint_lengthparams_t::InitWorldspace(const IPhysicsObjectSpace* pRef, const IPhysicsObjectSpace* pAttached, const Vector& refPosition, const Vector& attachedPosition, bool rigid) {
    if (pRef)
        objectPosition[0] = pRef->WorldToLocal(refPosition);
    else
        objectPosition[0] = refPosition;

    if (pAttached)
        objectPosition[1] = pAttached->WorldToLocal(attachedPosition);
    else
        objectPosition[1] = attachedPosition;

    totalLength = DistanceBetween(refPosition, attachedPosition);
    minLength = rigid ? totalLength : 0;
}
