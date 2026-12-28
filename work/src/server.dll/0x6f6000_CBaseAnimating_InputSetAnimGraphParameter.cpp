#include "source2/server_entities.h"
#include "source2/entity_io.h"

// src: guess - server.dll:0x6f5c70 parses the parameter string (also called by CSceneEntity).
void SetAnimGraphParam(CBaseAnimating* pAnimating, const char* pszParam);

// src: str - CBaseAnimating datamap at 0x6f175b registers "InputSetAnimGraphParameter" at 0x6f19c9.
void CBaseAnimating_InputSetAnimGraphParameter(CBaseAnimating* pAnimating, inputdata_t& inputdata) {
    if (!pAnimating->IsAnimatingModel())
        return;

    const char* pszParam = InputValueString(inputdata.value);
    if (pszParam)
        SetAnimGraphParam(pAnimating, pszParam);
}
