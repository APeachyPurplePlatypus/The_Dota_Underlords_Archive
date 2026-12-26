// src: RTTI (`CNetMessagePB<...>::CProtobufBinding::Copy`, LTCG-inlined Clear + MergeFrom sweep
//            across server.dll & client.dll: leaders server.dll @ 0x77bb50 [CMsgTEArmorRicochet, 206 B],
//            0x41bbd0 [CMsgSosStopSoundEventHash, 183 B], 0x776a10 [CUserMessageRequestState, 108 B],
//            0x41c0f0 [CMsgSosSetSoundEventParams, 262 B])
// Linked with: `./work/toolchain/link_ltcg.sh --profile valve --toolset 14.29.30037 --noref --shims
//   -I work/protos/gen -I work/vendor/protobuf-3.5.1/src --out <dll> <src> <pb.cc...> -- /Ob3`

#include <stddef.h>
#include <stdint.h>
#include "c_peer2peer_netmessages.pb.h"
#include "clientmessages.pb.h"
#include "gameevents.pb.h"
#include "gametoolevents.pb.h"
#include "netmessages.pb.h"
#include "te.pb.h"
#include "usermessages.pb.h"

class CNetMessage {
public:
    virtual ~CNetMessage() {}
};

class IProtobufBinding {
public:
    virtual void Copy(const CNetMessage* pSrc, CNetMessage* pDst) = 0;
};

template <typename T>
class CProtobufBinding : public IProtobufBinding {
public:
    void Copy(const CNetMessage* pSrc, CNetMessage* pDst) override {
        if (pSrc != pDst) {
            T* pDstMsg = reinterpret_cast<T*>(pDst);
            pDstMsg->Clear();
            pDstMsg->MergeFrom(*reinterpret_cast<const T*>(pSrc));
        }
    }
};

