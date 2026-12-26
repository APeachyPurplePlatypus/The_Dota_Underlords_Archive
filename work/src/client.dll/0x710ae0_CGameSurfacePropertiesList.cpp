// src: RTTI (.?AVCGameSurfacePropertiesList@@ in client.dll:0x710ae0);
//      str ("Parse error on %s: %s\n" @ 0xe4d4e0);
//      imp (tier0.dll!LoggingSystem_IsChannelEnabled, tier0.dll!LoggingSystem_Log);
//      reads server_surface_properties.h read-only.
// Reconstructed CGameSurfacePropertiesList methods: LoadFromFile (0x710ae0, 215 B).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_surface_properties.h"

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
