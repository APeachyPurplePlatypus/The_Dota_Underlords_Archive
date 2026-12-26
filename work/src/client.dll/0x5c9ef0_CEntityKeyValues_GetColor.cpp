// src: public Source SDK 2013 tier1/variant.h (AssignTo Color), tier0 V_StringToColor;
//      str "No free conversion of %s variant to Color right now\n" @ client.dll:0x5c9ef0 (326 B, 4 chunks)
#include "source2/client_info_visibility_box.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);                // src: imp:tier0.dll!Warning
extern "C" __declspec(dllimport) void V_StringToColor(Color* pOut, const char* pStr); // src: imp:tier0.dll!V_StringToColor
const char* GetFieldTypeName(int16_t nType);                                          // src: client.dll:0x08ea60 guess: name

inline bool ParseColorString(const char* pStr, Color* pOut) {
    if (!pStr || !pStr[0])
        return false;
    Color c;
    V_StringToColor(&c, pStr);
    *pOut = c;
    return true;
}

inline bool VariantToColor(const CEntityKeyValues::KeyValueInfo_t& kv, Color* pOut) {
    switch (kv.m_nType) {
    case 0:
        return false;
    case 9:
        pOut->SetRawColor(kv.m_nValue);
        return true;
    case 2:
        return ParseColorString(static_cast<const char*>(kv.m_pValue), pOut);
    case 30:
        return ParseColorString(static_cast<const char*>(kv.m_pValue), pOut);
    default:
        Warning("No free conversion of %s variant to Color right now\n", GetFieldTypeName(kv.m_nType));
        return false;
    }
}

struct CEntityKeyValuesColor : CEntityKeyValues {
    bool TryGetColor(CUtlStringToken key, Color* pOut) const {
        const KeyValueInfo_t& kv = GetEntityKeyValue(const_cast<CEntityKeyValues*>(static_cast<const CEntityKeyValues*>(this)), key.m_nHashCode);
        if (kv.m_nType == 0)
            return false;
        return VariantToColor(kv, pOut);
    }

    Color GetColor(CUtlStringToken key, const Color& defaultVal) const;
};

// client.dll:0x5c9ef0 (326 B, 4 chunks)
Color CEntityKeyValuesColor::GetColor(CUtlStringToken key, const Color& defaultVal) const {
    Color result;
    if (!TryGetColor(key, &result))
        return defaultVal;
    return result;
}