static CProtobufBinding<CCLCMsg_VoiceData> g_CopyBinding_0;
static CProtobufBinding<CClientMsg_ClientUIEvent> g_CopyBinding_1;
static CProtobufBinding<CClientMsg_RotateAnchor> g_CopyBinding_2;
static CProtobufBinding<CEntityMessageDoSpark> g_CopyBinding_3;
static CProtobufBinding<CEntityMessageFixAngle> g_CopyBinding_4;
static CProtobufBinding<CEntityMessagePropagateForce> g_CopyBinding_5;
static CProtobufBinding<CEntityMessageRemoveAllDecals> g_CopyBinding_6;
static CProtobufBinding<CEntityMessageScreenOverlay> g_CopyBinding_7;
static CProtobufBinding<CMsgClearDecalsForSkeletonInstanceEvent> g_CopyBinding_8;
static CProtobufBinding<CMsgClearEntityDecalsEvent> g_CopyBinding_9;
static CProtobufBinding<CMsgClearWorldDecalsEvent> g_CopyBinding_10;
static CProtobufBinding<CMsgSosSetLibraryStackFields> g_CopyBinding_11;
static CProtobufBinding<CMsgSosSetSoundEventParams> g_CopyBinding_12;
static CProtobufBinding<CMsgSosStartSoundEvent> g_CopyBinding_13;
static CProtobufBinding<CMsgSosStopSoundEvent> g_CopyBinding_14;
static CProtobufBinding<CMsgSosStopSoundEventHash> g_CopyBinding_15;
static CProtobufBinding<CMsgSource1LegacyGameEvent> g_CopyBinding_16;
static CProtobufBinding<CMsgSource1LegacyGameEventList> g_CopyBinding_17;
static CProtobufBinding<CMsgSource1LegacyListenEvents> g_CopyBinding_18;
static CProtobufBinding<CMsgTEArmorRicochet> g_CopyBinding_19;
static CProtobufBinding<CMsgTEBeamEnts> g_CopyBinding_20;
static CProtobufBinding<CMsgTEBeamRing> g_CopyBinding_21;
static CProtobufBinding<CMsgTEEffectDispatch> g_CopyBinding_22;
static CProtobufBinding<CMsgTEEnergySplash> g_CopyBinding_23;
static CProtobufBinding<CMsgTEFizz> g_CopyBinding_24;
static CProtobufBinding<CMsgTEGlowSprite> g_CopyBinding_25;
static CProtobufBinding<CMsgTEImpact> g_CopyBinding_26;
static CProtobufBinding<CMsgTELargeFunnel> g_CopyBinding_27;
static CProtobufBinding<CMsgTEMuzzleFlash> g_CopyBinding_28;
static CProtobufBinding<CMsgTEPlayerDecal> g_CopyBinding_29;
static CProtobufBinding<CMsgTESmoke> g_CopyBinding_30;
static CProtobufBinding<CP2P_Ping> g_CopyBinding_31;
static CProtobufBinding<CP2P_TextMessage> g_CopyBinding_32;
static CProtobufBinding<CP2P_Voice> g_CopyBinding_33;
static CProtobufBinding<CSVCMsg_HLTVStatus> g_CopyBinding_34;
static CProtobufBinding<CSVCMsg_VoiceData> g_CopyBinding_35;
static CProtobufBinding<CUserMessageAchievementEvent> g_CopyBinding_36;
static CProtobufBinding<CUserMessageAmmoDenied> g_CopyBinding_37;
static CProtobufBinding<CUserMessageAudioParameter> g_CopyBinding_38;
static CProtobufBinding<CUserMessageCameraTransition> g_CopyBinding_39;
static CProtobufBinding<CUserMessageCloseCaption> g_CopyBinding_40;
static CProtobufBinding<CUserMessageCloseCaptionDirect> g_CopyBinding_41;
static CProtobufBinding<CUserMessageCloseCaptionPlaceholder> g_CopyBinding_42;
static CProtobufBinding<CUserMessageColoredText> g_CopyBinding_43;
static CProtobufBinding<CUserMessageCreditsMsg> g_CopyBinding_44;
static CProtobufBinding<CUserMessageCrosshairAngle> g_CopyBinding_45;
static CProtobufBinding<CUserMessageCurrentTimescale> g_CopyBinding_46;
static CProtobufBinding<CUserMessageDesiredTimescale> g_CopyBinding_47;
static CProtobufBinding<CUserMessageFade> g_CopyBinding_48;
static CProtobufBinding<CUserMessageGameTitle> g_CopyBinding_49;
static CProtobufBinding<CUserMessageHapticsManagerEffect> g_CopyBinding_50;
static CProtobufBinding<CUserMessageHapticsManagerPulse> g_CopyBinding_51;
static CProtobufBinding<CUserMessageHintText> g_CopyBinding_52;
static CProtobufBinding<CUserMessageHudMsg> g_CopyBinding_53;
static CProtobufBinding<CUserMessageHudText> g_CopyBinding_54;
static CProtobufBinding<CUserMessageItemPickup> g_CopyBinding_55;
static CProtobufBinding<CUserMessageKeyHintText> g_CopyBinding_56;
static CProtobufBinding<CUserMessageRequestState> g_CopyBinding_57;
static CProtobufBinding<CUserMessageResetHUD> g_CopyBinding_58;
static CProtobufBinding<CUserMessageRumble> g_CopyBinding_59;
static CProtobufBinding<CUserMessageSayText> g_CopyBinding_60;
static CProtobufBinding<CUserMessageSayText2> g_CopyBinding_61;
static CProtobufBinding<CUserMessageSayTextChannel> g_CopyBinding_62;
static CProtobufBinding<CUserMessageScreenTilt> g_CopyBinding_63;
static CProtobufBinding<CUserMessageSendAudio> g_CopyBinding_64;
static CProtobufBinding<CUserMessageShake> g_CopyBinding_65;
static CProtobufBinding<CUserMessageShakeDir> g_CopyBinding_66;
static CProtobufBinding<CUserMessageShowMenu> g_CopyBinding_67;
static CProtobufBinding<CUserMessageTextMsg> g_CopyBinding_68;
static CProtobufBinding<CUserMessageTrain> g_CopyBinding_69;
static CProtobufBinding<CUserMessageVGUIMenu> g_CopyBinding_70;
static CProtobufBinding<CUserMessageVoiceMask> g_CopyBinding_71;
static CProtobufBinding<CUserMessageVoiceSubtitle> g_CopyBinding_72;
static CProtobufBinding<CUserMsg_HudError> g_CopyBinding_73;
static CProtobufBinding<CUserMsg_ParticleManager> g_CopyBinding_74;

