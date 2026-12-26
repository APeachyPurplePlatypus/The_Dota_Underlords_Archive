// src: RTTI scalar deleting destructor, members [('0x58', True), ('0x60', True)] (generated w38_sdd2 gen10)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPurgeable { void* m_p; void Purge(); ~CPurgeable() { if (m_p) Purge(); } };
struct CBaseOut { virtual ~CBaseOut(); };
struct CBaseIn { virtual ~CBaseIn() {} };
class CDAC_UI_Popup_Legendary_Description : public CBaseOut { public: CDAC_UI_Popup_Legendary_Description(); public: uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; CPurgeable m_M0; CPurgeable m_M1; virtual ~CDAC_UI_Popup_Legendary_Description() {} };
CDAC_UI_Popup_Legendary_Description::CDAC_UI_Popup_Legendary_Description() {}
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CDAC_UI_Popup_Legendary_Description) == 104, "CDAC_UI_Popup_Legendary_Description size");
static_assert(offsetof(CDAC_UI_Popup_Legendary_Description, m_M0) == 88, "CDAC_UI_Popup_Legendary_Description::m_M0");
static_assert(offsetof(CDAC_UI_Popup_Legendary_Description, m_M1) == 96, "CDAC_UI_Popup_Legendary_Description::m_M1");
