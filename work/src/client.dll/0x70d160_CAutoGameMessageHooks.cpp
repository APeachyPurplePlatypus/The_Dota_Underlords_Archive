// src: client.dll:0x8a7299 (CViewEffects::Init) and 0x816d75 (CBaseCameraManager) use the same list class.
#include "../../include/source2/gamemessage_hooks.h"

// client.dll:0x70d160 (239 B)
CAutoGameMessageHooks::~CAutoGameMessageHooks()
{
    Shutdown();
}

// client.dll:0x70d250 (226 B)
void CAutoGameMessageHooks::AddHook(IGameMessageDelegateHook* pHook)
{
    m_bShutdown = false;
    AddToTail(pHook);
}
