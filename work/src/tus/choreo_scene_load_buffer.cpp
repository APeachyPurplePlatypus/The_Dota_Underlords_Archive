// src: str "%s restored from text format, should be converted to keyvalues3 text format using sceneimagebuilder",
//      "error %s:  %s\n"; server.dll:0xb0f040 (569 B, with LoadFromBuffer inline), client.dll:0xa41d90 (409 B)

#include <string.h>

#include "source2/choreo_scene_loaders.h"
#include "source2/tier1/kv3_context.h"

extern "C" __declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);

extern const CKV3FormatInfo g_KV3Format_Generic; // src: server.dll:0x11ef340, guess: name

bool DetectKV3TextHeader(const char* pData, int nSize, CKV3FormatInfo* pOutFormat); // src: server.dll:0xb665c0
bool LoadKV3(CKeyValues3Context* pContext, CUtlString* pError, CUtlBuffer* pInput, const CKV3FormatInfo& format,
             const char* pszName); // src: server.dll:0xb60d40

bool CChoreoSceneKV3Loader::LoadFromBuffer(CUtlBuffer& buffer, const char* pszFileName) {
    if (!DetectKV3TextHeader(static_cast<const char*>(buffer.Base()), buffer.TellPut(), nullptr)) {
        CChoreoSceneTextLoader textLoader(m_pScene);
        if (textLoader.Load(buffer, pszFileName)) {
            if (LoggingSystem_IsChannelEnabled(m_pScene->m_nLoggingChannel, LS_ASSERT)) {
                LoggingSystem_Log(m_pScene->m_nLoggingChannel, LS_ASSERT,
                                  "%s restored from text format, should be converted to keyvalues3 text format using sceneimagebuilder -kv3convert -game <dota, etc.>\n", pszFileName);
            }
            return true;
        }
        return false;
    }

    CKeyValues3Context context;
    CUtlString strError;
    if (!LoadKV3(&context, &strError, &buffer, g_KV3Format_Generic, pszFileName)) {
        if (LoggingSystem_IsChannelEnabled(m_pScene->m_nLoggingChannel, LS_ASSERT)) {
            LoggingSystem_Log(m_pScene->m_nLoggingChannel, LS_ASSERT, "error %s:  %s\n", pszFileName, strError.Get());
        }
        return false;
    }
    return LoadScene(context.Root());
}

bool CChoreoSceneKV3Loader::LoadFromText(const char* pszText, const char* pszFileName) {
    CUtlBuffer buffer(0, 0, CUtlBuffer::TEXT_BUFFER);
    buffer.Put(pszText, static_cast<int>(strlen(pszText)));
    return LoadFromBuffer(buffer, pszFileName);
}
