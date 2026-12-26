// src: RTTI (.?AVCBaseTempEntity@@ and 23 .?AVCMsgTE*@@ classes in server.dll);
//      protobuf message names & SharedDtor semantics from work/protos/gen/te.pb.h / te.pb.cc;
//      UnknownFieldSet::ClearFallback matched at server.dll:0xad3390;
//      CBaseTempEntity listener-list dtor at server.dll:0x0b46f0 (0x48-byte base layout matches loopmodegame.h m_pNext at +0x40).
//      23 RVAs / 4,396 B, tier1 domain >= 0xb0fe80.
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#include <stddef.h>
#include <stdint.h>

namespace google {
namespace protobuf {

class UnknownFieldSet {
public:
    void* m_pFields; // +0x00
    void Clear() {
        if (m_pFields != nullptr) ClearFallback();
    }
private:
    void ClearFallback();
};

namespace internal {

class InternalMetadataWithArenaBase {
public:
    void* ptr_; // +0x00 (bit 0 marks heap-allocated Container)

    struct Container {
        UnknownFieldSet unknown_fields;
        void* arena;
        ~Container() {
            unknown_fields.Clear();
        }
    };

    bool have_unknown_fields() const {
        return (reinterpret_cast<uintptr_t>(ptr_) & 1) != 0;
    }

    Container* PtrValue() const {
        return reinterpret_cast<Container*>(reinterpret_cast<uintptr_t>(ptr_) & ~static_cast<uintptr_t>(1));
    }

    void* arena() const {
        if (have_unknown_fields()) {
            return PtrValue()->arena;
        } else {
            return PtrValue();
        }
    }

    ~InternalMetadataWithArenaBase() {
        if (have_unknown_fields() && arena() == nullptr) {
            delete PtrValue();
        }
        ptr_ = nullptr;
    }
};

} // namespace internal

class MessageLite {
public:
    virtual ~MessageLite() {}
};

} // namespace protobuf
} // namespace google

struct CBaseTempEntityListenerList {
    int32_t m_nCount;     // +0x00
    int32_t m_nAlign04;   // +0x04
    void* m_pMemory;      // +0x08
    uint64_t m_nAlloc;    // +0x10
    uint32_t m_nOwnerID;  // +0x18
    int32_t m_nDepth;     // +0x1c
    uint64_t m_nAux20;    // +0x20
    uint64_t m_nAux28;    // +0x28
    uint64_t m_nAux30;    // +0x30
    ~CBaseTempEntityListenerList();
};
static_assert(sizeof(CBaseTempEntityListenerList) == 0x38, "CBaseTempEntityListenerList size");

class CBaseTempEntity {
public:
    virtual ~CBaseTempEntity() {}
    CBaseTempEntityListenerList m_Listeners; // +0x08..+0x40
    CBaseTempEntity* m_pNext;                // +0x40
};
static_assert(offsetof(CBaseTempEntity, m_pNext) == 0x40, "CBaseTempEntity::m_pNext offset");
static_assert(sizeof(CBaseTempEntity) == 0x48, "CBaseTempEntity size");

struct CMsgTESubMessage {
    virtual ~CMsgTESubMessage();
};

class CMsgTEArmorRicochet;
extern CMsgTEArmorRicochet _CMsgTEArmorRicochet_default_instance_;
class CMsgTEArmorRicochet : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    CMsgTESubMessage* m_pSubMsg1; // +0x20
    virtual ~CMsgTEArmorRicochet() {
        if (this != &_CMsgTEArmorRicochet_default_instance_) {
            delete m_pSubMsg0;
            delete m_pSubMsg1;
        }
    }
};
class CTEArmorRicochetTempEntity : public CBaseTempEntity {
public:
    CMsgTEArmorRicochet m_Msg; // +0x48
};
extern CTEArmorRicochetTempEntity g_TEArmorRicochet;
// server.dll:0xc47c70 (194 B)
void __cdecl AtexitDestroyTEArmorRicochet() { g_TEArmorRicochet.~CTEArmorRicochetTempEntity(); }

