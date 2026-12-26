// src: RTTI C_LightEntity; str "SetLightEnabled", "SetLightBrightness" (input table, client.dll:0x28eb80).
//      guess: names of the methods (Input + input name) and of the conversion functions. Area game. The inputs
//      SetLightColor, SetAppearance and SetCustomAppearance are parked (work/nearmiss/client.dll/0x28e440, 0x28e530, 0x28e610).
#include "source2/client_light_entity.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char*, const char*);          // src: imp:tier0.dll!V_stricmp_fast

bool VariantToInt(const CVariant* pValue, int32_t* pOut);  // client.dll:0x884b0
bool VariantToBool(const CVariant* pValue, bool* pOut);    // client.dll:0x280450
bool VariantToFloat(const CVariant* pValue, float* pOut);  // client.dll:0x280720

inline int32_t InputValueInt(const CVariant& value)
{
    int32_t nValue = 0;
    VariantToInt(&value, &nValue);
    return nValue;
}

// client.dll:0x28e300
void C_LightEntity::InputSetLightEnabled(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value)
{
    CLightComponent* pLight = m_CLightComponent;
    if (value.m_type == FIELD_CSTRING) {
        const char* pszValue = value.m_pszString;
        if (V_stricmp_fast(pszValue, "false") != 0 && V_stricmp_fast(pszValue, "0") != 0)
            pLight->m_bEnabled = true;
        else
            pLight->m_bEnabled = false;
    } else if (value.m_type == FIELD_INT32) {
        pLight->m_bEnabled = InputValueInt(value) != 0;
    } else if (value.m_type == FIELD_BOOLEAN) {
        bool bValue = false;
        VariantToBool(&value, &bValue);
        pLight->m_bEnabled = bValue;
    }
}

// client.dll:0x28e4f0
void C_LightEntity::InputSetLightBrightness(EntInputRecord_t& input)
{
    CLightComponent* pLight = m_CLightComponent;
    float flValue = 0.0f;
    VariantToFloat(input.m_pValue, &flValue);
    pLight->m_flBrightness = flValue;
}
