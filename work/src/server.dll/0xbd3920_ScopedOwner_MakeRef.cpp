// src: guess - construct scoped record containing vfunc[6] result and owner pointer (server.dll:0xbd3920)
#include <stdint.h>

struct ScopedOwnerRef;

extern void ScopedOwnerRef_Register(ScopedOwnerRef* pRef); // src: server.dll:0x095180

struct ScopedOwner {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void* GetTarget();

    // src: guess - populate output ScopedOwnerRef and invoke registration helper
    ScopedOwnerRef* MakeRef(ScopedOwnerRef* pOut);
};

struct ScopedOwnerRef {
    uint8_t m_nState;
    void* m_pTarget;
    ScopedOwner* m_pOwner;
};

ScopedOwnerRef* ScopedOwner::MakeRef(ScopedOwnerRef* pOut) {
    void* pTarget = GetTarget();
    pOut->m_nState = 0;
    pOut->m_pTarget = pTarget;
    pOut->m_pOwner = this;
    ScopedOwnerRef_Register(pOut);
    return pOut;
}