class CMsgTEBeamEntPoint;
extern CMsgTEBeamEntPoint _CMsgTEBeamEntPoint_default_instance_;
class CMsgTEBeamEntPoint : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    CMsgTESubMessage* m_pSubMsg1; // +0x20
    CMsgTESubMessage* m_pSubMsg2; // +0x28
    virtual ~CMsgTEBeamEntPoint() {
        if (this != &_CMsgTEBeamEntPoint_default_instance_) {
            delete m_pSubMsg0;
            delete m_pSubMsg1;
            delete m_pSubMsg2;
        }
    }
};
class CTEBeamEntPointTempEntity : public CBaseTempEntity {
public:
    CMsgTEBeamEntPoint m_Msg; // +0x48
};
extern CTEBeamEntPointTempEntity g_TEBeamEntPoint;
// server.dll:0xc47d40 (216 B)
void __cdecl AtexitDestroyTEBeamEntPoint() { g_TEBeamEntPoint.~CTEBeamEntPointTempEntity(); }

class CMsgTEBeamEnts;
extern CMsgTEBeamEnts _CMsgTEBeamEnts_default_instance_;
class CMsgTEBeamEnts : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    virtual ~CMsgTEBeamEnts() {
        if (this != &_CMsgTEBeamEnts_default_instance_) {
            delete m_pSubMsg0;
        }
    }
};
class CTEBeamEntsTempEntity : public CBaseTempEntity {
public:
    CMsgTEBeamEnts m_Msg; // +0x48
};
extern CTEBeamEntsTempEntity g_TEBeamEnts;
// server.dll:0xc47e20 (172 B)
void __cdecl AtexitDestroyTEBeamEnts() { g_TEBeamEnts.~CTEBeamEntsTempEntity(); }

class CMsgTEBeamPoints;
extern CMsgTEBeamPoints _CMsgTEBeamPoints_default_instance_;
class CMsgTEBeamPoints : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    CMsgTESubMessage* m_pSubMsg1; // +0x20
    CMsgTESubMessage* m_pSubMsg2; // +0x28
    virtual ~CMsgTEBeamPoints() {
        if (this != &_CMsgTEBeamPoints_default_instance_) {
            delete m_pSubMsg0;
            delete m_pSubMsg1;
            delete m_pSubMsg2;
        }
    }
};
class CTEBeamPointsTempEntity : public CBaseTempEntity {
public:
    CMsgTEBeamPoints m_Msg; // +0x48
};
extern CTEBeamPointsTempEntity g_TEBeamPoints;
// server.dll:0xc47ed0 (216 B)
void __cdecl AtexitDestroyTEBeamPoints() { g_TEBeamPoints.~CTEBeamPointsTempEntity(); }

class CMsgTEBeamRing;
extern CMsgTEBeamRing _CMsgTEBeamRing_default_instance_;
class CMsgTEBeamRing : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    virtual ~CMsgTEBeamRing() {
        if (this != &_CMsgTEBeamRing_default_instance_) {
            delete m_pSubMsg0;
        }
    }
};
class CTEBeamRingTempEntity : public CBaseTempEntity {
public:
    CMsgTEBeamRing m_Msg; // +0x48
};
extern CTEBeamRingTempEntity g_TEBeamRing;
// server.dll:0xc47fb0 (172 B)
void __cdecl AtexitDestroyTEBeamRing() { g_TEBeamRing.~CTEBeamRingTempEntity(); }

class CMsgTEBloodStream;
extern CMsgTEBloodStream _CMsgTEBloodStream_default_instance_;
class CMsgTEBloodStream : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    CMsgTESubMessage* m_pSubMsg1; // +0x20
    virtual ~CMsgTEBloodStream() {
        if (this != &_CMsgTEBloodStream_default_instance_) {
            delete m_pSubMsg0;
            delete m_pSubMsg1;
        }
    }
};
class CTEBloodStreamTempEntity : public CBaseTempEntity {
public:
    CMsgTEBloodStream m_Msg; // +0x48
};
extern CTEBloodStreamTempEntity g_TEBloodStream;
// server.dll:0xc48060 (194 B)
void __cdecl AtexitDestroyTEBloodStream() { g_TEBloodStream.~CTEBloodStreamTempEntity(); }

class CMsgTEBSPDecal;
extern CMsgTEBSPDecal _CMsgTEBSPDecal_default_instance_;
class CMsgTEBSPDecal : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    CMsgTESubMessage* m_pSubMsg1; // +0x20
    CMsgTESubMessage* m_pSubMsg2; // +0x28
    virtual ~CMsgTEBSPDecal() {
        if (this != &_CMsgTEBSPDecal_default_instance_) {
            delete m_pSubMsg0;
            delete m_pSubMsg1;
            delete m_pSubMsg2;
        }
    }
};
class CTEBSPDecalTempEntity : public CBaseTempEntity {
public:
    CMsgTEBSPDecal m_Msg; // +0x48
};
extern CTEBSPDecalTempEntity g_TEBSPDecal;
// server.dll:0xc48130 (216 B)
void __cdecl AtexitDestroyTEBSPDecal() { g_TEBSPDecal.~CTEBSPDecalTempEntity(); }

