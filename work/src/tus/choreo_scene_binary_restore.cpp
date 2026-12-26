// src: disasm server.dll:0xb0c950 / client.dll:0xa3f6a0 (703 B x2); str
//      "CChoreoScene::RestoreFromBinaryBuffer( %s ):  discarding invalid event of type '%s' [%f -> %f]\n".
//      public Source SDK choreoscene.cpp (CChoreoScene::RestoreFromBinaryBuffer).
//      guess: CChoreoSceneBinaryLoader class and helper method names.

#include "source2/choreo_binary_loader.h"

extern "C" __declspec(dllimport) int LoggingSystem_Log(
    int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...); // src: imp:tier0.dll!LoggingSystem_Log

const char* ChoreoEvent_NameForType(CChoreoEvent::EVENTTYPE type); // src: server.dll:0xb04b80, public SDK CChoreoEvent::NameForType
void ChoreoScene_DeleteEvent(CChoreoScene* pScene, CChoreoEvent* pEvent); // src: server.dll:0xb06260, public SDK CChoreoScene::DeleteEvent

bool CChoreoSceneBinaryLoader::RestoreFromBinaryBuffer(CUtlBuffer& buf, const char* pszFileName) {
    m_pScene->SetOptionalFlag179(true);
    m_pScene->SetFileName(pszFileName);

    int tag = buf.GetInt();
    if (tag != 0x64637662) {
        return false;
    }

    unsigned char version = buf.GetChar();
    if (version < 4) {
        return false;
    }

    int nVersion = version;
    buf.GetInt();

    int nEvents = buf.GetUnsignedChar();
    for (int i = 0; i < nEvents; i++) {
        CChoreoEvent* e = m_pScene->AllocEvent();
        if (!RestoreEvent(nVersion, buf, e)) {
            if (e->GetType() != 0) {
                return false;
            }
            if (LoggingSystem_IsChannelEnabled(m_pScene->m_nLoggingChannel, static_cast<LoggingSeverity_t>(2))) {
                LoggingSystem_Log(
                    m_pScene->m_nLoggingChannel,
                    static_cast<LoggingSeverity_t>(2),
                    "CChoreoScene::RestoreFromBinaryBuffer( %s ):  discarding invalid event of type '%s' [%f -> %f]\n",
                    pszFileName,
                    ChoreoEvent_NameForType(e->GetType()),
                    e->GetStartTime(),
                    e->GetEndTime());
            }
            ChoreoScene_DeleteEvent(m_pScene, e);
        }
    }

    int nActors = buf.GetUnsignedChar();
    for (int i = 0; i < nActors; i++) {
        CChoreoActor* a = m_pScene->AllocActor();
        if (!RestoreActor(nVersion, buf, a)) {
            return false;
        }
    }

    if (!RestoreCurve(nVersion, buf, &m_pScene->m_SceneRamp)) {
        return false;
    }

    m_pScene->SetIgnorePhonemes(buf.GetUnsignedChar() != 0);
    m_pScene->ReconcileTags();
    return true;
}
