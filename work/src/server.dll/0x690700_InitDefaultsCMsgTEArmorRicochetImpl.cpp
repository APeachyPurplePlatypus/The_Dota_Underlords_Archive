// src: str (`generated_protodac\win64\te.pb.cc`, `protobuf_te_2eproto::InitDefaults*Impl`,
//            leader server.dll @ 0x690700 [148 B])
// Reconstructed from extracted `work/protos/te.proto` (`work/protos/gen/te.pb.h`) with inline
// `InitDefaultsCMsgVector()` / `InitDefaultsCMsgQAngle()` / `InitDefaultsCMsgTEBaseBeam()` once-wrappers
// matching Valve's shipped protobuf build across all `te.proto` message field shapes.

#include "te.pb.h"
#include "networkbasetypes.pb.h"

#define DECL_DEFAULT_INTERNAL(Cls) \
class Cls##DefaultTypeInternal { \
public: \
    ::google::protobuf::internal::ExplicitlyConstructed<Cls> _instance; \
} _##Cls##_default_instance_;

DECL_DEFAULT_INTERNAL(CMsgTEArmorRicochet)
DECL_DEFAULT_INTERNAL(CMsgTEBaseBeam)
DECL_DEFAULT_INTERNAL(CMsgTEGlowSprite)
DECL_DEFAULT_INTERNAL(CMsgTEBSPDecal)
DECL_DEFAULT_INTERNAL(CMsgTEMuzzleFlash)
DECL_DEFAULT_INTERNAL(CMsgTEPhysicsProp)
DECL_DEFAULT_INTERNAL(CMsgTEShatterSurface)
DECL_DEFAULT_INTERNAL(CMsgTEBeamEntPoint)
DECL_DEFAULT_INTERNAL(CMsgEffectData)

namespace protobuf_networkbasetypes_2eproto {

void InitDefaultsCMsgVectorImpl();
void InitDefaultsCMsgQAngleImpl();

inline void InitDefaultsCMsgVector() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgVectorImpl);
}

inline void InitDefaultsCMsgQAngle() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgQAngleImpl);
}

}  // namespace protobuf_networkbasetypes_2eproto

namespace protobuf_te_2eproto {

void InitDefaultsCMsgTEBaseBeamImpl();

inline void InitDefaultsCMsgTEBaseBeamInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEBaseBeamImpl);
}

}  // namespace protobuf_te_2eproto

void CMsgTEBaseBeam::InitAsDefaultInstance() {}

void CMsgTEGlowSprite::InitAsDefaultInstance() {
    ::_CMsgTEGlowSprite_default_instance_._instance.get_mutable()->origin_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
}

void CMsgTEArmorRicochet::InitAsDefaultInstance() {
    ::_CMsgTEArmorRicochet_default_instance_._instance.get_mutable()->pos_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
    ::_CMsgTEArmorRicochet_default_instance_._instance.get_mutable()->dir_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
}

void CMsgTEBSPDecal::InitAsDefaultInstance() {
    ::_CMsgTEBSPDecal_default_instance_._instance.get_mutable()->origin_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
    ::_CMsgTEBSPDecal_default_instance_._instance.get_mutable()->normal_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
    ::_CMsgTEBSPDecal_default_instance_._instance.get_mutable()->saxis_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
}

void CMsgTEMuzzleFlash::InitAsDefaultInstance() {
    ::_CMsgTEMuzzleFlash_default_instance_._instance.get_mutable()->origin_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
    ::_CMsgTEMuzzleFlash_default_instance_._instance.get_mutable()->angles_ =
        const_cast<::CMsgQAngle*>(::CMsgQAngle::internal_default_instance());
}

void CMsgTEPhysicsProp::InitAsDefaultInstance() {
    ::_CMsgTEPhysicsProp_default_instance_._instance.get_mutable()->origin_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
    ::_CMsgTEPhysicsProp_default_instance_._instance.get_mutable()->velocity_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
    ::_CMsgTEPhysicsProp_default_instance_._instance.get_mutable()->angles_ =
        const_cast<::CMsgQAngle*>(::CMsgQAngle::internal_default_instance());
}