class CMsgTEBubbles;
extern CMsgTEBubbles _CMsgTEBubbles_default_instance_;
class CMsgTEBubbles : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    CMsgTESubMessage* m_pSubMsg1; // +0x20
    virtual ~CMsgTEBubbles() {
        if (this != &_CMsgTEBubbles_default_instance_) {
            delete m_pSubMsg0;
            delete m_pSubMsg1;
        }
    }
};
class CTEBubblesTempEntity : public CBaseTempEntity {
public:
    CMsgTEBubbles m_Msg; // +0x48
};
extern CTEBubblesTempEntity g_TEBubbles;
// server.dll:0xc48210 (194 B)
void __cdecl AtexitDestroyTEBubbles() { g_TEBubbles.~CTEBubblesTempEntity(); }

class CMsgTEBubbleTrail;
extern CMsgTEBubbleTrail _CMsgTEBubbleTrail_default_instance_;
class CMsgTEBubbleTrail : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    CMsgTESubMessage* m_pSubMsg1; // +0x20
    virtual ~CMsgTEBubbleTrail() {
        if (this != &_CMsgTEBubbleTrail_default_instance_) {
            delete m_pSubMsg0;
            delete m_pSubMsg1;
        }
    }
};
class CTEBubbleTrailTempEntity : public CBaseTempEntity {
public:
    CMsgTEBubbleTrail m_Msg; // +0x48
};
extern CTEBubbleTrailTempEntity g_TEBubbleTrail;
// server.dll:0xc482e0 (194 B)
void __cdecl AtexitDestroyTEBubbleTrail() { g_TEBubbleTrail.~CTEBubbleTrailTempEntity(); }

class CMsgTEDecal;
extern CMsgTEDecal _CMsgTEDecal_default_instance_;
class CMsgTEDecal : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    CMsgTESubMessage* m_pSubMsg1; // +0x20
    virtual ~CMsgTEDecal() {
        if (this != &_CMsgTEDecal_default_instance_) {
            delete m_pSubMsg0;
            delete m_pSubMsg1;
        }
    }
};
class CTEDecalTempEntity : public CBaseTempEntity {
public:
    CMsgTEDecal m_Msg; // +0x48
};
extern CTEDecalTempEntity g_TEDecal;
// server.dll:0xc483b0 (194 B)
void __cdecl AtexitDestroyTEDecal() { g_TEDecal.~CTEDecalTempEntity(); }

class CMsgTEEffectDispatch;
extern CMsgTEEffectDispatch _CMsgTEEffectDispatch_default_instance_;
class CMsgTEEffectDispatch : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    virtual ~CMsgTEEffectDispatch() {
        if (this != &_CMsgTEEffectDispatch_default_instance_) {
            delete m_pSubMsg0;
        }
    }
};
class CTEEffectDispatchTempEntity : public CBaseTempEntity {
public:
    CMsgTEEffectDispatch m_Msg; // +0x48
};
extern CTEEffectDispatchTempEntity g_TEEffectDispatch;
// server.dll:0xc48480 (172 B)
void __cdecl AtexitDestroyTEEffectDispatch() { g_TEEffectDispatch.~CTEEffectDispatchTempEntity(); }

class CMsgTEEnergySplash;
extern CMsgTEEnergySplash _CMsgTEEnergySplash_default_instance_;
class CMsgTEEnergySplash : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    CMsgTESubMessage* m_pSubMsg1; // +0x20
    virtual ~CMsgTEEnergySplash() {
        if (this != &_CMsgTEEnergySplash_default_instance_) {
            delete m_pSubMsg0;
            delete m_pSubMsg1;
        }
    }
};
class CTEEnergySplashTempEntity : public CBaseTempEntity {
public:
    CMsgTEEnergySplash m_Msg; // +0x48
};
extern CTEEnergySplashTempEntity g_TEEnergySplash;
// server.dll:0xc48530 (194 B)
void __cdecl AtexitDestroyTEEnergySplash() { g_TEEnergySplash.~CTEEnergySplashTempEntity(); }

