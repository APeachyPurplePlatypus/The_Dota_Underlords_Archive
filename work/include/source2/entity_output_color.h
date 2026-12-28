#pragma once
// An entity output that carries a colour. src: public Source SDK game/server/entityoutput.h COutputColor32.
#include "server_entities.h"
#include "entity_io.h"

const int16_t FIELD_COLOR32 = 9; // public Source 2 SDK datamap.h fieldtype_t

// The colour setter of the variant class. src: the same four steps (free, clear the 8 bytes, type 9, value) are expanded at three
// places: server.dll:0x3c2561 (in 0x3c2350), 0x3c2ead (in 0x3c2a20) and 0x8812a2 (in 0x881170). guess: name
inline void SetVariantColor(CVariantBase<>& value, const Color& color) {
    value.Free();
    value.m_u64 = 0;
    value.m_type = FIELD_COLOR32;
    value.m_clrValue = *reinterpret_cast<const uint32_t*>(&color);
}

template <>
class CEntityOutputTemplate<Color> : public CEntityIOOutput {
public:
    void Set(const Color& color, CEntityInstance* pActivator, CEntityInstance* pCaller) {
        SetVariantColor(m_Value, color);
        FireOutputInternal(pActivator, pCaller, &m_Value, 0.0f);
    }
};
static_assert(sizeof(CEntityOutputTemplate<Color>) == 0x28, "CEntityOutputTemplate<Color> size");
