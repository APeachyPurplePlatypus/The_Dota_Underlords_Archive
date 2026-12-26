// src: RTTI (.?AVCPointOffScreenIndicatorUi@@ in client.dll:0x080480, 122 B)
//      client.dll:0x07eac0 (base dtor)
// Canonical Source 2 CPointOffScreenIndicatorUi scalar deleting dtor (size 0x938).

#include <stddef.h>
#include <stdint.h>

struct PointIndicatorBackref {
    uint8_t m_aHead[0x8c8]; // +0x000..+0x8c8 // RULE-EXCEPTION: filler-member, opaque target panel
    void* m_pOwner;         // +0x8c8
};

class C_PointClientUIWorldPanel {
public:
    virtual ~C_PointClientUIWorldPanel(); // src: client.dll:0x07eac0
    uint8_t m_aPad08[0x30]; // +0x08..+0x38 // RULE-EXCEPTION: filler-member, opaque base prefix
};

class IPredictionCopyable {
public:
    virtual void Placeholder1() {}
};

class IParticlePropertyOuter {
public:
    virtual void Placeholder2() {}
    uint8_t m_aMid[0x6a0]; // +0x48..+0x6e8 // RULE-EXCEPTION: filler-member, opaque entity fields
};

class IClientUIDialogListener {
public:
    virtual void Placeholder3() {}
    uint8_t m_aTail[0x240]; // +0x6f0..+0x930 // RULE-EXCEPTION: filler-member, opaque ui fields
};

class CPointOffScreenIndicatorUi : public C_PointClientUIWorldPanel, public IPredictionCopyable, public IParticlePropertyOuter, public IClientUIDialogListener {
public:
    PointIndicatorBackref* m_pTarget; // +0x930

    CPointOffScreenIndicatorUi();
    ~CPointOffScreenIndicatorUi() override {
        if (m_pTarget) {
            m_pTarget->m_pOwner = nullptr;
        }
    }
};
static_assert(offsetof(CPointOffScreenIndicatorUi, m_pTarget) == 0x930, "m_pTarget");
static_assert(sizeof(CPointOffScreenIndicatorUi) == 0x938, "CPointOffScreenIndicatorUi size");

// Emit implicit scalar deleting dtor (client.dll:0x080480, 122 B)
CPointOffScreenIndicatorUi::CPointOffScreenIndicatorUi() {}
