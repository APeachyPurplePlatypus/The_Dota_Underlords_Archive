// src: RTTI scalar deleting destructor, members [('0x80', True), ('0x88', True)] (generated w38_sdd2 gen10)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPurgeable { void* m_p; void Purge(); ~CPurgeable() { if (m_p) Purge(); } };
struct CBaseOut { virtual ~CBaseOut(); };
struct CBaseIn { virtual ~CBaseIn() {} };
class CDAC_UI_Popup_Steam_Login : public CBaseOut { public: CDAC_UI_Popup_Steam_Login(); public: uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; CPurgeable m_M0; CPurgeable m_M1; virtual ~CDAC_UI_Popup_Steam_Login() {} };
CDAC_UI_Popup_Steam_Login::CDAC_UI_Popup_Steam_Login() {}
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CDAC_UI_Popup_Steam_Login) == 144, "CDAC_UI_Popup_Steam_Login size");
static_assert(offsetof(CDAC_UI_Popup_Steam_Login, m_M0) == 128, "CDAC_UI_Popup_Steam_Login::m_M0");
static_assert(offsetof(CDAC_UI_Popup_Steam_Login, m_M1) == 136, "CDAC_UI_Popup_Steam_Login::m_M1");
