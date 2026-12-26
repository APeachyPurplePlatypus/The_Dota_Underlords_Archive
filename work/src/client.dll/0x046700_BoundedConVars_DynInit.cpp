// src: RTTI (.?AVCBoundedCvar_InterpRatio@@, .?AVConVar_m_pitch@@, .?AVCBoundedCvar_Predict@@ in client.dll)
//      str "cl_interp_ratio" @ 0xe7d618, "m_pitch" @ 0xe80840, "cl_predict" @ 0xe8d9b8
//      disasm client.dll:0x046700 (92 B), 0x04ac70 (92 B), 0x0528e0 (92 B)

#include "source2/tier1/convar.h"

class CBoundedCvar_InterpRatio : public ConVar {
public:
    CBoundedCvar_InterpRatio()
        : ConVar("cl_interp_ratio", "2.0", 0x200,
                 "Sets the interpolation amount (final amount is cl_interp_ratio / cl_updaterate).") {}

    bool IsBoundedVar() const override;
};

class ConVar_m_pitch : public ConVar {
public:
    ConVar_m_pitch()
        : ConVar("m_pitch", "0.022", 0x8080, "Mouse pitch factor.") {}

    bool IsBoundedVar() const override;
};

class CBoundedCvar_Predict : public ConVar {
public:
    CBoundedCvar_Predict()
        : ConVar("cl_predict", "1.0", 0x4200, "Perform client side prediction.") {}

    bool IsBoundedVar() const override;
};

static CBoundedCvar_InterpRatio cl_interp_ratio;
static ConVar_m_pitch m_pitch;
static CBoundedCvar_Predict cl_predict;
