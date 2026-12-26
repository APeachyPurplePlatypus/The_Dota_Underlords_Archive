// src: RTTI (.?AVCPointOffScreenIndicatorUi@@ in client.dll); schema class bindings in client.dll .data.
// Schema class ops (ops 2..6: new, delete, construct in place, destruct in place, Schema_DynamicBinding)
// for 1 open client.dll PointClientUIWorldPanel entity class (flat MI hierarchy, IParticlePropertyOuter tail to +0x6e8):
//   0x0812d0 (230 B) CPointOffScreenIndicatorUi

#include <stddef.h>
#include <stdint.h>
#include "source2/schemasystem/schema_class_binding.h"

// ---- Flat MI base interfaces (exact RTTI base names and subobject offsets) ----
class IHandleEntity {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding() = 0; // slot 0 (+0x00)
    virtual ~IHandleEntity();                                 // slot 1 (+0x08)
};

class CEntityInstance : public IHandleEntity {
public:
    uint8_t m_InstanceData[0x30]; // +0x08..+0x38 // RULE-EXCEPTION: filler-member, opaque CEntityInstance prefix
};
static_assert(sizeof(CEntityInstance) == 0x38, "CEntityInstance size");

class IPredictionCopyable {
public:
    virtual void PredictionCopyStub(); // slot 0
};
static_assert(sizeof(IPredictionCopyable) == 0x08, "IPredictionCopyable size");

class IParticlePropertyOuter {
public:
    virtual void ParticlePropertyStub(); // slot 0
    uint8_t m_EntityToModelTail[0x6a0]; // +0x048..+0x6e8 // RULE-EXCEPTION: filler-member, opaque C_BaseEntity..C_BaseModelEntity tail
};
static_assert(sizeof(IParticlePropertyOuter) == 0x6a8, "IParticlePropertyOuter size");

class IClientUIDialogListener {
public:
    virtual void DialogListenerStub();
};
static_assert(sizeof(IClientUIDialogListener) == 0x08, "IClientUIDialogListener size");

class C_PointClientUIWorldPanel : public CEntityInstance, public IPredictionCopyable, public IParticlePropertyOuter, public IClientUIDialogListener {
public:
    C_PointClientUIWorldPanel(); // src: client.dll:0x07e820
    uint8_t m_WorldPanelData[0x238]; // +0x6f0..+0x928 // RULE-EXCEPTION: filler-member, opaque C_PointClientUIWorldPanel fields
};
static_assert(sizeof(C_PointClientUIWorldPanel) == 0x928, "C_PointClientUIWorldPanel size");

// ---- 1. CPointOffScreenIndicatorUi (0x0812d0, 230 B, sizeof 0x938) ----
class CPointOffScreenIndicatorUi : public C_PointClientUIWorldPanel {
public:
    CPointOffScreenIndicatorUi() {
        m_pTargetPanel = nullptr;
        m_bBeenEnabled = false;
        m_bHide = false;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override;
    bool m_bBeenEnabled;      // +0x928
    bool m_bHide;             // +0x929
    uint16_t m_Align92A;      // +0x92a
    float m_flSeenTargetTime; // +0x92c
    void* m_pTargetPanel;     // +0x930
};
static_assert(offsetof(CPointOffScreenIndicatorUi, m_bBeenEnabled) == 0x928, "CPointOffScreenIndicatorUi::m_bBeenEnabled");
static_assert(offsetof(CPointOffScreenIndicatorUi, m_pTargetPanel) == 0x930, "CPointOffScreenIndicatorUi::m_pTargetPanel");
static_assert(sizeof(CPointOffScreenIndicatorUi) == 0x938, "CPointOffScreenIndicatorUi size");

// ---- Explicit template instantiation ----
template void* SchemaVirtualClassOps<CPointOffScreenIndicatorUi>(int, void*, const void*);
