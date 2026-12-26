// src: str "cl_interp" @ client.dll:0xe7d7f8, help @ 0xe7d7a0, upper bound @ 0xecea9c.
// src: RTTI CBoundedCvar_Interp at both vftables (0xe833a8 and 0xe83358).
#include "source2/tier1/convar.h"

class CBoundedCvar_Interp : public ConVar {
public:
    CBoundedCvar_Interp()
        : ConVar("cl_interp", "0.1", 0x200,
                 "Sets the interpolation amount (bounded on low side by server interp ratio settings).",
                 true, 0.0f, true, 0.5f) {}

    // src: client.dll primary vftable slots 2 and 13-15.
    bool IsBoundedVar() const override;
    float GetFloatVirtualized() const override;
    int GetIntVirtualized() const override;
    bool GetBoolVirtualized() const override;
};

static CBoundedCvar_Interp cl_interp;
