// src: RTTI (.?AVCGameSurfacePropertiesList@@ in server.dll, COL off=0x0);
//      str ("Parse error on %s: %s\n");
//      imp (tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CGameSurfacePropertiesList engine methods (1 RVA / 215 B):
//   LoadFromFile (0x753760, 215 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_surface_properties.h"

// server.dll:0x753760 (215 B)
void CGameSurfacePropertiesList::LoadFromFile(ISurfacePropsRegistry* pRegistry) {
    CSurfacePropsParseBuffer parseBuf(m_pszFileName ? m_pszFileName : "");
    if (!Server_SurfacePropsParse(this, &parseBuf, pRegistry)) {
        if (LoggingSystem_IsChannelEnabled(g_nSurfacePropsLogChannel, static_cast<LoggingSeverity_t>(2))) {
            const char* pszErr = parseBuf.m_ErrorMsg.m_pString ? parseBuf.m_ErrorMsg.m_pString : "";
            const char* pszPath = m_pszFileName ? m_pszFileName : "";
            LoggingSystem_Log(g_nSurfacePropsLogChannel, static_cast<LoggingSeverity_t>(2), "Parse error on %s: %s\n", pszPath, pszErr);
        }
    }
    m_nSurfaceCount = pRegistry->GetSurfaceCount();
}
