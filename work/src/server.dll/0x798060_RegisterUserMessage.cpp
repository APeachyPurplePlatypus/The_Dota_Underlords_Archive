// src: RTTI (`CNetMessagePB<129, CUserMessageVoiceSubtitle, 13, 1, 0>::CProtobufBinding` @ 0x1181948,
//            registration thunk server.dll @ 0x798060 [204 B])
// Reconstructed Source 2 user-message / net-message registration thunk calling
// `INetworkMessages::FindOrCreateNetMessage` (+0x10), `INetworkMessageDispatcher::Register` (+0x58),
// and `INetworkMessages::AssociateNetMessageWithChannelCategoryAbstract` (+0x08).

#include <stddef.h>
#include <stdint.h>

class IProtobufBinding {
public:
    virtual ~IProtobufBinding() = 0;
};

class INetworkMessageInternal;

class INetworkMessages {
public:
    virtual void v00() = 0;
    virtual void AssociateNetMessageWithChannelCategory(
        INetworkMessageInternal* pMsg, int nCategory, bool bUnknown) = 0;  // +0x08
    virtual INetworkMessageInternal* FindOrCreateNetMessage(
        int nMsgID, const IProtobufBinding* pBinding, unsigned int nSize,
        const char* pszGroup, bool bReliable, bool bUnknown) = 0;        // +0x10
};

class IUserMessageSystem {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void RegisterUserMessage(INetworkMessageInternal* pMsg) = 0;  // +0x58
};

extern INetworkMessages* g_pNetworkMessages;
extern IUserMessageSystem* g_pUserMessageSystem;

template <int MSG_ID, unsigned int MSG_SIZE, int CATEGORY>
struct CUserMessageRegistration {
    static IProtobufBinding* s_pBindingRef;
    static INetworkMessageInternal* s_pNetMsgInternal;
    static INetworkMessageInternal* s_pRegisteredHandle;

    static INetworkMessageInternal* GetNetMessageInternal() {
        INetworkMessageInternal* pMsg = s_pNetMsgInternal;
        INetworkMessages* pNetMsgs = g_pNetworkMessages;
        if (!pMsg) {
            pMsg = pNetMsgs->FindOrCreateNetMessage(
                MSG_ID, reinterpret_cast<const IProtobufBinding*>(&s_pBindingRef),
                MSG_SIZE, nullptr, true, false);
            s_pNetMsgInternal = pMsg;
        }
        return pMsg;
    }

    static bool Register() {
        INetworkMessageInternal* pHandle = s_pRegisteredHandle;
        IUserMessageSystem* pSys = g_pUserMessageSystem;
        if (!pHandle) {
            pHandle = GetNetMessageInternal();
            s_pRegisteredHandle = pHandle;
        }
        pSys->RegisterUserMessage(pHandle);
        INetworkMessageInternal* pInternal = s_pNetMsgInternal;
        INetworkMessages* pNetMsgs = g_pNetworkMessages;
        if (!pInternal) {
            pInternal = pNetMsgs->FindOrCreateNetMessage(
                MSG_ID, reinterpret_cast<const IProtobufBinding*>(&s_pBindingRef),
                MSG_SIZE, nullptr, true, false);
            s_pNetMsgInternal = pInternal;
        }
        pNetMsgs->AssociateNetMessageWithChannelCategory(pInternal, CATEGORY, false);
        return true;
    }
};

template <int MSG_ID, unsigned int MSG_SIZE, int CATEGORY>
IProtobufBinding* CUserMessageRegistration<MSG_ID, MSG_SIZE, CATEGORY>::s_pBindingRef = nullptr;

template <int MSG_ID, unsigned int MSG_SIZE, int CATEGORY>
INetworkMessageInternal* CUserMessageRegistration<MSG_ID, MSG_SIZE, CATEGORY>::s_pNetMsgInternal = nullptr;

template <int MSG_ID, unsigned int MSG_SIZE, int CATEGORY>
INetworkMessageInternal* CUserMessageRegistration<MSG_ID, MSG_SIZE, CATEGORY>::s_pRegisteredHandle = nullptr;