void CMsgTEShatterSurface::InitAsDefaultInstance() {
    ::_CMsgTEShatterSurface_default_instance_._instance.get_mutable()->origin_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
    ::_CMsgTEShatterSurface_default_instance_._instance.get_mutable()->angles_ =
        const_cast<::CMsgQAngle*>(::CMsgQAngle::internal_default_instance());
    ::_CMsgTEShatterSurface_default_instance_._instance.get_mutable()->force_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
    ::_CMsgTEShatterSurface_default_instance_._instance.get_mutable()->forcepos_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
}

void CMsgTEBeamEntPoint::InitAsDefaultInstance() {
    ::_CMsgTEBeamEntPoint_default_instance_._instance.get_mutable()->base_ =
        const_cast<::CMsgTEBaseBeam*>(::CMsgTEBaseBeam::internal_default_instance());
    ::_CMsgTEBeamEntPoint_default_instance_._instance.get_mutable()->start_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
    ::_CMsgTEBeamEntPoint_default_instance_._instance.get_mutable()->end_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
}

void CMsgEffectData::InitAsDefaultInstance() {
    ::_CMsgEffectData_default_instance_._instance.get_mutable()->origin_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
    ::_CMsgEffectData_default_instance_._instance.get_mutable()->start_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
    ::_CMsgEffectData_default_instance_._instance.get_mutable()->normal_ =
        const_cast<::CMsgVector*>(::CMsgVector::internal_default_instance());
    ::_CMsgEffectData_default_instance_._instance.get_mutable()->angles_ =
        const_cast<::CMsgQAngle*>(::CMsgQAngle::internal_default_instance());
}

inline void CMsgEffectData::SharedCtor() {
    _cached_size_ = 0;
    ::memset(&origin_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&attachmentname_) -
        reinterpret_cast<char*>(&origin_)) + sizeof(attachmentname_));
}

inline CMsgEffectData::CMsgEffectData()
    : ::google::protobuf::Message(), _internal_metadata_(NULL) {
    if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
        ::protobuf_te_2eproto::InitDefaultsCMsgEffectData();
    }
    SharedCtor();
}