class CMsgTEDust;
extern CMsgTEDust _CMsgTEDust_default_instance_;
class CMsgTEDust : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    CMsgTESubMessage* m_pSubMsg1; // +0x20
    virtual ~CMsgTEDust() {
        if (this != &_CMsgTEDust_default_instance_) {
            delete m_pSubMsg0;
            delete m_pSubMsg1;
        }
    }
};
class CTEDustTempEntity : public CBaseTempEntity {
public:
    CMsgTEDust m_Msg; // +0x48
};
extern CTEDustTempEntity g_TEDust;
// server.dll:0xc486d0 (194 B)
void __cdecl AtexitDestroyTEDust() { g_TEDust.~CTEDustTempEntity(); }

class CMsgTEGlowSprite;
extern CMsgTEGlowSprite _CMsgTEGlowSprite_default_instance_;
class CMsgTEGlowSprite : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    virtual ~CMsgTEGlowSprite() {
        if (this != &_CMsgTEGlowSprite_default_instance_) {
            delete m_pSubMsg0;
        }
    }
};
class CTEGlowSpriteTempEntity : public CBaseTempEntity {
public:
    CMsgTEGlowSprite m_Msg; // +0x48
};
extern CTEGlowSpriteTempEntity g_TEGlowSprite;
// server.dll:0xc487e0 (172 B)
void __cdecl AtexitDestroyTEGlowSprite() { g_TEGlowSprite.~CTEGlowSpriteTempEntity(); }

class CMsgTEImpact;
extern CMsgTEImpact _CMsgTEImpact_default_instance_;
class CMsgTEImpact : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    CMsgTESubMessage* m_pSubMsg1; // +0x20
    virtual ~CMsgTEImpact() {
        if (this != &_CMsgTEImpact_default_instance_) {
            delete m_pSubMsg0;
            delete m_pSubMsg1;
        }
    }
};
class CTEImpactTempEntity : public CBaseTempEntity {
public:
    CMsgTEImpact m_Msg; // +0x48
};
extern CTEImpactTempEntity g_TEImpact;
// server.dll:0xc48f90 (194 B)
void __cdecl AtexitDestroyTEImpact() { g_TEImpact.~CTEImpactTempEntity(); }

class CMsgTELargeFunnel;
extern CMsgTELargeFunnel _CMsgTELargeFunnel_default_instance_;
class CMsgTELargeFunnel : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    virtual ~CMsgTELargeFunnel() {
        if (this != &_CMsgTELargeFunnel_default_instance_) {
            delete m_pSubMsg0;
        }
    }
};
class CTELargeFunnelTempEntity : public CBaseTempEntity {
public:
    CMsgTELargeFunnel m_Msg; // +0x48
};
extern CTELargeFunnelTempEntity g_TELargeFunnel;
// server.dll:0xc49060 (172 B)
void __cdecl AtexitDestroyTELargeFunnel() { g_TELargeFunnel.~CTELargeFunnelTempEntity(); }

class CMsgTEMuzzleFlash;
extern CMsgTEMuzzleFlash _CMsgTEMuzzleFlash_default_instance_;
class CMsgTEMuzzleFlash : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    CMsgTESubMessage* m_pSubMsg1; // +0x20
    virtual ~CMsgTEMuzzleFlash() {
        if (this != &_CMsgTEMuzzleFlash_default_instance_) {
            delete m_pSubMsg0;
            delete m_pSubMsg1;
        }
    }
};
class CTEMuzzleFlashTempEntity : public CBaseTempEntity {
public:
    CMsgTEMuzzleFlash m_Msg; // +0x48
};
extern CTEMuzzleFlashTempEntity g_TEMuzzleFlash;
// server.dll:0xc49110 (194 B)
void __cdecl AtexitDestroyTEMuzzleFlash() { g_TEMuzzleFlash.~CTEMuzzleFlashTempEntity(); }

class CMsgTEPhysicsProp;
extern CMsgTEPhysicsProp _CMsgTEPhysicsProp_default_instance_;
class CMsgTEPhysicsProp : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    CMsgTESubMessage* m_pSubMsg1; // +0x20
    CMsgTESubMessage* m_pSubMsg2; // +0x28
    virtual ~CMsgTEPhysicsProp() {
        if (this != &_CMsgTEPhysicsProp_default_instance_) {
            delete m_pSubMsg0;
            delete m_pSubMsg1;
            delete m_pSubMsg2;
        }
    }
};
class CTEPhysicsPropTempEntity : public CBaseTempEntity {
public:
    CMsgTEPhysicsProp m_Msg; // +0x48
};
extern CTEPhysicsPropTempEntity g_TEPhysicsProp;
// server.dll:0xc491e0 (216 B)
void __cdecl AtexitDestroyTEPhysicsProp() { g_TEPhysicsProp.~CTEPhysicsPropTempEntity(); }

