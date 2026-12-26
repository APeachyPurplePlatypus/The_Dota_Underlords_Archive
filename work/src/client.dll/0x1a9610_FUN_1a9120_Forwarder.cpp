// client.dll 0x1a9610 (23 B): forwards to FUN_1a9120 with the address of a constant and returns true.
// Same code shape as FUN_1afba0 (0x93f570_FUN_93f5d0_Forwarders.cpp) but another callee and another constant.
// src: FUN_1a9610, FUN_1a9120
// guess: the owning class and the type of the constant are not recovered; .rdata 0xd08df0 holds eight zero bytes.
extern const char g_rdata_d08df0[];
extern void FUN_1a9120(void* pPanel, const char* pArg); // src: FUN_1a9120

bool FUN_1a9610(void* pPanel)
{
    FUN_1a9120(pPanel, g_rdata_d08df0);
    return true;
}
