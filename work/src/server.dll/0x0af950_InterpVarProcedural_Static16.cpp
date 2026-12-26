// flags: --profile valve --toolset 14.16 -- /d2OptimizeMagicStatics-
// src: RTTI CInterpolatedVarProcedural<EnableRenderingInfo_t> (FUN_0af950)
struct S16 { S16() { m_a = 0; m_b = 0; } void* m_a; void* m_b; };
S16* FUN_0af950() { static S16 s; return &s; }
