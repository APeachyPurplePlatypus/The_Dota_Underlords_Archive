// src: FUN_003400
extern "C" __declspec(dllimport) float V_logf(float f);
extern const float k_flLogInput;
extern const float k_flLogScale;
float g_flLogValue = V_logf(k_flLogInput) * k_flLogScale;
