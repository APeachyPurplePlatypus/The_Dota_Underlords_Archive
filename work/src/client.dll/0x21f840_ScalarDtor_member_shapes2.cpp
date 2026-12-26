// src: RTTI CDAC_UI_Tooltip_MeterDetails scalar deleting destructor, shape K8 (generated w38_sdd2)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
struct CPurgeable { void* m_p; void Purge(); ~CPurgeable() { if (m_p) Purge(); } };
struct CMemberDtor { char m_b; ~CMemberDtor(); };
struct CBaseOut { virtual ~CBaseOut(); };
struct CBaseIn { virtual ~CBaseIn() {} };
class CUI_Tooltip_Base : public CBaseOut { public: virtual ~CUI_Tooltip_Base() {} };
class CDAC_UI_Tooltip_MeterDetails : public CUI_Tooltip_Base { public: CDAC_UI_Tooltip_MeterDetails(); public: uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; CMemberDtor m_M; uint8_t unk51; uint16_t unk52; uint32_t unk54; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; virtual ~CDAC_UI_Tooltip_MeterDetails() {} };
CDAC_UI_Tooltip_MeterDetails::CDAC_UI_Tooltip_MeterDetails() {}
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CDAC_UI_Tooltip_MeterDetails) == 144, "CDAC_UI_Tooltip_MeterDetails size");
static_assert(offsetof(CDAC_UI_Tooltip_MeterDetails, m_M) == 80, "CDAC_UI_Tooltip_MeterDetails::m_M");
