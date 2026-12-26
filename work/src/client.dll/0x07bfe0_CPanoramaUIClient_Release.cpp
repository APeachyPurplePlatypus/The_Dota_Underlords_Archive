// flags: --profile valve --toolset 14.16 (also 14.0, 14.29.30037); chained function
// src: RTTI CPanoramaUIClient, FUN_7bfe0
struct IPanoramaUIEngine {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Release();
    virtual void* GetCurrent();
};
extern IPanoramaUIEngine* g_pPanoramaUIEngine;
extern void* g_pCachedHandle;
struct CPanoramaUIClient { static void Release(); };
void CPanoramaUIClient::Release()
{
    if (g_pPanoramaUIEngine) {
        bool bSame = g_pCachedHandle == g_pPanoramaUIEngine->GetCurrent();
        g_pPanoramaUIEngine->Release();
        g_pCachedHandle = bSame ? 0 : g_pCachedHandle;
    }
}
