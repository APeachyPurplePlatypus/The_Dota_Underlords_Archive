// flags: --profile valve --toolset 14.16 
// src: FUN_bf1ff0
struct CGlobalReg { CGlobalReg(); ~CGlobalReg(); char unk0[0x1b0]; };
CGlobalReg *GetGlobalReg() { static CGlobalReg s; return &s; }
