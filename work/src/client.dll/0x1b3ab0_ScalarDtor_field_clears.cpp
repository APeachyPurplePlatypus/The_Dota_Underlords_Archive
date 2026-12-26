// src: RTTI CDAC_UI_Popup_EquipSlot scalar deleting destructor, field clears then out-of-line base (generated w38_sdd2)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
extern bool g_b0x10af9a0; 
struct CBaseDtor { virtual ~CBaseDtor(); };
class CDAC_UI_Popup_EquipSlot : public CBaseDtor { public: CDAC_UI_Popup_EquipSlot(); public: uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; 
    virtual ~CDAC_UI_Popup_EquipSlot() { g_b0x10af9a0 = false; } };
CDAC_UI_Popup_EquipSlot::CDAC_UI_Popup_EquipSlot() {}
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CDAC_UI_Popup_EquipSlot) == 112, "CDAC_UI_Popup_EquipSlot size");
