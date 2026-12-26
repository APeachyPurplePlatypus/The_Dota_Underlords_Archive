// src: RTTI scalar deleting destructor, members [('0x88', True), ('0xb0', False)] (generated w38_sdd2 gen10)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPurgeable { void* m_p; void Purge(); ~CPurgeable() { if (m_p) Purge(); } };
struct CBaseOut { virtual ~CBaseOut(); };
struct CBaseIn { virtual ~CBaseIn() {} };
struct CMem_00000000001b60d0 { char m_b; ~CMem_00000000001b60d0(); };
class CDAC_UI_ParticleScenePanel : public CBaseOut { public: CDAC_UI_ParticleScenePanel(); public: uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; CPurgeable m_M0; uint64_t unk90; uint64_t unk98; uint64_t unka0; uint64_t unka8; CMem_00000000001b60d0 m_M1; uint8_t unkb1; uint16_t unkb2; uint32_t unkb4; uint64_t unkb8; uint64_t unkc0; uint64_t unkc8; uint64_t unkd0; virtual ~CDAC_UI_ParticleScenePanel() {} };
CDAC_UI_ParticleScenePanel::CDAC_UI_ParticleScenePanel() {}
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CDAC_UI_ParticleScenePanel) == 216, "CDAC_UI_ParticleScenePanel size");
static_assert(offsetof(CDAC_UI_ParticleScenePanel, m_M0) == 136, "CDAC_UI_ParticleScenePanel::m_M0");
static_assert(offsetof(CDAC_UI_ParticleScenePanel, m_M1) == 176, "CDAC_UI_ParticleScenePanel::m_M1");