// Instantiate authentic Source 2 net-message registration thunks (EBaseUserMessages,
// EBaseGameEvents, EBaseClientMessages, ETempEntities, SVC_HLTVStatus):
template bool CUserMessageRegistration<62, 48, 1>::Register();
template bool CUserMessageRegistration<101, 32, 1>::Register();
template bool CUserMessageRegistration<102, 40, 1>::Register();
template bool CUserMessageRegistration<103, 40, 1>::Register();
template bool CUserMessageRegistration<104, 32, 1>::Register();
template bool CUserMessageRegistration<105, 40, 1>::Register();
template bool CUserMessageRegistration<106, 40, 1>::Register();
template bool CUserMessageRegistration<107, 24, 1>::Register();
template bool CUserMessageRegistration<109, 32, 1>::Register();
template bool CUserMessageRegistration<110, 72, 1>::Register();
template bool CUserMessageRegistration<111, 32, 1>::Register();
template bool CUserMessageRegistration<112, 48, 1>::Register();
template bool CUserMessageRegistration<113, 56, 1>::Register();
template bool CUserMessageRegistration<114, 24, 1>::Register();
template bool CUserMessageRegistration<115, 24, 1>::Register();
template bool CUserMessageRegistration<116, 40, 1>::Register();
template bool CUserMessageRegistration<117, 40, 1>::Register();
template bool CUserMessageRegistration<118, 72, 1>::Register();
template bool CUserMessageRegistration<119, 40, 1>::Register();
template bool CUserMessageRegistration<120, 40, 1>::Register();
template bool CUserMessageRegistration<121, 40, 1>::Register();
template bool CUserMessageRegistration<124, 56, 1>::Register();
template bool CUserMessageRegistration<125, 48, 1>::Register();
template bool CUserMessageRegistration<126, 32, 1>::Register();
template bool CUserMessageRegistration<127, 64, 1>::Register();
template bool CUserMessageRegistration<128, 64, 1>::Register();
template bool CUserMessageRegistration<129, 40, 1>::Register();
template bool CUserMessageRegistration<130, 40, 1>::Register();
template bool CUserMessageRegistration<131, 32, 1>::Register();
template bool CUserMessageRegistration<132, 32, 1>::Register();
template bool CUserMessageRegistration<133, 32, 1>::Register();
template bool CUserMessageRegistration<134, 48, 1>::Register();
template bool CUserMessageRegistration<135, 32, 1>::Register();
template bool CUserMessageRegistration<137, 40, 1>::Register();
template bool CUserMessageRegistration<138, 40, 1>::Register();
template bool CUserMessageRegistration<139, 40, 1>::Register();
template bool CUserMessageRegistration<140, 64, 1>::Register();
template bool CUserMessageRegistration<141, 48, 1>::Register();
template bool CUserMessageRegistration<142, 48, 1>::Register();
template bool CUserMessageRegistration<143, 40, 1>::Register();
template bool CUserMessageRegistration<144, 40, 1>::Register();
template bool CUserMessageRegistration<145, 200, 1>::Register();
template bool CUserMessageRegistration<146, 32, 1>::Register();
template bool CUserMessageRegistration<148, 48, 1>::Register();
template bool CUserMessageRegistration<150, 40, 1>::Register();
template bool CUserMessageRegistration<151, 40, 1>::Register();
template bool CUserMessageRegistration<201, 88, 1>::Register();
template bool CUserMessageRegistration<202, 32, 1>::Register();
template bool CUserMessageRegistration<203, 32, 1>::Register();
template bool CUserMessageRegistration<204, 40, 1>::Register();
template bool CUserMessageRegistration<205, 48, 1>::Register();
template bool CUserMessageRegistration<206, 48, 2>::Register();
template bool CUserMessageRegistration<207, 64, 1>::Register();
template bool CUserMessageRegistration<208, 56, 1>::Register();
template bool CUserMessageRegistration<209, 32, 1>::Register();
template bool CUserMessageRegistration<210, 40, 1>::Register();
template bool CUserMessageRegistration<211, 40, 1>::Register();
template bool CUserMessageRegistration<212, 32, 1>::Register();
template bool CUserMessageRegistration<280, 48, 2>::Register();
template bool CUserMessageRegistration<281, 56, 2>::Register();
template bool CUserMessageRegistration<282, 56, 2>::Register();
template bool CUserMessageRegistration<285, 32, 2>::Register();
template bool CUserMessageRegistration<400, 32, 1>::Register();
template bool CUserMessageRegistration<401, 40, 1>::Register();
template bool CUserMessageRegistration<402, 56, 1>::Register();
template bool CUserMessageRegistration<403, 40, 1>::Register();
template bool CUserMessageRegistration<404, 48, 1>::Register();
template bool CUserMessageRegistration<405, 40, 1>::Register();
template bool CUserMessageRegistration<407, 56, 1>::Register();
template bool CUserMessageRegistration<408, 56, 1>::Register();
template bool CUserMessageRegistration<409, 56, 1>::Register();
template bool CUserMessageRegistration<410, 56, 1>::Register();
template bool CUserMessageRegistration<411, 48, 1>::Register();
template bool CUserMessageRegistration<412, 48, 1>::Register();
template bool CUserMessageRegistration<413, 40, 1>::Register();
template bool CUserMessageRegistration<414, 80, 1>::Register();
template bool CUserMessageRegistration<415, 48, 1>::Register();
template bool CUserMessageRegistration<416, 48, 1>::Register();
template bool CUserMessageRegistration<417, 48, 1>::Register();
template bool CUserMessageRegistration<418, 48, 1>::Register();
template bool CUserMessageRegistration<419, 80, 1>::Register();
template bool CUserMessageRegistration<420, 48, 1>::Register();
template bool CUserMessageRegistration<421, 40, 1>::Register();
template bool CUserMessageRegistration<422, 48, 1>::Register();
template bool CUserMessageRegistration<423, 80, 1>::Register();
template bool CUserMessageRegistration<424, 40, 1>::Register();
template bool CUserMessageRegistration<425, 48, 1>::Register();
template bool CUserMessageRegistration<426, 40, 1>::Register();
