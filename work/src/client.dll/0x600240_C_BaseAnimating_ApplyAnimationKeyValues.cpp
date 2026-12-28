#include "source2/client_info_visibility_box.h"

// src: guess - client.dll:0x600320 applies additional spawn keys after SetModel.
extern void ApplyModelSecondaryKeyValues(C_BaseModelEntity* pEntity, CEntityKeyValues* pKeyValues);

// src: guess - client.dll:0x600240, C_BaseAnimating applies the model key and returns the selected path.
const char* C_BaseAnimating::ApplyAnimationKeyValues(CEntityKeyValues* pKeyValues) {
    constexpr uint32_t kModelKey = 0xc8bfbc06u;
    const char* pszSafePath = GetNonemptyEntityKeyValueString(pKeyValues, kModelKey, "");
    // Preserve the original pointer while testing a null-safe view of the model path.
    const char* pszModel = pszSafePath;
    if (!pszSafePath) {
        pszSafePath = "";
    }
    const char* pszPath = *pszSafePath ? pszModel : "";
    SetModel(pszPath);
    ApplyModelSecondaryKeyValues(this, pKeyValues);
    return pszPath;
}