namespace protobuf_te_2eproto {

void InitDefaultsCMsgTEBaseBeamImpl() {
    GOOGLE_PROTOBUF_VERIFY_VERSION;
    ::google::protobuf::internal::InitProtobufDefaults();
    {
        void* ptr = &::_CMsgTEBaseBeam_default_instance_;
        new (ptr) ::CMsgTEBaseBeam();
        ::google::protobuf::internal::OnShutdownDestroyMessage(ptr);
    }
    ::CMsgTEBaseBeam::InitAsDefaultInstance();
}

void InitDefaultsCMsgTEGlowSpriteImpl() {
    GOOGLE_PROTOBUF_VERIFY_VERSION;
    ::google::protobuf::internal::InitProtobufDefaults();
    protobuf_networkbasetypes_2eproto::InitDefaultsCMsgVector();
    {
        void* ptr = &::_CMsgTEGlowSprite_default_instance_;
        new (ptr) ::CMsgTEGlowSprite();
        ::google::protobuf::internal::OnShutdownDestroyMessage(ptr);
    }
    ::CMsgTEGlowSprite::InitAsDefaultInstance();
}

void InitDefaultsCMsgTEArmorRicochetImpl() {
    GOOGLE_PROTOBUF_VERIFY_VERSION;
    ::google::protobuf::internal::InitProtobufDefaults();
    protobuf_networkbasetypes_2eproto::InitDefaultsCMsgVector();
    {
        void* ptr = &::_CMsgTEArmorRicochet_default_instance_;
        new (ptr) ::CMsgTEArmorRicochet();
        ::google::protobuf::internal::OnShutdownDestroyMessage(ptr);
    }
    ::CMsgTEArmorRicochet::InitAsDefaultInstance();
}

void InitDefaultsCMsgTEBSPDecalImpl() {
    GOOGLE_PROTOBUF_VERIFY_VERSION;
    ::google::protobuf::internal::InitProtobufDefaults();
    protobuf_networkbasetypes_2eproto::InitDefaultsCMsgVector();
    {
        void* ptr = &::_CMsgTEBSPDecal_default_instance_;
        new (ptr) ::CMsgTEBSPDecal();
        ::google::protobuf::internal::OnShutdownDestroyMessage(ptr);
    }
    ::CMsgTEBSPDecal::InitAsDefaultInstance();
}

void InitDefaultsCMsgTEMuzzleFlashImpl() {
    GOOGLE_PROTOBUF_VERIFY_VERSION;
    ::google::protobuf::internal::InitProtobufDefaults();
    protobuf_networkbasetypes_2eproto::InitDefaultsCMsgVector();
    protobuf_networkbasetypes_2eproto::InitDefaultsCMsgQAngle();
    {
        void* ptr = &::_CMsgTEMuzzleFlash_default_instance_;
        new (ptr) ::CMsgTEMuzzleFlash();
        ::google::protobuf::internal::OnShutdownDestroyMessage(ptr);
    }
    ::CMsgTEMuzzleFlash::InitAsDefaultInstance();
}

void InitDefaultsCMsgTEPhysicsPropImpl() {
    GOOGLE_PROTOBUF_VERIFY_VERSION;
    ::google::protobuf::internal::InitProtobufDefaults();
    protobuf_networkbasetypes_2eproto::InitDefaultsCMsgVector();
    protobuf_networkbasetypes_2eproto::InitDefaultsCMsgQAngle();
    {
        void* ptr = &::_CMsgTEPhysicsProp_default_instance_;
        new (ptr) ::CMsgTEPhysicsProp();
        ::google::protobuf::internal::OnShutdownDestroyMessage(ptr);
    }
    ::CMsgTEPhysicsProp::InitAsDefaultInstance();
}

void InitDefaultsCMsgTEShatterSurfaceImpl() {
    GOOGLE_PROTOBUF_VERIFY_VERSION;
    ::google::protobuf::internal::InitProtobufDefaults();
    protobuf_networkbasetypes_2eproto::InitDefaultsCMsgVector();
    protobuf_networkbasetypes_2eproto::InitDefaultsCMsgQAngle();
    {
        void* ptr = &::_CMsgTEShatterSurface_default_instance_;
        new (ptr) ::CMsgTEShatterSurface();
        ::google::protobuf::internal::OnShutdownDestroyMessage(ptr);
    }
    ::CMsgTEShatterSurface::InitAsDefaultInstance();
}

void InitDefaultsCMsgTEBeamEntPointImpl() {
    GOOGLE_PROTOBUF_VERIFY_VERSION;
    ::google::protobuf::internal::InitProtobufDefaults();
    InitDefaultsCMsgTEBaseBeamInline();
    protobuf_networkbasetypes_2eproto::InitDefaultsCMsgVector();
    {
        void* ptr = &::_CMsgTEBeamEntPoint_default_instance_;
        new (ptr) ::CMsgTEBeamEntPoint();
        ::google::protobuf::internal::OnShutdownDestroyMessage(ptr);
    }
    ::CMsgTEBeamEntPoint::InitAsDefaultInstance();
}

void InitDefaultsCMsgEffectDataImpl() {
    GOOGLE_PROTOBUF_VERIFY_VERSION;
    ::google::protobuf::internal::InitProtobufDefaults();
    protobuf_networkbasetypes_2eproto::InitDefaultsCMsgVector();
    protobuf_networkbasetypes_2eproto::InitDefaultsCMsgQAngle();
    {
        void* ptr = &::_CMsgEffectData_default_instance_;
        new (ptr) ::CMsgEffectData();
        ::google::protobuf::internal::OnShutdownDestroyMessage(ptr);
    }
    ::CMsgEffectData::InitAsDefaultInstance();
}

}  // namespace protobuf_te_2eproto
