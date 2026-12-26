// src: RTTI (.?AVC_SoundOpvarSetPointEntity@@, .?AVC_BaseEntity@@, .?AVC_GameEntity@@,
//      .?AVCEntityInstance@@, .?AVIHandleEntity@@, .?AVIPredictionCopyable@@,
//      .?AVIParticlePropertyOuter@@)
// client.dll r46 (build 552):
//   0x896c50 (103 B) - C_SoundOpvarSetPointEntity::??_G (/GL)

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

class IHandleEntity {
public:
    virtual void IHandleEntity_Slot0() {}
    virtual ~IHandleEntity() = default;
};

class CEntityInstance : public IHandleEntity {
public:
    uint8_t m_OpaqueEntityInstance[0x30]; // +0x08..+0x38 // RULE-EXCEPTION: filler-member, opaque base body
};

class C_GameEntity : public CEntityInstance {
};

class IPredictionCopyable {
public:
    virtual void IPredictionCopyable_Slot0() {}
};

class IParticlePropertyOuter {
public:
    virtual void IParticlePropertyOuter_Slot0() {}
};

class C_BaseEntity : public C_GameEntity,
                     public IPredictionCopyable,
                     public IParticlePropertyOuter {
public:
    ~C_BaseEntity(); // src: client.dll:0x7c4ba0
    uint8_t m_OpaqueBaseEntity[0x498]; // +0x48..+0x4e0 // RULE-EXCEPTION: filler-member, opaque base body
};
static_assert(sizeof(C_BaseEntity) == 0x4e0, "C_BaseEntity size");

extern void* g_pSoundOpvarSystem; // src: client.dll:0x11622d8

class C_SoundOpvarSetPointEntity : public C_BaseEntity {
public:
    virtual ~C_SoundOpvarSetPointEntity();
    void RemoveOpvar(); // src: client.dll:0x896cc0
    uint8_t m_Opaque4e0[0x18]; // +0x4e0..+0x4f8 // RULE-EXCEPTION: filler-member, opaque body
};
static_assert(sizeof(C_SoundOpvarSetPointEntity) == 0x4f8, "C_SoundOpvarSetPointEntity size");

C_SoundOpvarSetPointEntity::~C_SoundOpvarSetPointEntity() {
    if (g_pSoundOpvarSystem) {
        RemoveOpvar();
    }
}