class CMsgTEPlayerDecal;
extern CMsgTEPlayerDecal _CMsgTEPlayerDecal_default_instance_;
class CMsgTEPlayerDecal : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    virtual ~CMsgTEPlayerDecal() {
        if (this != &_CMsgTEPlayerDecal_default_instance_) {
            delete m_pSubMsg0;
        }
    }
};
class CTEPlayerDecalTempEntity : public CBaseTempEntity {
public:
    CMsgTEPlayerDecal m_Msg; // +0x48
};
extern CTEPlayerDecalTempEntity g_TEPlayerDecal;
// server.dll:0xc492c0 (172 B)
void __cdecl AtexitDestroyTEPlayerDecal() { g_TEPlayerDecal.~CTEPlayerDecalTempEntity(); }

class CMsgTEProjectedDecal;
extern CMsgTEProjectedDecal _CMsgTEProjectedDecal_default_instance_;
class CMsgTEProjectedDecal : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    CMsgTESubMessage* m_pSubMsg1; // +0x20
    virtual ~CMsgTEProjectedDecal() {
        if (this != &_CMsgTEProjectedDecal_default_instance_) {
            delete m_pSubMsg0;
            delete m_pSubMsg1;
        }
    }
};
class CTEProjectedDecalTempEntity : public CBaseTempEntity {
public:
    CMsgTEProjectedDecal m_Msg; // +0x48
};
extern CTEProjectedDecalTempEntity g_TEProjectedDecal;
// server.dll:0xc49370 (194 B)
void __cdecl AtexitDestroyTEProjectedDecal() { g_TEProjectedDecal.~CTEProjectedDecalTempEntity(); }

class CMsgTESmoke;
extern CMsgTESmoke _CMsgTESmoke_default_instance_;
class CMsgTESmoke : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    virtual ~CMsgTESmoke() {
        if (this != &_CMsgTESmoke_default_instance_) {
            delete m_pSubMsg0;
        }
    }
};
class CTESmokeTempEntity : public CBaseTempEntity {
public:
    CMsgTESmoke m_Msg; // +0x48
};
extern CTESmokeTempEntity g_TESmoke;
// server.dll:0xc49440 (172 B)
void __cdecl AtexitDestroyTESmoke() { g_TESmoke.~CTESmokeTempEntity(); }

class CMsgTESparks;
extern CMsgTESparks _CMsgTESparks_default_instance_;
class CMsgTESparks : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    CMsgTESubMessage* m_pSubMsg1; // +0x20
    virtual ~CMsgTESparks() {
        if (this != &_CMsgTESparks_default_instance_) {
            delete m_pSubMsg0;
            delete m_pSubMsg1;
        }
    }
};
class CTESparksTempEntity : public CBaseTempEntity {
public:
    CMsgTESparks m_Msg; // +0x48
};
extern CTESparksTempEntity g_TESparks;
// server.dll:0xc494f0 (194 B)
void __cdecl AtexitDestroyTESparks() { g_TESparks.~CTESparksTempEntity(); }

class CMsgTEWorldDecal;
extern CMsgTEWorldDecal _CMsgTEWorldDecal_default_instance_;
class CMsgTEWorldDecal : public ::google::protobuf::MessageLite {
public:
    ::google::protobuf::internal::InternalMetadataWithArenaBase _internal_metadata_; // +0x08
    uint64_t _has_bits_and_cached_; // +0x10
    CMsgTESubMessage* m_pSubMsg0; // +0x18
    CMsgTESubMessage* m_pSubMsg1; // +0x20
    virtual ~CMsgTEWorldDecal() {
        if (this != &_CMsgTEWorldDecal_default_instance_) {
            delete m_pSubMsg0;
            delete m_pSubMsg1;
        }
    }
};
class CTEWorldDecalTempEntity : public CBaseTempEntity {
public:
    CMsgTEWorldDecal m_Msg; // +0x48
};
extern CTEWorldDecalTempEntity g_TEWorldDecal;
// server.dll:0xc495c0 (194 B)
void __cdecl AtexitDestroyTEWorldDecal() { g_TEWorldDecal.~CTEWorldDecalTempEntity(); }