static CProtobufBinding<ToolEvent_GetEntityInfo> g_CopyBinding_gei;
static CProtobufBinding<ToolEvent_GetEntityInputs> g_CopyBinding_geinp;

extern "C" __declspec(dllexport) IProtobufBinding* GetProtobufCopyBinding(int nIndex) {
    static IProtobufBinding* s_aBindings[] = {
        &g_CopyBinding_0,
        &g_CopyBinding_1,
        &g_CopyBinding_2,
        &g_CopyBinding_3,
        &g_CopyBinding_4,
        &g_CopyBinding_5,
        &g_CopyBinding_6,
        &g_CopyBinding_7,
        &g_CopyBinding_8,
        &g_CopyBinding_9,
        &g_CopyBinding_10,
        &g_CopyBinding_11,
        &g_CopyBinding_12,
        &g_CopyBinding_13,
        &g_CopyBinding_14,
        &g_CopyBinding_15,
        &g_CopyBinding_16,
        &g_CopyBinding_17,
        &g_CopyBinding_18,
        &g_CopyBinding_19,
        &g_CopyBinding_20,
        &g_CopyBinding_21,
        &g_CopyBinding_22,
        &g_CopyBinding_23,
        &g_CopyBinding_24,
        &g_CopyBinding_25,
        &g_CopyBinding_26,
        &g_CopyBinding_27,
        &g_CopyBinding_28,
        &g_CopyBinding_29,
        &g_CopyBinding_30,
        &g_CopyBinding_31,
        &g_CopyBinding_32,
        &g_CopyBinding_33,
        &g_CopyBinding_34,
        &g_CopyBinding_35,
        &g_CopyBinding_36,
        &g_CopyBinding_37,
        &g_CopyBinding_38,
        &g_CopyBinding_39,
        &g_CopyBinding_40,
        &g_CopyBinding_41,
        &g_CopyBinding_42,
        &g_CopyBinding_43,
        &g_CopyBinding_44,
        &g_CopyBinding_45,
        &g_CopyBinding_46,
        &g_CopyBinding_47,
        &g_CopyBinding_48,
        &g_CopyBinding_49,
        &g_CopyBinding_50,
        &g_CopyBinding_51,
        &g_CopyBinding_52,
        &g_CopyBinding_53,
        &g_CopyBinding_54,
        &g_CopyBinding_55,
        &g_CopyBinding_56,
        &g_CopyBinding_57,
        &g_CopyBinding_58,
        &g_CopyBinding_59,
        &g_CopyBinding_60,
        &g_CopyBinding_61,
        &g_CopyBinding_62,
        &g_CopyBinding_63,
        &g_CopyBinding_64,
        &g_CopyBinding_65,
        &g_CopyBinding_66,
        &g_CopyBinding_67,
        &g_CopyBinding_68,
        &g_CopyBinding_69,
        &g_CopyBinding_70,
        &g_CopyBinding_71,
        &g_CopyBinding_72,
        &g_CopyBinding_73,
        &g_CopyBinding_74,
        &g_CopyBinding_gei,
        &g_CopyBinding_geinp,
    };
    return s_aBindings[nIndex];
}
