// src: FUN_93f570, FUN_1afba0, FUN_1ce630; owning classes unknown (UI event handlers forwarding to FUN_93f5d0)
extern int g_Global_1147928;
extern void FUN_93f5d0(void* pPanel, const char* pszEvent);

bool FUN_93f570(void* pPanel, void* pArg, const char* pszEvent)
{
    FUN_93f5d0(pPanel, pszEvent);
    return true;
}

bool FUN_1afba0(void* pPanel)
{
    FUN_93f5d0(pPanel, "done");
    return true;
}

bool FUN_1ce630(void* pPanel)
{
    g_Global_1147928 = 0;
    FUN_93f5d0(pPanel, nullptr);
    return true;
}
