// src: str "InputAlpha" / "Alpha" (CBaseModelEntity data description server.dll:0x7062c0 binds this body);
//      Source SDK 2013 game/server/baseentity.cpp CBaseEntity::InputAlpha:
//      `SetRenderColorA( clamp( inputdata.value.Int(), 0, 255 ) );` (the SDK clamp is a macro: the value is
//      converted three times, as in the shipped code)
#include "../../include/source2/server_entities.h"
#include "../../include/source2/server_fog.h"

// src: Source SDK tier0/basetypes.h
#define clamp(val, minVal, maxVal) (((val) > (maxVal)) ? (maxVal) : (((val) < (minVal)) ? (minVal) : (val)))

// src: Source SDK variant_t::Int(): float and double values are truncated, anything else is read as an int
// (field types 1 = float32, 0x22 = float64 as in source2/entity_io.h)
inline int VariantInt(const CVariant& value)
{
    if (value.m_type == FIELD_FLOAT32)
        return (int)value.m_flValue;
    if (value.m_type == FIELD_FLOAT64)
        return (int)value.m_dValue;
    return value.m_nValue;
}

// src: server.dll:0x435450 is the out-of-line copy of this setter (alpha byte of m_clrRender, networked)
inline void SetRenderAlpha(CBaseModelEntity* pEntity, int nAlpha)
{
    if (pEntity->m_clrRender[3] != static_cast<uint8_t>(nAlpha)) {
        pEntity->NetworkStateChanged(offsetof(CBaseModelEntity, m_clrRender), -1, ChangeAccessorFieldPathIndex_t());
        pEntity->m_clrRender[3] = static_cast<uint8_t>(nAlpha);
    }
}

// server.dll:0x7060e0 (179 B)
void CBaseModelEntity::InputAlpha(inputdata_t& inputdata)
{
    SetRenderAlpha(this, clamp(VariantInt(inputdata.value), 0, 255));
}
