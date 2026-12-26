// src: RTTI CDACTrack2Camera scalar deleting destructor, field clears then out-of-line base (generated w38_sdd2)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);

struct CBaseDtor { virtual ~CBaseDtor(); };
class CDACTrack2Camera : public CBaseDtor { public: CDACTrack2Camera(); public: uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; void* m_p88; void* m_p90; uint64_t unk98; uint64_t unka0; uint64_t unka8; uint64_t unkb0; 
    virtual ~CDACTrack2Camera() { m_p88 = 0; m_p90 = 0; } };
CDACTrack2Camera::CDACTrack2Camera() {}
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CDACTrack2Camera) == 184, "CDACTrack2Camera size");
static_assert(offsetof(CDACTrack2Camera, m_p88) == 136, "CDACTrack2Camera::m_p88");
static_assert(offsetof(CDACTrack2Camera, m_p90) == 144, "CDACTrack2Camera::m_p90");
