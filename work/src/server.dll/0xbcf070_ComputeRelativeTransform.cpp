// src: public SDK vphysics/constraints.h helper ComputeRelativeTransform (called by CPhysFixed server.dll:0x8aad21)
#include "source2/mathlib_types.h"

extern void MatrixInverseGeneral(const matrix3x4_t& in, matrix3x4_t& out); // src: server.dll:0xb8c8c0
extern void SetIdentityMatrix(matrix3x4_t& matrix);                        // src: server.dll:0xb8e9b0
extern void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out); // src: server.dll:0xb8ad30

class IPhysicsObjectTransform {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29();
    virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34();
    virtual void Slot35(); virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43(); virtual void Slot44();
    virtual void Slot45(); virtual void Slot46(); virtual void Slot47(); virtual void Slot48(); virtual void Slot49();
    virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53();
    virtual matrix3x4_t GetPositionMatrix() const; // slot 54 (+0x1b0)
};

// server.dll:0xbcf070
void ComputeRelativeTransform(const IPhysicsObjectTransform* pRef, const IPhysicsObjectTransform* pAttached, matrix3x4_t& attachedRefXform) {
    matrix3x4_t refXform;
    if (pRef) {
        matrix3x4_t worldXform = pRef->GetPositionMatrix();
        MatrixInverseGeneral(worldXform, refXform);
    } else {
        SetIdentityMatrix(refXform);
    }

    matrix3x4_t attachedXform;
    if (pAttached) {
        attachedXform = pAttached->GetPositionMatrix();
    } else {
        SetIdentityMatrix(attachedXform);
    }

    ConcatTransforms(refXform, attachedXform, attachedRefXform);
}
