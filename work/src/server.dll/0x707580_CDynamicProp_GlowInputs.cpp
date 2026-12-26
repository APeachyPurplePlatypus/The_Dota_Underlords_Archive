// src: str "CDynamicProp" input table ("InputStopGlowing", "InputSetGlowOverride", "InputSetGlowRange"; server.dll:0x717da0).
#define GAME_DLL
#include "source2/server_glow_property.h"
#include "source2/server_entity_input_ops.h"

void ParseVariantAngle3(const CVariant* pVal, QAngle* pOut); // src: server.dll:0x3c1fd0 (three floats of a vector value)

// Value of an integer input; numbers are cut to an integer. guess: name
static inline int InputValueInt(const CVariant& value) {
    if (value.m_type == FIELD_FLOAT32)
        return static_cast<int>(value.m_flValue);
    if (value.m_type == FIELD_FLOAT64)
        return static_cast<int>(value.m_dValue);
    return value.m_nValue;
}

// server.dll:0x707580 (82 B)
void CDynamicPropInputOps::InputStopGlowing(inputdata_t&) {
    EntityGlow(this)->StopGlowing();
}

// server.dll:0x71b7b0 (119 B)
void CDynamicPropInputOps::InputSetGlowOverride(inputdata_t& inputdata) {
    QAngle vecColor;
    ParseVariantAngle3(&inputdata.value, &vecColor);
    GlowColor32 color(static_cast<int>(vecColor.x), static_cast<int>(vecColor.y), static_cast<int>(vecColor.z), 255);
    EntityGlow(this)->m_glowColorOverride = color.GetRawColor();
}

// server.dll:0x71b830 (99 B)
void CDynamicPropInputOps::InputSetGlowRange(inputdata_t& inputdata) {
    EntityGlow(this)->m_nGlowRange = InputValueInt(inputdata.value);
}
