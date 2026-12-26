// src: RTTI (`CNetMessagePB<MSG_ID, T, ...>::CProtobufBinding::GetName`,
//            leaders server.dll @ 0x0a1660 [912 B], 0x776b10 [963 B], 0x79a740 [953 B],
//            0x867e90 [1089 B], 0x41a7d0 [894 B], 0x41ad90 [893 B], 0x98dfe0 [912 B];
//            client.dll @ 0x78c610, 0x2f5070, 0x78d9d0, 0x791000, 0x8d3e60)
// Reconstructed from extracted `work/protos/gen/*.pb.h` & verbatim `protoc 3.5.1` ctors/dtors
// compiled with MSVC 14.29 `/GL /Ob3` + `link.exe /LTCG` (`work/toolchain/link_ltcg.sh`).

#include <stddef.h>
#include <stdint.h>
#include <string>
#include "c_peer2peer_netmessages.pb.h"
#include "clientmessages.pb.h"
#include "gameevents.pb.h"
#include "gametoolevents.pb.h"
#include "netmessages.pb.h"
#include "te.pb.h"
#include "usermessages.pb.h"

__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);

class KeyValues {
public:
    void deleteThis();
};

namespace protobuf_c_5fpeer2peer_5fnetmessages_2eproto {
void InitDefaultsCP2P_PingImpl();
inline void InitDefaultsCP2P_PingInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCP2P_PingImpl);
}
void InitDefaultsCP2P_TextMessageImpl();
inline void InitDefaultsCP2P_TextMessageInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCP2P_TextMessageImpl);
}
void InitDefaultsCP2P_VoiceImpl();
inline void InitDefaultsCP2P_VoiceInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCP2P_VoiceImpl);
}
}  // namespace protobuf_c_5fpeer2peer_5fnetmessages_2eproto

namespace protobuf_clientmessages_2eproto {
void InitDefaultsCClientMsg_CustomGameEvent();
void InitDefaultsCClientMsg_CustomGameEventBounce();
void InitDefaultsCClientMsg_ClientUIEventImpl();
inline void InitDefaultsCClientMsg_ClientUIEventInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCClientMsg_ClientUIEventImpl);
}
void InitDefaultsCClientMsg_RotateAnchorImpl();
inline void InitDefaultsCClientMsg_RotateAnchorInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCClientMsg_RotateAnchorImpl);
}
}  // namespace protobuf_clientmessages_2eproto

namespace protobuf_gameevents_2eproto {
void InitDefaultsCMsgClearDecalsForSkeletonInstanceEventImpl();
inline void InitDefaultsCMsgClearDecalsForSkeletonInstanceEventInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClearDecalsForSkeletonInstanceEventImpl);
}
void InitDefaultsCMsgClearEntityDecalsEventImpl();
inline void InitDefaultsCMsgClearEntityDecalsEventInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClearEntityDecalsEventImpl);
}
void InitDefaultsCMsgClearWorldDecalsEventImpl();
inline void InitDefaultsCMsgClearWorldDecalsEventInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClearWorldDecalsEventImpl);
}
void InitDefaultsCMsgPlaceDecalEventImpl();
inline void InitDefaultsCMsgPlaceDecalEventInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgPlaceDecalEventImpl);
}
void InitDefaultsCMsgSosSetLibraryStackFieldsImpl();
inline void InitDefaultsCMsgSosSetLibraryStackFieldsInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgSosSetLibraryStackFieldsImpl);
}
void InitDefaultsCMsgSosSetSoundEventParamsImpl();
inline void InitDefaultsCMsgSosSetSoundEventParamsInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgSosSetSoundEventParamsImpl);
}
void InitDefaultsCMsgSosStartSoundEventImpl();
inline void InitDefaultsCMsgSosStartSoundEventInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgSosStartSoundEventImpl);
}
void InitDefaultsCMsgSosStopSoundEventImpl();
inline void InitDefaultsCMsgSosStopSoundEventInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgSosStopSoundEventImpl);
}
void InitDefaultsCMsgSosStopSoundEventHashImpl();
inline void InitDefaultsCMsgSosStopSoundEventHashInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgSosStopSoundEventHashImpl);
}
void InitDefaultsCMsgSource1LegacyGameEventImpl();
inline void InitDefaultsCMsgSource1LegacyGameEventInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgSource1LegacyGameEventImpl);
}
void InitDefaultsCMsgSource1LegacyGameEventListImpl();
inline void InitDefaultsCMsgSource1LegacyGameEventListInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgSource1LegacyGameEventListImpl);
}
void InitDefaultsCMsgSource1LegacyListenEventsImpl();
inline void InitDefaultsCMsgSource1LegacyListenEventsInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgSource1LegacyListenEventsImpl);
}
}  // namespace protobuf_gameevents_2eproto

namespace protobuf_gametoolevents_2eproto {
void InitDefaultsDestroyAllEntitiesToolEventImpl();
inline void InitDefaultsDestroyAllEntitiesToolEventInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsDestroyAllEntitiesToolEventImpl);
}
void InitDefaultsDestroyEntityToolEventImpl();
inline void InitDefaultsDestroyEntityToolEventInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsDestroyEntityToolEventImpl);
}
void InitDefaultsRestartMapToolEventImpl();
inline void InitDefaultsRestartMapToolEventInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsRestartMapToolEventImpl);
}
void InitDefaultsSpawnEntityToolEventImpl();
inline void InitDefaultsSpawnEntityToolEventInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsSpawnEntityToolEventImpl);
}
void InitDefaultsSpawnEntityToolEventResultImpl();
inline void InitDefaultsSpawnEntityToolEventResultInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsSpawnEntityToolEventResultImpl);
}
void InitDefaultsToolEvent_GetEntityInfoImpl();
inline void InitDefaultsToolEvent_GetEntityInfoInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsToolEvent_GetEntityInfoImpl);
}
void InitDefaultsToolEvent_GetEntityInfoResultImpl();
inline void InitDefaultsToolEvent_GetEntityInfoResultInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsToolEvent_GetEntityInfoResultImpl);
}
void InitDefaultsToolEvent_GetEntityInputsImpl();
inline void InitDefaultsToolEvent_GetEntityInputsInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsToolEvent_GetEntityInputsImpl);
}
void InitDefaultsToolEvent_GetEntityInputsResultImpl();
inline void InitDefaultsToolEvent_GetEntityInputsResultInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsToolEvent_GetEntityInputsResultImpl);
}
void InitDefaultsToolEvent_SFMRecordingStateChangedImpl();
inline void InitDefaultsToolEvent_SFMRecordingStateChangedInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsToolEvent_SFMRecordingStateChangedImpl);
}
void InitDefaultsToolEvent_SFMToolActiveStateChangedImpl();
inline void InitDefaultsToolEvent_SFMToolActiveStateChangedInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsToolEvent_SFMToolActiveStateChangedImpl);
}
void InitDefaultsToolTraceRayResultImpl();
inline void InitDefaultsToolTraceRayResultInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsToolTraceRayResultImpl);
}
void InitDefaultsTraceRayServerToolEventImpl();
inline void InitDefaultsTraceRayServerToolEventInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsTraceRayServerToolEventImpl);
}
}  // namespace protobuf_gametoolevents_2eproto

namespace protobuf_netmessages_2eproto {
void InitDefaultsCCLCMsg_VoiceDataImpl();
inline void InitDefaultsCCLCMsg_VoiceDataInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCCLCMsg_VoiceDataImpl);
}
void InitDefaultsCSVCMsg_HLTVStatusImpl();
inline void InitDefaultsCSVCMsg_HLTVStatusInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCSVCMsg_HLTVStatusImpl);
}
void InitDefaultsCSVCMsg_VoiceDataImpl();
inline void InitDefaultsCSVCMsg_VoiceDataInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCSVCMsg_VoiceDataImpl);
}
}  // namespace protobuf_netmessages_2eproto

namespace protobuf_te_2eproto {
void InitDefaultsCMsgTEArmorRicochetImpl();
inline void InitDefaultsCMsgTEArmorRicochetInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEArmorRicochetImpl);
}
void InitDefaultsCMsgTEBSPDecalImpl();
inline void InitDefaultsCMsgTEBSPDecalInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEBSPDecalImpl);
}
void InitDefaultsCMsgTEBeamEntPointImpl();
inline void InitDefaultsCMsgTEBeamEntPointInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEBeamEntPointImpl);
}
void InitDefaultsCMsgTEBeamEntsImpl();
inline void InitDefaultsCMsgTEBeamEntsInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEBeamEntsImpl);
}
void InitDefaultsCMsgTEBeamPointsImpl();
inline void InitDefaultsCMsgTEBeamPointsInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEBeamPointsImpl);
}
void InitDefaultsCMsgTEBeamRingImpl();
inline void InitDefaultsCMsgTEBeamRingInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEBeamRingImpl);
}
void InitDefaultsCMsgTEBloodStreamImpl();
inline void InitDefaultsCMsgTEBloodStreamInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEBloodStreamImpl);
}
void InitDefaultsCMsgTEBubbleTrailImpl();
inline void InitDefaultsCMsgTEBubbleTrailInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEBubbleTrailImpl);
}
void InitDefaultsCMsgTEBubblesImpl();
inline void InitDefaultsCMsgTEBubblesInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEBubblesImpl);
}
void InitDefaultsCMsgTEDecalImpl();
inline void InitDefaultsCMsgTEDecalInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEDecalImpl);
}
void InitDefaultsCMsgTEDustImpl();
inline void InitDefaultsCMsgTEDustInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEDustImpl);
}
void InitDefaultsCMsgTEEffectDispatchImpl();
inline void InitDefaultsCMsgTEEffectDispatchInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEEffectDispatchImpl);
}
void InitDefaultsCMsgTEEnergySplashImpl();
inline void InitDefaultsCMsgTEEnergySplashInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEEnergySplashImpl);
}
void InitDefaultsCMsgTEExplosionImpl();
inline void InitDefaultsCMsgTEExplosionInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEExplosionImpl);
}
void InitDefaultsCMsgTEFizzImpl();
inline void InitDefaultsCMsgTEFizzInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEFizzImpl);
}
void InitDefaultsCMsgTEGlowSpriteImpl();
inline void InitDefaultsCMsgTEGlowSpriteInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEGlowSpriteImpl);
}
void InitDefaultsCMsgTEImpactImpl();
inline void InitDefaultsCMsgTEImpactInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEImpactImpl);
}
void InitDefaultsCMsgTELargeFunnelImpl();
inline void InitDefaultsCMsgTELargeFunnelInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTELargeFunnelImpl);
}
void InitDefaultsCMsgTEMuzzleFlashImpl();
inline void InitDefaultsCMsgTEMuzzleFlashInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEMuzzleFlashImpl);
}
void InitDefaultsCMsgTEPhysicsPropImpl();
inline void InitDefaultsCMsgTEPhysicsPropInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEPhysicsPropImpl);
}
void InitDefaultsCMsgTEPlayerDecalImpl();
inline void InitDefaultsCMsgTEPlayerDecalInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEPlayerDecalImpl);
}
void InitDefaultsCMsgTEProjectedDecalImpl();
inline void InitDefaultsCMsgTEProjectedDecalInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEProjectedDecalImpl);
}
void InitDefaultsCMsgTEShatterSurfaceImpl();
inline void InitDefaultsCMsgTEShatterSurfaceInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEShatterSurfaceImpl);
}
void InitDefaultsCMsgTESmokeImpl();
inline void InitDefaultsCMsgTESmokeInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTESmokeImpl);
}
void InitDefaultsCMsgTESparksImpl();
inline void InitDefaultsCMsgTESparksInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTESparksImpl);
}
void InitDefaultsCMsgTEWorldDecalImpl();
inline void InitDefaultsCMsgTEWorldDecalInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEWorldDecalImpl);
}
}  // namespace protobuf_te_2eproto

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMsg_CustomGameEvent();
void InitDefaultsCEntityMessageDoSparkImpl();
inline void InitDefaultsCEntityMessageDoSparkInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCEntityMessageDoSparkImpl);
}
void InitDefaultsCEntityMessageFixAngleImpl();
inline void InitDefaultsCEntityMessageFixAngleInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCEntityMessageFixAngleImpl);
}
void InitDefaultsCEntityMessagePropagateForceImpl();
inline void InitDefaultsCEntityMessagePropagateForceInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCEntityMessagePropagateForceImpl);
}
void InitDefaultsCEntityMessageRemoveAllDecalsImpl();
inline void InitDefaultsCEntityMessageRemoveAllDecalsInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCEntityMessageRemoveAllDecalsImpl);
}
void InitDefaultsCEntityMessageScreenOverlayImpl();
inline void InitDefaultsCEntityMessageScreenOverlayInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCEntityMessageScreenOverlayImpl);
}
void InitDefaultsCUserMessageAchievementEventImpl();
inline void InitDefaultsCUserMessageAchievementEventInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageAchievementEventImpl);
}
void InitDefaultsCUserMessageAmmoDeniedImpl();
inline void InitDefaultsCUserMessageAmmoDeniedInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageAmmoDeniedImpl);
}
void InitDefaultsCUserMessageAudioParameterImpl();
inline void InitDefaultsCUserMessageAudioParameterInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageAudioParameterImpl);
}
void InitDefaultsCUserMessageCameraTransitionImpl();
inline void InitDefaultsCUserMessageCameraTransitionInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageCameraTransitionImpl);
}
void InitDefaultsCUserMessageCloseCaptionImpl();
inline void InitDefaultsCUserMessageCloseCaptionInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageCloseCaptionImpl);
}
void InitDefaultsCUserMessageCloseCaptionDirectImpl();
inline void InitDefaultsCUserMessageCloseCaptionDirectInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageCloseCaptionDirectImpl);
}
void InitDefaultsCUserMessageCloseCaptionPlaceholderImpl();
inline void InitDefaultsCUserMessageCloseCaptionPlaceholderInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageCloseCaptionPlaceholderImpl);
}
void InitDefaultsCUserMessageColoredTextImpl();
inline void InitDefaultsCUserMessageColoredTextInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageColoredTextImpl);
}
void InitDefaultsCUserMessageCreditsMsgImpl();
inline void InitDefaultsCUserMessageCreditsMsgInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageCreditsMsgImpl);
}
void InitDefaultsCUserMessageCrosshairAngleImpl();
inline void InitDefaultsCUserMessageCrosshairAngleInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageCrosshairAngleImpl);
}
void InitDefaultsCUserMessageCurrentTimescaleImpl();
inline void InitDefaultsCUserMessageCurrentTimescaleInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageCurrentTimescaleImpl);
}
void InitDefaultsCUserMessageDesiredTimescaleImpl();
inline void InitDefaultsCUserMessageDesiredTimescaleInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageDesiredTimescaleImpl);
}
void InitDefaultsCUserMessageFadeImpl();
inline void InitDefaultsCUserMessageFadeInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageFadeImpl);
}
void InitDefaultsCUserMessageGameTitleImpl();
inline void InitDefaultsCUserMessageGameTitleInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageGameTitleImpl);
}
void InitDefaultsCUserMessageHapticsManagerEffectImpl();
inline void InitDefaultsCUserMessageHapticsManagerEffectInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageHapticsManagerEffectImpl);
}
void InitDefaultsCUserMessageHapticsManagerPulseImpl();
inline void InitDefaultsCUserMessageHapticsManagerPulseInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageHapticsManagerPulseImpl);
}
void InitDefaultsCUserMessageHintTextImpl();
inline void InitDefaultsCUserMessageHintTextInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageHintTextImpl);
}
void InitDefaultsCUserMessageHudMsgImpl();
inline void InitDefaultsCUserMessageHudMsgInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageHudMsgImpl);
}
void InitDefaultsCUserMessageHudTextImpl();
inline void InitDefaultsCUserMessageHudTextInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageHudTextImpl);
}
void InitDefaultsCUserMessageItemPickupImpl();
inline void InitDefaultsCUserMessageItemPickupInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageItemPickupImpl);
}
void InitDefaultsCUserMessageKeyHintTextImpl();
inline void InitDefaultsCUserMessageKeyHintTextInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageKeyHintTextImpl);
}
void InitDefaultsCUserMessageRequestStateImpl();
inline void InitDefaultsCUserMessageRequestStateInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageRequestStateImpl);
}
void InitDefaultsCUserMessageResetHUDImpl();
inline void InitDefaultsCUserMessageResetHUDInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageResetHUDImpl);
}
void InitDefaultsCUserMessageRumbleImpl();
inline void InitDefaultsCUserMessageRumbleInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageRumbleImpl);
}
void InitDefaultsCUserMessageSayTextImpl();
inline void InitDefaultsCUserMessageSayTextInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageSayTextImpl);
}
void InitDefaultsCUserMessageSayText2Impl();
inline void InitDefaultsCUserMessageSayText2Inline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageSayText2Impl);
}
void InitDefaultsCUserMessageSayTextChannelImpl();
inline void InitDefaultsCUserMessageSayTextChannelInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageSayTextChannelImpl);
}
void InitDefaultsCUserMessageScreenTiltImpl();
inline void InitDefaultsCUserMessageScreenTiltInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageScreenTiltImpl);
}
void InitDefaultsCUserMessageSendAudioImpl();
inline void InitDefaultsCUserMessageSendAudioInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageSendAudioImpl);
}
void InitDefaultsCUserMessageShakeImpl();
inline void InitDefaultsCUserMessageShakeInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageShakeImpl);
}
void InitDefaultsCUserMessageShakeDirImpl();
inline void InitDefaultsCUserMessageShakeDirInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageShakeDirImpl);
}
void InitDefaultsCUserMessageShowMenuImpl();
inline void InitDefaultsCUserMessageShowMenuInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageShowMenuImpl);
}
void InitDefaultsCUserMessageTextMsgImpl();
inline void InitDefaultsCUserMessageTextMsgInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageTextMsgImpl);
}
void InitDefaultsCUserMessageTrainImpl();
inline void InitDefaultsCUserMessageTrainInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageTrainImpl);
}
void InitDefaultsCUserMessageVGUIMenuImpl();
inline void InitDefaultsCUserMessageVGUIMenuInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageVGUIMenuImpl);
}
void InitDefaultsCUserMessageVoiceMaskImpl();
inline void InitDefaultsCUserMessageVoiceMaskInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageVoiceMaskImpl);
}
void InitDefaultsCUserMessageVoiceSubtitleImpl();
inline void InitDefaultsCUserMessageVoiceSubtitleInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageVoiceSubtitleImpl);
}
void InitDefaultsCUserMsg_HudErrorImpl();
inline void InitDefaultsCUserMsg_HudErrorInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMsg_HudErrorImpl);
}
void InitDefaultsCUserMsg_ParticleManagerImpl();
inline void InitDefaultsCUserMsg_ParticleManagerInline() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    ::google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMsg_ParticleManagerImpl);
}
}  // namespace protobuf_usermessages_2eproto

inline DestroyAllEntitiesToolEvent::DestroyAllEntitiesToolEvent()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gametoolevents_2eproto::InitDefaultsDestroyAllEntitiesToolEventInline();
  }
  SharedCtor();
}
inline void DestroyAllEntitiesToolEvent::SharedCtor() {
  _cached_size_ = 0;
}

inline DestroyEntityToolEvent::DestroyEntityToolEvent()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gametoolevents_2eproto::InitDefaultsDestroyEntityToolEventInline();
  }
  SharedCtor();
}
inline void DestroyEntityToolEvent::SharedCtor() {
  _cached_size_ = 0;
  ehandle_ = 0;
}

inline RestartMapToolEvent::RestartMapToolEvent()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gametoolevents_2eproto::InitDefaultsRestartMapToolEventInline();
  }
  SharedCtor();
}
inline void RestartMapToolEvent::SharedCtor() {
  _cached_size_ = 0;
}

inline SpawnEntityToolEvent::SpawnEntityToolEvent()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gametoolevents_2eproto::InitDefaultsSpawnEntityToolEventInline();
  }
  SharedCtor();
}
inline void SpawnEntityToolEvent::SharedCtor() {
  _cached_size_ = 0;
  entity_keyvalues_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  clientsideentity_ = false;
}

inline SpawnEntityToolEventResult::SpawnEntityToolEventResult()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gametoolevents_2eproto::InitDefaultsSpawnEntityToolEventResultInline();
  }
  SharedCtor();
}
inline void SpawnEntityToolEventResult::SharedCtor() {
  _cached_size_ = 0;
  ehandle_ = 0;
}

inline ToolEvent_GetEntityInfo::ToolEvent_GetEntityInfo()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gametoolevents_2eproto::InitDefaultsToolEvent_GetEntityInfoInline();
  }
  SharedCtor();
}
inline void ToolEvent_GetEntityInfo::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&ehandle_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&clientsideentity_) -
      reinterpret_cast<char*>(&ehandle_)) + sizeof(clientsideentity_));
}

inline ToolEvent_GetEntityInfoResult::ToolEvent_GetEntityInfoResult()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gametoolevents_2eproto::InitDefaultsToolEvent_GetEntityInfoResultInline();
  }
  SharedCtor();
}
inline void ToolEvent_GetEntityInfoResult::SharedCtor() {
  _cached_size_ = 0;
  cppclass_.UnsafeSetDefault(&::ToolEvent_GetEntityInfoResult::_default_cppclass_.get());
  classname_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&maxs_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(maxs_));
}

inline ToolEvent_GetEntityInputs::ToolEvent_GetEntityInputs()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gametoolevents_2eproto::InitDefaultsToolEvent_GetEntityInputsInline();
  }
  SharedCtor();
}
inline void ToolEvent_GetEntityInputs::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&ehandle_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&clientsideentity_) -
      reinterpret_cast<char*>(&ehandle_)) + sizeof(clientsideentity_));
}

inline ToolEvent_GetEntityInputsResult::ToolEvent_GetEntityInputsResult()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gametoolevents_2eproto::InitDefaultsToolEvent_GetEntityInputsResultInline();
  }
  SharedCtor();
}
inline void ToolEvent_GetEntityInputsResult::SharedCtor() {
  _cached_size_ = 0;
}

inline ToolEvent_SFMRecordingStateChanged::ToolEvent_SFMRecordingStateChanged()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gametoolevents_2eproto::InitDefaultsToolEvent_SFMRecordingStateChangedInline();
  }
  SharedCtor();
}
inline void ToolEvent_SFMRecordingStateChanged::SharedCtor() {
  _cached_size_ = 0;
  isrecording_ = false;
}

inline ToolEvent_SFMToolActiveStateChanged::ToolEvent_SFMToolActiveStateChanged()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gametoolevents_2eproto::InitDefaultsToolEvent_SFMToolActiveStateChangedInline();
  }
  SharedCtor();
}
inline void ToolEvent_SFMToolActiveStateChanged::SharedCtor() {
  _cached_size_ = 0;
  isactive_ = false;
}

inline ToolTraceRayResult::ToolTraceRayResult()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gametoolevents_2eproto::InitDefaultsToolTraceRayResultInline();
  }
  SharedCtor();
}
inline void ToolTraceRayResult::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&impact_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&ehandle_) -
      reinterpret_cast<char*>(&impact_)) + sizeof(ehandle_));
}

inline TraceRayServerToolEvent::TraceRayServerToolEvent()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gametoolevents_2eproto::InitDefaultsTraceRayServerToolEventInline();
  }
  SharedCtor();
}
inline void TraceRayServerToolEvent::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&start_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&end_) -
      reinterpret_cast<char*>(&start_)) + sizeof(end_));
}

inline CCLCMsg_VoiceData::CCLCMsg_VoiceData()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_netmessages_2eproto::InitDefaultsCCLCMsg_VoiceDataInline();
  }
  SharedCtor();
}
inline void CCLCMsg_VoiceData::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&audio_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&tick_) -
      reinterpret_cast<char*>(&audio_)) + sizeof(tick_));
}

inline CSVCMsg_VoiceData::CSVCMsg_VoiceData()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_netmessages_2eproto::InitDefaultsCSVCMsg_VoiceDataInline();
  }
  SharedCtor();
}
inline void CSVCMsg_VoiceData::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&audio_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&tick_) -
      reinterpret_cast<char*>(&audio_)) + sizeof(tick_));
}

inline CSVCMsg_HLTVStatus::CSVCMsg_HLTVStatus()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_netmessages_2eproto::InitDefaultsCSVCMsg_HLTVStatusInline();
  }
  SharedCtor();
}
inline void CSVCMsg_HLTVStatus::SharedCtor() {
  _cached_size_ = 0;
  master_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(&clients_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&proxies_) -
      reinterpret_cast<char*>(&clients_)) + sizeof(proxies_));
}

inline CUserMessageAchievementEvent::CUserMessageAchievementEvent()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageAchievementEventInline();
  }
  SharedCtor();
}
inline void CUserMessageAchievementEvent::SharedCtor() {
  _cached_size_ = 0;
  achievement_ = 0u;
}

inline CUserMessageCloseCaption::CUserMessageCloseCaption()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageCloseCaptionInline();
  }
  SharedCtor();
}
inline void CUserMessageCloseCaption::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&hash_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&ent_index_) -
      reinterpret_cast<char*>(&hash_)) + sizeof(ent_index_));
}

inline CUserMessageCloseCaptionDirect::CUserMessageCloseCaptionDirect()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageCloseCaptionDirectInline();
  }
  SharedCtor();
}
inline void CUserMessageCloseCaptionDirect::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&hash_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&ent_index_) -
      reinterpret_cast<char*>(&hash_)) + sizeof(ent_index_));
}

inline CUserMessageCurrentTimescale::CUserMessageCurrentTimescale()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageCurrentTimescaleInline();
  }
  SharedCtor();
}
inline void CUserMessageCurrentTimescale::SharedCtor() {
  _cached_size_ = 0;
  current_ = 0;
}

inline CUserMessageDesiredTimescale::CUserMessageDesiredTimescale()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageDesiredTimescaleInline();
  }
  SharedCtor();
}
inline void CUserMessageDesiredTimescale::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&desired_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&blenddeltamultiplier_) -
      reinterpret_cast<char*>(&desired_)) + sizeof(blenddeltamultiplier_));
}

inline CUserMessageFade::CUserMessageFade()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageFadeInline();
  }
  SharedCtor();
}
inline void CUserMessageFade::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&duration_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&color_) -
      reinterpret_cast<char*>(&duration_)) + sizeof(color_));
}

inline CUserMessageGameTitle::CUserMessageGameTitle()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageGameTitleInline();
  }
  SharedCtor();
}
inline void CUserMessageGameTitle::SharedCtor() {
  _cached_size_ = 0;
}

inline CUserMessageHintText::CUserMessageHintText()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageHintTextInline();
  }
  SharedCtor();
}
inline void CUserMessageHintText::SharedCtor() {
  _cached_size_ = 0;
  message_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

inline CUserMessageHudMsg::CUserMessageHudMsg()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageHudMsgInline();
  }
  SharedCtor();
}
inline void CUserMessageHudMsg::SharedCtor() {
  _cached_size_ = 0;
  message_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(&channel_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&fx_time_) -
      reinterpret_cast<char*>(&channel_)) + sizeof(fx_time_));
}

inline CUserMessageHudText::CUserMessageHudText()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageHudTextInline();
  }
  SharedCtor();
}
inline void CUserMessageHudText::SharedCtor() {
  _cached_size_ = 0;
  message_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

inline CUserMessageKeyHintText::CUserMessageKeyHintText()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageKeyHintTextInline();
  }
  SharedCtor();
}
inline void CUserMessageKeyHintText::SharedCtor() {
  _cached_size_ = 0;
}

inline CUserMessageColoredText::CUserMessageColoredText()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageColoredTextInline();
  }
  SharedCtor();
}
inline void CUserMessageColoredText::SharedCtor() {
  _cached_size_ = 0;
  text_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(&color_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&context_team_id_) -
      reinterpret_cast<char*>(&color_)) + sizeof(context_team_id_));
}

inline CUserMessageRequestState::CUserMessageRequestState()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageRequestStateInline();
  }
  SharedCtor();
}
inline void CUserMessageRequestState::SharedCtor() {
  _cached_size_ = 0;
}

inline CUserMessageResetHUD::CUserMessageResetHUD()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageResetHUDInline();
  }
  SharedCtor();
}
inline void CUserMessageResetHUD::SharedCtor() {
  _cached_size_ = 0;
}

inline CUserMessageRumble::CUserMessageRumble()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageRumbleInline();
  }
  SharedCtor();
}
inline void CUserMessageRumble::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&index_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&flags_) -
      reinterpret_cast<char*>(&index_)) + sizeof(flags_));
}

inline CUserMessageSayText::CUserMessageSayText()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageSayTextInline();
  }
  SharedCtor();
}
inline void CUserMessageSayText::SharedCtor() {
  _cached_size_ = 0;
  text_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(&playerindex_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&chat_) -
      reinterpret_cast<char*>(&playerindex_)) + sizeof(chat_));
}

inline CUserMessageSayText2::CUserMessageSayText2()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageSayText2Inline();
  }
  SharedCtor();
}
inline void CUserMessageSayText2::SharedCtor() {
  _cached_size_ = 0;
  messagename_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  param1_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  param2_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  param3_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  param4_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(&entityindex_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&chat_) -
      reinterpret_cast<char*>(&entityindex_)) + sizeof(chat_));
}

inline CUserMessageSayTextChannel::CUserMessageSayTextChannel()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageSayTextChannelInline();
  }
  SharedCtor();
}
inline void CUserMessageSayTextChannel::SharedCtor() {
  _cached_size_ = 0;
  text_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(&player_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&channel_) -
      reinterpret_cast<char*>(&player_)) + sizeof(channel_));
}

inline CUserMessageShake::CUserMessageShake()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageShakeInline();
  }
  SharedCtor();
}
inline void CUserMessageShake::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&command_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&duration_) -
      reinterpret_cast<char*>(&command_)) + sizeof(duration_));
}

inline CUserMessageShakeDir::CUserMessageShakeDir()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageShakeDirInline();
  }
  SharedCtor();
}
inline void CUserMessageShakeDir::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&shake_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&direction_) -
      reinterpret_cast<char*>(&shake_)) + sizeof(direction_));
}

inline CUserMessageTextMsg::CUserMessageTextMsg()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageTextMsgInline();
  }
  SharedCtor();
}
inline void CUserMessageTextMsg::SharedCtor() {
  _cached_size_ = 0;
  dest_ = 0u;
}

inline CUserMessageScreenTilt::CUserMessageScreenTilt()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageScreenTiltInline();
  }
  SharedCtor();
}
inline void CUserMessageScreenTilt::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&angle_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&time_) -
      reinterpret_cast<char*>(&angle_)) + sizeof(time_));
}

inline CUserMessageTrain::CUserMessageTrain()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageTrainInline();
  }
  SharedCtor();
}
inline void CUserMessageTrain::SharedCtor() {
  _cached_size_ = 0;
  position_ = 0u;
}

inline CUserMessageVGUIMenu::CUserMessageVGUIMenu()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageVGUIMenuInline();
  }
  SharedCtor();
}
inline void CUserMessageVGUIMenu::SharedCtor() {
  _cached_size_ = 0;
  name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  show_ = false;
}

inline CUserMessageVoiceMask::CUserMessageVoiceMask()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageVoiceMaskInline();
  }
  SharedCtor();
}
inline void CUserMessageVoiceMask::SharedCtor() {
  _cached_size_ = 0;
  mod_enable_ = false;
}

inline CUserMessageVoiceSubtitle::CUserMessageVoiceSubtitle()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageVoiceSubtitleInline();
  }
  SharedCtor();
}
inline void CUserMessageVoiceSubtitle::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&player_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&item_) -
      reinterpret_cast<char*>(&player_)) + sizeof(item_));
}

inline CUserMessageSendAudio::CUserMessageSendAudio()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageSendAudioInline();
  }
  SharedCtor();
}
inline void CUserMessageSendAudio::SharedCtor() {
  _cached_size_ = 0;
  soundname_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  stop_ = false;
}

inline CUserMessageItemPickup::CUserMessageItemPickup()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageItemPickupInline();
  }
  SharedCtor();
}
inline void CUserMessageItemPickup::SharedCtor() {
  _cached_size_ = 0;
  itemname_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

inline CUserMessageAmmoDenied::CUserMessageAmmoDenied()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageAmmoDeniedInline();
  }
  SharedCtor();
}
inline void CUserMessageAmmoDenied::SharedCtor() {
  _cached_size_ = 0;
  ammo_id_ = 0u;
}

inline CUserMessageCrosshairAngle::CUserMessageCrosshairAngle()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageCrosshairAngleInline();
  }
  SharedCtor();
}
inline void CUserMessageCrosshairAngle::SharedCtor() {
  _cached_size_ = 0;
  angcrosshair_ = NULL;
}

inline CUserMessageShowMenu::CUserMessageShowMenu()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageShowMenuInline();
  }
  SharedCtor();
}
inline void CUserMessageShowMenu::SharedCtor() {
  _cached_size_ = 0;
  menustring_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(&validslots_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&needmore_) -
      reinterpret_cast<char*>(&validslots_)) + sizeof(needmore_));
}

inline CUserMessageCreditsMsg::CUserMessageCreditsMsg()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageCreditsMsgInline();
  }
  SharedCtor();
}
inline void CUserMessageCreditsMsg::SharedCtor() {
  _cached_size_ = 0;
  logo_length_ = 0;
  rolltype_ = -1;
}

inline CEntityMessageScreenOverlay::CEntityMessageScreenOverlay()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCEntityMessageScreenOverlayInline();
  }
  SharedCtor();
}
inline void CEntityMessageScreenOverlay::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&entity_msg_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&start_effect_) -
      reinterpret_cast<char*>(&entity_msg_)) + sizeof(start_effect_));
}

inline CEntityMessageRemoveAllDecals::CEntityMessageRemoveAllDecals()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCEntityMessageRemoveAllDecalsInline();
  }
  SharedCtor();
}
inline void CEntityMessageRemoveAllDecals::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&entity_msg_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&remove_decals_) -
      reinterpret_cast<char*>(&entity_msg_)) + sizeof(remove_decals_));
}

inline CEntityMessagePropagateForce::CEntityMessagePropagateForce()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCEntityMessagePropagateForceInline();
  }
  SharedCtor();
}
inline void CEntityMessagePropagateForce::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&impulse_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&entity_msg_) -
      reinterpret_cast<char*>(&impulse_)) + sizeof(entity_msg_));
}

inline CEntityMessageDoSpark::CEntityMessageDoSpark()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCEntityMessageDoSparkInline();
  }
  SharedCtor();
}
inline void CEntityMessageDoSpark::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&duration_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(duration_));
}

inline CEntityMessageFixAngle::CEntityMessageFixAngle()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCEntityMessageFixAngleInline();
  }
  SharedCtor();
}
inline void CEntityMessageFixAngle::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&angle_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&relative_) -
      reinterpret_cast<char*>(&angle_)) + sizeof(relative_));
}

inline CUserMessageCloseCaptionPlaceholder::CUserMessageCloseCaptionPlaceholder()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageCloseCaptionPlaceholderInline();
  }
  SharedCtor();
}
inline void CUserMessageCloseCaptionPlaceholder::SharedCtor() {
  _cached_size_ = 0;
  string_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(&duration_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&ent_index_) -
      reinterpret_cast<char*>(&duration_)) + sizeof(ent_index_));
}

inline CUserMessageCameraTransition::CUserMessageCameraTransition()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageCameraTransitionInline();
  }
  SharedCtor();
}
inline void CUserMessageCameraTransition::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&params_data_driven_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&duration_) -
      reinterpret_cast<char*>(&params_data_driven_)) + sizeof(duration_));
}

inline CUserMessageAudioParameter::CUserMessageAudioParameter()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageAudioParameterInline();
  }
  SharedCtor();
}
inline void CUserMessageAudioParameter::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&parameter_type_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&int_value_) -
      reinterpret_cast<char*>(&parameter_type_)) + sizeof(int_value_));
}

inline CUserMsg_ParticleManager::CUserMsg_ParticleManager()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_ParticleManagerInline();
  }
  SharedCtor();
}
inline void CUserMsg_ParticleManager::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&release_particle_index_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&index_) -
      reinterpret_cast<char*>(&release_particle_index_)) + sizeof(index_));
}

inline CUserMsg_HudError::CUserMsg_HudError()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_HudErrorInline();
  }
  SharedCtor();
}
inline void CUserMsg_HudError::SharedCtor() {
  _cached_size_ = 0;
  order_id_ = 0;
}

inline CUserMessageHapticsManagerPulse::CUserMessageHapticsManagerPulse()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageHapticsManagerPulseInline();
  }
  SharedCtor();
}
inline void CUserMessageHapticsManagerPulse::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&hand_id_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&effect_duration_) -
      reinterpret_cast<char*>(&hand_id_)) + sizeof(effect_duration_));
}

inline CUserMessageHapticsManagerEffect::CUserMessageHapticsManagerEffect()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMessageHapticsManagerEffectInline();
  }
  SharedCtor();
}
inline void CUserMessageHapticsManagerEffect::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&hand_id_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&effect_scale_) -
      reinterpret_cast<char*>(&hand_id_)) + sizeof(effect_scale_));
}

inline CMsgPlaceDecalEvent::CMsgPlaceDecalEvent()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gameevents_2eproto::InitDefaultsCMsgPlaceDecalEventInline();
  }
  SharedCtor();
}
inline void CMsgPlaceDecalEvent::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&position_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&is_adjacent_) -
      reinterpret_cast<char*>(&position_)) + sizeof(is_adjacent_));
}

inline CMsgClearWorldDecalsEvent::CMsgClearWorldDecalsEvent()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gameevents_2eproto::InitDefaultsCMsgClearWorldDecalsEventInline();
  }
  SharedCtor();
}
inline void CMsgClearWorldDecalsEvent::SharedCtor() {
  _cached_size_ = 0;
  flagstoclear_ = 0u;
}

inline CMsgClearEntityDecalsEvent::CMsgClearEntityDecalsEvent()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gameevents_2eproto::InitDefaultsCMsgClearEntityDecalsEventInline();
  }
  SharedCtor();
}
inline void CMsgClearEntityDecalsEvent::SharedCtor() {
  _cached_size_ = 0;
  flagstoclear_ = 0u;
}

inline CMsgClearDecalsForSkeletonInstanceEvent::CMsgClearDecalsForSkeletonInstanceEvent()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gameevents_2eproto::InitDefaultsCMsgClearDecalsForSkeletonInstanceEventInline();
  }
  SharedCtor();
}
inline void CMsgClearDecalsForSkeletonInstanceEvent::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&flagstoclear_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&skeletoninstancehash_) -
      reinterpret_cast<char*>(&flagstoclear_)) + sizeof(skeletoninstancehash_));
}

inline CMsgSource1LegacyGameEventList::CMsgSource1LegacyGameEventList()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gameevents_2eproto::InitDefaultsCMsgSource1LegacyGameEventListInline();
  }
  SharedCtor();
}
inline void CMsgSource1LegacyGameEventList::SharedCtor() {
  _cached_size_ = 0;
}

inline CMsgSource1LegacyListenEvents::CMsgSource1LegacyListenEvents()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gameevents_2eproto::InitDefaultsCMsgSource1LegacyListenEventsInline();
  }
  SharedCtor();
}
inline void CMsgSource1LegacyListenEvents::SharedCtor() {
  _cached_size_ = 0;
  playerslot_ = 0;
}

inline CMsgSource1LegacyGameEvent::CMsgSource1LegacyGameEvent()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gameevents_2eproto::InitDefaultsCMsgSource1LegacyGameEventInline();
  }
  SharedCtor();
}
inline void CMsgSource1LegacyGameEvent::SharedCtor() {
  _cached_size_ = 0;
  event_name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  eventid_ = 0;
}

inline CMsgSosStartSoundEvent::CMsgSosStartSoundEvent()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gameevents_2eproto::InitDefaultsCMsgSosStartSoundEventInline();
  }
  SharedCtor();
}
inline void CMsgSosStartSoundEvent::SharedCtor() {
  _cached_size_ = 0;
  packed_params_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(&soundevent_guid_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&start_time_) -
      reinterpret_cast<char*>(&soundevent_guid_)) + sizeof(start_time_));
}

inline CMsgSosStopSoundEvent::CMsgSosStopSoundEvent()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gameevents_2eproto::InitDefaultsCMsgSosStopSoundEventInline();
  }
  SharedCtor();
}
inline void CMsgSosStopSoundEvent::SharedCtor() {
  _cached_size_ = 0;
  soundevent_guid_ = 0;
}

inline CMsgSosSetSoundEventParams::CMsgSosSetSoundEventParams()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gameevents_2eproto::InitDefaultsCMsgSosSetSoundEventParamsInline();
  }
  SharedCtor();
}
inline void CMsgSosSetSoundEventParams::SharedCtor() {
  _cached_size_ = 0;
  packed_params_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  soundevent_guid_ = 0;
}

inline CMsgSosSetLibraryStackFields::CMsgSosSetLibraryStackFields()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gameevents_2eproto::InitDefaultsCMsgSosSetLibraryStackFieldsInline();
  }
  SharedCtor();
}
inline void CMsgSosSetLibraryStackFields::SharedCtor() {
  _cached_size_ = 0;
  packed_fields_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  stack_hash_ = 0u;
}

inline CMsgSosStopSoundEventHash::CMsgSosStopSoundEventHash()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_gameevents_2eproto::InitDefaultsCMsgSosStopSoundEventHashInline();
  }
  SharedCtor();
}
inline void CMsgSosStopSoundEventHash::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&soundevent_hash_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&source_entity_index_) -
      reinterpret_cast<char*>(&soundevent_hash_)) + sizeof(source_entity_index_));
}

inline CP2P_TextMessage::CP2P_TextMessage()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_c_5fpeer2peer_5fnetmessages_2eproto::InitDefaultsCP2P_TextMessageInline();
  }
  SharedCtor();
}
inline void CP2P_TextMessage::SharedCtor() {
  _cached_size_ = 0;
  text_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

inline CP2P_Voice::CP2P_Voice()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_c_5fpeer2peer_5fnetmessages_2eproto::InitDefaultsCP2P_VoiceInline();
  }
  SharedCtor();
}
inline void CP2P_Voice::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&audio_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&broadcast_group_) -
      reinterpret_cast<char*>(&audio_)) + sizeof(broadcast_group_));
}

inline CP2P_Ping::CP2P_Ping()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_c_5fpeer2peer_5fnetmessages_2eproto::InitDefaultsCP2P_PingInline();
  }
  SharedCtor();
}
inline void CP2P_Ping::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&send_time_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&is_reply_) -
      reinterpret_cast<char*>(&send_time_)) + sizeof(is_reply_));
}

inline CClientMsg_ClientUIEvent::CClientMsg_ClientUIEvent()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_clientmessages_2eproto::InitDefaultsCClientMsg_ClientUIEventInline();
  }
  SharedCtor();
}
inline void CClientMsg_ClientUIEvent::SharedCtor() {
  _cached_size_ = 0;
  data1_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  data2_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(&event_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&client_ehandle_) -
      reinterpret_cast<char*>(&event_)) + sizeof(client_ehandle_));
}

inline CClientMsg_RotateAnchor::CClientMsg_RotateAnchor()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_clientmessages_2eproto::InitDefaultsCClientMsg_RotateAnchorInline();
  }
  SharedCtor();
}
inline void CClientMsg_RotateAnchor::SharedCtor() {
  _cached_size_ = 0;
  angle_ = 0;
}

inline CMsgTEEffectDispatch::CMsgTEEffectDispatch()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEEffectDispatchInline();
  }
  SharedCtor();
}
inline void CMsgTEEffectDispatch::SharedCtor() {
  _cached_size_ = 0;
  effectdata_ = NULL;
}

inline CMsgTEArmorRicochet::CMsgTEArmorRicochet()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEArmorRicochetInline();
  }
  SharedCtor();
}
inline void CMsgTEArmorRicochet::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&pos_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&dir_) -
      reinterpret_cast<char*>(&pos_)) + sizeof(dir_));
}

inline CMsgTEBeamEntPoint::CMsgTEBeamEntPoint()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEBeamEntPointInline();
  }
  SharedCtor();
}
inline void CMsgTEBeamEntPoint::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&base_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&endentity_) -
      reinterpret_cast<char*>(&base_)) + sizeof(endentity_));
}

inline CMsgTEBeamEnts::CMsgTEBeamEnts()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEBeamEntsInline();
  }
  SharedCtor();
}
inline void CMsgTEBeamEnts::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&base_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&endentity_) -
      reinterpret_cast<char*>(&base_)) + sizeof(endentity_));
}

inline CMsgTEBeamPoints::CMsgTEBeamPoints()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEBeamPointsInline();
  }
  SharedCtor();
}
inline void CMsgTEBeamPoints::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&base_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&end_) -
      reinterpret_cast<char*>(&base_)) + sizeof(end_));
}

inline CMsgTEBeamRing::CMsgTEBeamRing()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEBeamRingInline();
  }
  SharedCtor();
}
inline void CMsgTEBeamRing::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&base_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&endentity_) -
      reinterpret_cast<char*>(&base_)) + sizeof(endentity_));
}

inline CMsgTEBSPDecal::CMsgTEBSPDecal()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEBSPDecalInline();
  }
  SharedCtor();
}
inline void CMsgTEBSPDecal::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&index_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(index_));
}

inline CMsgTEBubbles::CMsgTEBubbles()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEBubblesInline();
  }
  SharedCtor();
}
inline void CMsgTEBubbles::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&mins_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&speed_) -
      reinterpret_cast<char*>(&mins_)) + sizeof(speed_));
}

inline CMsgTEBubbleTrail::CMsgTEBubbleTrail()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEBubbleTrailInline();
  }
  SharedCtor();
}
inline void CMsgTEBubbleTrail::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&mins_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&speed_) -
      reinterpret_cast<char*>(&mins_)) + sizeof(speed_));
}

inline CMsgTEDecal::CMsgTEDecal()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEDecalInline();
  }
  SharedCtor();
}
inline void CMsgTEDecal::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&index_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(index_));
}

inline CMsgTEWorldDecal::CMsgTEWorldDecal()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEWorldDecalInline();
  }
  SharedCtor();
}
inline void CMsgTEWorldDecal::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&index_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(index_));
}

inline CMsgTEEnergySplash::CMsgTEEnergySplash()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEEnergySplashInline();
  }
  SharedCtor();
}
inline void CMsgTEEnergySplash::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&pos_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&explosive_) -
      reinterpret_cast<char*>(&pos_)) + sizeof(explosive_));
}

inline CMsgTEFizz::CMsgTEFizz()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEFizzInline();
  }
  SharedCtor();
}
inline void CMsgTEFizz::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&entity_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&current_) -
      reinterpret_cast<char*>(&entity_)) + sizeof(current_));
}

inline CMsgTEShatterSurface::CMsgTEShatterSurface()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEShatterSurfaceInline();
  }
  SharedCtor();
}
inline void CMsgTEShatterSurface::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&backcolor_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(backcolor_));
}

inline CMsgTEGlowSprite::CMsgTEGlowSprite()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEGlowSpriteInline();
  }
  SharedCtor();
}
inline void CMsgTEGlowSprite::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&brightness_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(brightness_));
}

inline CMsgTEImpact::CMsgTEImpact()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEImpactInline();
  }
  SharedCtor();
}
inline void CMsgTEImpact::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&type_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(type_));
}

inline CMsgTEMuzzleFlash::CMsgTEMuzzleFlash()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEMuzzleFlashInline();
  }
  SharedCtor();
}
inline void CMsgTEMuzzleFlash::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&type_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(type_));
}

inline CMsgTEBloodStream::CMsgTEBloodStream()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEBloodStreamInline();
  }
  SharedCtor();
}
inline void CMsgTEBloodStream::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&amount_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(amount_));
}

inline CMsgTEExplosion::CMsgTEExplosion()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEExplosionInline();
  }
  SharedCtor();
}
inline void CMsgTEExplosion::SharedCtor() {
  _cached_size_ = 0;
  effect_name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&explosion_type_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(explosion_type_));
}

inline CMsgTEDust::CMsgTEDust()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEDustInline();
  }
  SharedCtor();
}
inline void CMsgTEDust::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&speed_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(speed_));
}

inline CMsgTELargeFunnel::CMsgTELargeFunnel()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTELargeFunnelInline();
  }
  SharedCtor();
}
inline void CMsgTELargeFunnel::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&reversed_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(reversed_));
}

inline CMsgTESparks::CMsgTESparks()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTESparksInline();
  }
  SharedCtor();
}
inline void CMsgTESparks::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&length_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(length_));
}

inline CMsgTEPhysicsProp::CMsgTEPhysicsProp()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEPhysicsPropInline();
  }
  SharedCtor();
}
inline void CMsgTEPhysicsProp::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&scale_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(scale_));
}

inline CMsgTEPlayerDecal::CMsgTEPlayerDecal()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEPlayerDecalInline();
  }
  SharedCtor();
}
inline void CMsgTEPlayerDecal::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&entity_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(entity_));
}

inline CMsgTEProjectedDecal::CMsgTEProjectedDecal()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTEProjectedDecalInline();
  }
  SharedCtor();
}
inline void CMsgTEProjectedDecal::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&distance_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(distance_));
}

inline CMsgTESmoke::CMsgTESmoke()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_te_2eproto::InitDefaultsCMsgTESmokeInline();
  }
  SharedCtor();
}
inline void CMsgTESmoke::SharedCtor() {
  _cached_size_ = 0;
  ::memset(&origin_, 0, static_cast<size_t>(
      reinterpret_cast<char*>(&scale_) -
      reinterpret_cast<char*>(&origin_)) + sizeof(scale_));
}

inline CUserMsg_CustomGameEvent::CUserMsg_CustomGameEvent()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_usermessages_2eproto::InitDefaultsCUserMsg_CustomGameEvent();
  }
  SharedCtor();
}
inline void CUserMsg_CustomGameEvent::SharedCtor() {
  _cached_size_ = 0;
  event_name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  data_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

inline CClientMsg_CustomGameEvent::CClientMsg_CustomGameEvent()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_clientmessages_2eproto::InitDefaultsCClientMsg_CustomGameEvent();
  }
  SharedCtor();
}
inline void CClientMsg_CustomGameEvent::SharedCtor() {
  _cached_size_ = 0;
  event_name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  data_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

inline CClientMsg_CustomGameEventBounce::CClientMsg_CustomGameEventBounce()
  : ::google::protobuf::Message(), _internal_metadata_(NULL) {
  if (GOOGLE_PREDICT_TRUE(this != internal_default_instance())) {
    ::protobuf_clientmessages_2eproto::InitDefaultsCClientMsg_CustomGameEventBounce();
  }
  SharedCtor();
}
inline void CClientMsg_CustomGameEventBounce::SharedCtor() {
  _cached_size_ = 0;
  event_name_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  data_.UnsafeSetDefault(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  player_index_ = 0;
}

DestroyAllEntitiesToolEvent::~DestroyAllEntitiesToolEvent() {
  SharedDtor();
}
void DestroyAllEntitiesToolEvent::SharedDtor() {
}

DestroyEntityToolEvent::~DestroyEntityToolEvent() {
  SharedDtor();
}
void DestroyEntityToolEvent::SharedDtor() {
}

RestartMapToolEvent::~RestartMapToolEvent() {
  SharedDtor();
}
void RestartMapToolEvent::SharedDtor() {
}

SpawnEntityToolEvent::~SpawnEntityToolEvent() {
  SharedDtor();
}
void SpawnEntityToolEvent::SharedDtor() {
  entity_keyvalues_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

SpawnEntityToolEventResult::~SpawnEntityToolEventResult() {
  SharedDtor();
}
void SpawnEntityToolEventResult::SharedDtor() {
}

ToolEvent_GetEntityInfo::~ToolEvent_GetEntityInfo() {
  SharedDtor();
}
void ToolEvent_GetEntityInfo::SharedDtor() {
}

ToolEvent_GetEntityInfoResult::~ToolEvent_GetEntityInfoResult() {
  SharedDtor();
}
void ToolEvent_GetEntityInfoResult::SharedDtor() {
  cppclass_.DestroyNoArena(&::ToolEvent_GetEntityInfoResult::_default_cppclass_.get());
  classname_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  name_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  if (this != internal_default_instance()) delete origin_;
  if (this != internal_default_instance()) delete mins_;
  if (this != internal_default_instance()) delete maxs_;
}

ToolEvent_GetEntityInputs::~ToolEvent_GetEntityInputs() {
  SharedDtor();
}
void ToolEvent_GetEntityInputs::SharedDtor() {
}

ToolEvent_GetEntityInputsResult::~ToolEvent_GetEntityInputsResult() {
  SharedDtor();
}
void ToolEvent_GetEntityInputsResult::SharedDtor() {
}

ToolEvent_SFMRecordingStateChanged::~ToolEvent_SFMRecordingStateChanged() {
  SharedDtor();
}
void ToolEvent_SFMRecordingStateChanged::SharedDtor() {
}

ToolEvent_SFMToolActiveStateChanged::~ToolEvent_SFMToolActiveStateChanged() {
  SharedDtor();
}
void ToolEvent_SFMToolActiveStateChanged::SharedDtor() {
}

ToolTraceRayResult::~ToolTraceRayResult() {
  SharedDtor();
}
void ToolTraceRayResult::SharedDtor() {
  if (this != internal_default_instance()) delete impact_;
  if (this != internal_default_instance()) delete normal_;
}

TraceRayServerToolEvent::~TraceRayServerToolEvent() {
  SharedDtor();
}
void TraceRayServerToolEvent::SharedDtor() {
  if (this != internal_default_instance()) delete start_;
  if (this != internal_default_instance()) delete end_;
}

CCLCMsg_VoiceData::~CCLCMsg_VoiceData() {
  SharedDtor();
}
void CCLCMsg_VoiceData::SharedDtor() {
  if (this != internal_default_instance()) delete audio_;
}

CSVCMsg_VoiceData::~CSVCMsg_VoiceData() {
  SharedDtor();
}
void CSVCMsg_VoiceData::SharedDtor() {
  if (this != internal_default_instance()) delete audio_;
}

CSVCMsg_HLTVStatus::~CSVCMsg_HLTVStatus() {
  SharedDtor();
}
void CSVCMsg_HLTVStatus::SharedDtor() {
  master_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CUserMessageAchievementEvent::~CUserMessageAchievementEvent() {
  SharedDtor();
}
void CUserMessageAchievementEvent::SharedDtor() {
}

CUserMessageCloseCaption::~CUserMessageCloseCaption() {
  SharedDtor();
}
void CUserMessageCloseCaption::SharedDtor() {
}

CUserMessageCloseCaptionDirect::~CUserMessageCloseCaptionDirect() {
  SharedDtor();
}
void CUserMessageCloseCaptionDirect::SharedDtor() {
}

CUserMessageCurrentTimescale::~CUserMessageCurrentTimescale() {
  SharedDtor();
}
void CUserMessageCurrentTimescale::SharedDtor() {
}

CUserMessageDesiredTimescale::~CUserMessageDesiredTimescale() {
  SharedDtor();
}
void CUserMessageDesiredTimescale::SharedDtor() {
}

CUserMessageFade::~CUserMessageFade() {
  SharedDtor();
}
void CUserMessageFade::SharedDtor() {
}

CUserMessageGameTitle::~CUserMessageGameTitle() {
  SharedDtor();
}
void CUserMessageGameTitle::SharedDtor() {
}

CUserMessageHintText::~CUserMessageHintText() {
  SharedDtor();
}
void CUserMessageHintText::SharedDtor() {
  message_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CUserMessageHudMsg::~CUserMessageHudMsg() {
  SharedDtor();
}
void CUserMessageHudMsg::SharedDtor() {
  message_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CUserMessageHudText::~CUserMessageHudText() {
  SharedDtor();
}
void CUserMessageHudText::SharedDtor() {
  message_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CUserMessageColoredText::~CUserMessageColoredText() {
  SharedDtor();
}
void CUserMessageColoredText::SharedDtor() {
  text_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CUserMessageRequestState::~CUserMessageRequestState() {
  SharedDtor();
}
void CUserMessageRequestState::SharedDtor() {
}

CUserMessageResetHUD::~CUserMessageResetHUD() {
  SharedDtor();
}
void CUserMessageResetHUD::SharedDtor() {
}

CUserMessageRumble::~CUserMessageRumble() {
  SharedDtor();
}
void CUserMessageRumble::SharedDtor() {
}

CUserMessageSayText::~CUserMessageSayText() {
  SharedDtor();
}
void CUserMessageSayText::SharedDtor() {
  text_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CUserMessageSayText2::~CUserMessageSayText2() {
  SharedDtor();
}
void CUserMessageSayText2::SharedDtor() {
  messagename_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  param1_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  param2_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  param3_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  param4_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CUserMessageSayTextChannel::~CUserMessageSayTextChannel() {
  SharedDtor();
}
void CUserMessageSayTextChannel::SharedDtor() {
  text_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CUserMessageShake::~CUserMessageShake() {
  SharedDtor();
}
void CUserMessageShake::SharedDtor() {
}

CUserMessageShakeDir::~CUserMessageShakeDir() {
  SharedDtor();
}
void CUserMessageShakeDir::SharedDtor() {
  if (this != internal_default_instance()) delete shake_;
  if (this != internal_default_instance()) delete direction_;
}

CUserMessageScreenTilt::~CUserMessageScreenTilt() {
  SharedDtor();
}
void CUserMessageScreenTilt::SharedDtor() {
  if (this != internal_default_instance()) delete angle_;
}

CUserMessageTrain::~CUserMessageTrain() {
  SharedDtor();
}
void CUserMessageTrain::SharedDtor() {
}

CUserMessageVGUIMenu::~CUserMessageVGUIMenu() {
  SharedDtor();
}
void CUserMessageVGUIMenu::SharedDtor() {
  name_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CUserMessageVoiceMask::~CUserMessageVoiceMask() {
  SharedDtor();
}
void CUserMessageVoiceMask::SharedDtor() {
}

CUserMessageVoiceSubtitle::~CUserMessageVoiceSubtitle() {
  SharedDtor();
}
void CUserMessageVoiceSubtitle::SharedDtor() {
}

CUserMessageSendAudio::~CUserMessageSendAudio() {
  SharedDtor();
}
void CUserMessageSendAudio::SharedDtor() {
  soundname_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CUserMessageItemPickup::~CUserMessageItemPickup() {
  SharedDtor();
}
void CUserMessageItemPickup::SharedDtor() {
  itemname_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CUserMessageAmmoDenied::~CUserMessageAmmoDenied() {
  SharedDtor();
}
void CUserMessageAmmoDenied::SharedDtor() {
}

CUserMessageCrosshairAngle::~CUserMessageCrosshairAngle() {
  SharedDtor();
}
void CUserMessageCrosshairAngle::SharedDtor() {
  if (this != internal_default_instance()) delete angcrosshair_;
}

CUserMessageShowMenu::~CUserMessageShowMenu() {
  SharedDtor();
}
void CUserMessageShowMenu::SharedDtor() {
  menustring_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CUserMessageCreditsMsg::~CUserMessageCreditsMsg() {
  SharedDtor();
}
void CUserMessageCreditsMsg::SharedDtor() {
}

CEntityMessageScreenOverlay::~CEntityMessageScreenOverlay() {
  SharedDtor();
}
void CEntityMessageScreenOverlay::SharedDtor() {
  if (this != internal_default_instance()) delete entity_msg_;
}

CEntityMessageRemoveAllDecals::~CEntityMessageRemoveAllDecals() {
  SharedDtor();
}
void CEntityMessageRemoveAllDecals::SharedDtor() {
  if (this != internal_default_instance()) delete entity_msg_;
}

CEntityMessagePropagateForce::~CEntityMessagePropagateForce() {
  SharedDtor();
}
void CEntityMessagePropagateForce::SharedDtor() {
  if (this != internal_default_instance()) delete impulse_;
  if (this != internal_default_instance()) delete entity_msg_;
}

CEntityMessageDoSpark::~CEntityMessageDoSpark() {
  SharedDtor();
}
void CEntityMessageDoSpark::SharedDtor() {
  if (this != internal_default_instance()) delete origin_;
  if (this != internal_default_instance()) delete entity_msg_;
}

CEntityMessageFixAngle::~CEntityMessageFixAngle() {
  SharedDtor();
}
void CEntityMessageFixAngle::SharedDtor() {
  if (this != internal_default_instance()) delete angle_;
  if (this != internal_default_instance()) delete entity_msg_;
}

CUserMessageCloseCaptionPlaceholder::~CUserMessageCloseCaptionPlaceholder() {
  SharedDtor();
}
void CUserMessageCloseCaptionPlaceholder::SharedDtor() {
  string_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CUserMessageCameraTransition::~CUserMessageCameraTransition() {
  SharedDtor();
}
void CUserMessageCameraTransition::SharedDtor() {
  if (this != internal_default_instance()) delete params_data_driven_;
}

CUserMessageAudioParameter::~CUserMessageAudioParameter() {
  SharedDtor();
}
void CUserMessageAudioParameter::SharedDtor() {
}

CUserMsg_ParticleManager::~CUserMsg_ParticleManager() {
  SharedDtor();
}
void CUserMsg_ParticleManager::SharedDtor() {
  if (this != internal_default_instance()) delete release_particle_index_;
  if (this != internal_default_instance()) delete create_particle_;
  if (this != internal_default_instance()) delete destroy_particle_;
  if (this != internal_default_instance()) delete destroy_particle_involving_;
  if (this != internal_default_instance()) delete update_particle_;
  if (this != internal_default_instance()) delete update_particle_fwd_;
  if (this != internal_default_instance()) delete update_particle_orient_;
  if (this != internal_default_instance()) delete update_particle_fallback_;
  if (this != internal_default_instance()) delete update_particle_offset_;
  if (this != internal_default_instance()) delete update_particle_ent_;
  if (this != internal_default_instance()) delete update_particle_should_draw_;
  if (this != internal_default_instance()) delete update_particle_set_frozen_;
  if (this != internal_default_instance()) delete change_control_point_attachment_;
  if (this != internal_default_instance()) delete update_entity_position_;
  if (this != internal_default_instance()) delete set_particle_fow_properties_;
  if (this != internal_default_instance()) delete set_particle_text_;
  if (this != internal_default_instance()) delete set_particle_should_check_fow_;
  if (this != internal_default_instance()) delete set_control_point_model_;
  if (this != internal_default_instance()) delete set_control_point_snapshot_;
  if (this != internal_default_instance()) delete set_texture_attribute_;
  if (this != internal_default_instance()) delete set_scene_object_generic_flag_;
}

CUserMsg_HudError::~CUserMsg_HudError() {
  SharedDtor();
}
void CUserMsg_HudError::SharedDtor() {
}

CUserMessageHapticsManagerPulse::~CUserMessageHapticsManagerPulse() {
  SharedDtor();
}
void CUserMessageHapticsManagerPulse::SharedDtor() {
}

CUserMessageHapticsManagerEffect::~CUserMessageHapticsManagerEffect() {
  SharedDtor();
}
void CUserMessageHapticsManagerEffect::SharedDtor() {
}

CMsgPlaceDecalEvent::~CMsgPlaceDecalEvent() {
  SharedDtor();
}
void CMsgPlaceDecalEvent::SharedDtor() {
  if (this != internal_default_instance()) delete position_;
  if (this != internal_default_instance()) delete normal_;
  if (this != internal_default_instance()) delete saxis_;
}

CMsgClearWorldDecalsEvent::~CMsgClearWorldDecalsEvent() {
  SharedDtor();
}
void CMsgClearWorldDecalsEvent::SharedDtor() {
}

CMsgClearEntityDecalsEvent::~CMsgClearEntityDecalsEvent() {
  SharedDtor();
}
void CMsgClearEntityDecalsEvent::SharedDtor() {
}

CMsgClearDecalsForSkeletonInstanceEvent::~CMsgClearDecalsForSkeletonInstanceEvent() {
  SharedDtor();
}
void CMsgClearDecalsForSkeletonInstanceEvent::SharedDtor() {
}

CMsgSource1LegacyGameEventList::~CMsgSource1LegacyGameEventList() {
  SharedDtor();
}
void CMsgSource1LegacyGameEventList::SharedDtor() {
}

CMsgSource1LegacyListenEvents::~CMsgSource1LegacyListenEvents() {
  SharedDtor();
}
void CMsgSource1LegacyListenEvents::SharedDtor() {
}

CMsgSource1LegacyGameEvent::~CMsgSource1LegacyGameEvent() {
  SharedDtor();
}
void CMsgSource1LegacyGameEvent::SharedDtor() {
  event_name_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CMsgSosStartSoundEvent::~CMsgSosStartSoundEvent() {
  SharedDtor();
}
void CMsgSosStartSoundEvent::SharedDtor() {
  packed_params_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CMsgSosStopSoundEvent::~CMsgSosStopSoundEvent() {
  SharedDtor();
}
void CMsgSosStopSoundEvent::SharedDtor() {
}

CMsgSosSetSoundEventParams::~CMsgSosSetSoundEventParams() {
  SharedDtor();
}
void CMsgSosSetSoundEventParams::SharedDtor() {
  packed_params_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CMsgSosSetLibraryStackFields::~CMsgSosSetLibraryStackFields() {
  SharedDtor();
}
void CMsgSosSetLibraryStackFields::SharedDtor() {
  packed_fields_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CMsgSosStopSoundEventHash::~CMsgSosStopSoundEventHash() {
  SharedDtor();
}
void CMsgSosStopSoundEventHash::SharedDtor() {
}

CP2P_TextMessage::~CP2P_TextMessage() {
  SharedDtor();
}
void CP2P_TextMessage::SharedDtor() {
  text_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CP2P_Voice::~CP2P_Voice() {
  SharedDtor();
}
void CP2P_Voice::SharedDtor() {
  if (this != internal_default_instance()) delete audio_;
}

CP2P_Ping::~CP2P_Ping() {
  SharedDtor();
}
void CP2P_Ping::SharedDtor() {
}

CClientMsg_ClientUIEvent::~CClientMsg_ClientUIEvent() {
  SharedDtor();
}
void CClientMsg_ClientUIEvent::SharedDtor() {
  data1_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
  data2_.DestroyNoArena(&::google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CClientMsg_RotateAnchor::~CClientMsg_RotateAnchor() {
  SharedDtor();
}
void CClientMsg_RotateAnchor::SharedDtor() {
}

CMsgTEEffectDispatch::~CMsgTEEffectDispatch() {
  SharedDtor();
}
void CMsgTEEffectDispatch::SharedDtor() {
  if (this != internal_default_instance()) delete effectdata_;
}

CMsgTEArmorRicochet::~CMsgTEArmorRicochet() {
  SharedDtor();
}
void CMsgTEArmorRicochet::SharedDtor() {
  if (this != internal_default_instance()) delete pos_;
  if (this != internal_default_instance()) delete dir_;
}

CMsgTEBeamEntPoint::~CMsgTEBeamEntPoint() {
  SharedDtor();
}
void CMsgTEBeamEntPoint::SharedDtor() {
  if (this != internal_default_instance()) delete base_;
  if (this != internal_default_instance()) delete start_;
  if (this != internal_default_instance()) delete end_;
}

CMsgTEBeamEnts::~CMsgTEBeamEnts() {
  SharedDtor();
}
void CMsgTEBeamEnts::SharedDtor() {
  if (this != internal_default_instance()) delete base_;
}

CMsgTEBeamPoints::~CMsgTEBeamPoints() {
  SharedDtor();
}
void CMsgTEBeamPoints::SharedDtor() {
  if (this != internal_default_instance()) delete base_;
  if (this != internal_default_instance()) delete start_;
  if (this != internal_default_instance()) delete end_;
}

CMsgTEBeamRing::~CMsgTEBeamRing() {
  SharedDtor();
}
void CMsgTEBeamRing::SharedDtor() {
  if (this != internal_default_instance()) delete base_;
}

CMsgTEBSPDecal::~CMsgTEBSPDecal() {
  SharedDtor();
}
void CMsgTEBSPDecal::SharedDtor() {
  if (this != internal_default_instance()) delete origin_;
  if (this != internal_default_instance()) delete normal_;
  if (this != internal_default_instance()) delete saxis_;
}

CMsgTEBubbles::~CMsgTEBubbles() {
  SharedDtor();
}
void CMsgTEBubbles::SharedDtor() {
  if (this != internal_default_instance()) delete mins_;
  if (this != internal_default_instance()) delete maxs_;
}

CMsgTEBubbleTrail::~CMsgTEBubbleTrail() {
  SharedDtor();
}
void CMsgTEBubbleTrail::SharedDtor() {
  if (this != internal_default_instance()) delete mins_;
  if (this != internal_default_instance()) delete maxs_;
}

CMsgTEDecal::~CMsgTEDecal() {
  SharedDtor();
}
void CMsgTEDecal::SharedDtor() {
  if (this != internal_default_instance()) delete origin_;
  if (this != internal_default_instance()) delete start_;
}

CMsgTEWorldDecal::~CMsgTEWorldDecal() {
  SharedDtor();
}
void CMsgTEWorldDecal::SharedDtor() {
  if (this != internal_default_instance()) delete origin_;
  if (this != internal_default_instance()) delete normal_;
}

CMsgTEEnergySplash::~CMsgTEEnergySplash() {
  SharedDtor();
}
void CMsgTEEnergySplash::SharedDtor() {
  if (this != internal_default_instance()) delete pos_;
  if (this != internal_default_instance()) delete dir_;
}

CMsgTEFizz::~CMsgTEFizz() {
  SharedDtor();
}
void CMsgTEFizz::SharedDtor() {
}

CMsgTEShatterSurface::~CMsgTEShatterSurface() {
  SharedDtor();
}
void CMsgTEShatterSurface::SharedDtor() {
  if (this != internal_default_instance()) delete origin_;
  if (this != internal_default_instance()) delete angles_;
  if (this != internal_default_instance()) delete force_;
  if (this != internal_default_instance()) delete forcepos_;
}

CMsgTEGlowSprite::~CMsgTEGlowSprite() {
  SharedDtor();
}
void CMsgTEGlowSprite::SharedDtor() {
  if (this != internal_default_instance()) delete origin_;
}

CMsgTEImpact::~CMsgTEImpact() {
  SharedDtor();
}
void CMsgTEImpact::SharedDtor() {
  if (this != internal_default_instance()) delete origin_;
  if (this != internal_default_instance()) delete normal_;
}

CMsgTEMuzzleFlash::~CMsgTEMuzzleFlash() {
  SharedDtor();
}
void CMsgTEMuzzleFlash::SharedDtor() {
  if (this != internal_default_instance()) delete origin_;
  if (this != internal_default_instance()) delete angles_;
}

CMsgTEBloodStream::~CMsgTEBloodStream() {
  SharedDtor();
}
void CMsgTEBloodStream::SharedDtor() {
  if (this != internal_default_instance()) delete origin_;
  if (this != internal_default_instance()) delete direction_;
}

CMsgTEDust::~CMsgTEDust() {
  SharedDtor();
}
void CMsgTEDust::SharedDtor() {
  if (this != internal_default_instance()) delete origin_;
  if (this != internal_default_instance()) delete direction_;
}

CMsgTELargeFunnel::~CMsgTELargeFunnel() {
  SharedDtor();
}
void CMsgTELargeFunnel::SharedDtor() {
  if (this != internal_default_instance()) delete origin_;
}

CMsgTESparks::~CMsgTESparks() {
  SharedDtor();
}
void CMsgTESparks::SharedDtor() {
  if (this != internal_default_instance()) delete origin_;
  if (this != internal_default_instance()) delete direction_;
}

CMsgTEPhysicsProp::~CMsgTEPhysicsProp() {
  SharedDtor();
}
void CMsgTEPhysicsProp::SharedDtor() {
  if (this != internal_default_instance()) delete origin_;
  if (this != internal_default_instance()) delete velocity_;
  if (this != internal_default_instance()) delete angles_;
}

CMsgTEPlayerDecal::~CMsgTEPlayerDecal() {
  SharedDtor();
}
void CMsgTEPlayerDecal::SharedDtor() {
  if (this != internal_default_instance()) delete origin_;
}

CMsgTEProjectedDecal::~CMsgTEProjectedDecal() {
  SharedDtor();
}
void CMsgTEProjectedDecal::SharedDtor() {
  if (this != internal_default_instance()) delete origin_;
  if (this != internal_default_instance()) delete angles_;
}

CMsgTESmoke::~CMsgTESmoke() {
  SharedDtor();
}
void CMsgTESmoke::SharedDtor() {
  if (this != internal_default_instance()) delete origin_;
}

template <typename T>
class CBaseCmdKeyValues : public T {
public:
    CBaseCmdKeyValues() : m_pKeyValues(nullptr) {
        SetKeyValues(nullptr);
    }
    ~CBaseCmdKeyValues() override {
        if (m_pKeyValues) {
            m_pKeyValues->deleteThis();
            m_pKeyValues = nullptr;
        }
    }
    void SetKeyValues(KeyValues* pKV);
    KeyValues* m_pKeyValues;
};

class IProtobufBinding {
public:
    virtual const char* GetName() const = 0;
};

template <int MSG_ID, typename T>
class CProtobufBinding : public IProtobufBinding {
public:
    static std::string s_strName;

    const char* GetName() const override {
        if (s_strName.empty()) {
            T msg;
            char szID[32];
            V_snprintf(szID, sizeof(szID), "%d", MSG_ID);
            s_strName = msg.GetTypeName() + " [" + std::string(szID) + "]";
        }
        return s_strName.c_str();
    }
};

template <int MSG_ID, typename T>
std::string CProtobufBinding<MSG_ID, T>::s_strName;

CProtobufBinding<-1, DestroyAllEntitiesToolEvent> g_GetNameBinding_0;
CProtobufBinding<-1, DestroyEntityToolEvent> g_GetNameBinding_1;
CProtobufBinding<-1, RestartMapToolEvent> g_GetNameBinding_2;
CProtobufBinding<-1, SpawnEntityToolEvent> g_GetNameBinding_3;
CProtobufBinding<-1, SpawnEntityToolEventResult> g_GetNameBinding_4;
CProtobufBinding<-1, ToolEvent_GetEntityInfo> g_GetNameBinding_5;
CProtobufBinding<-1, ToolEvent_GetEntityInfoResult> g_GetNameBinding_6;
CProtobufBinding<-1, ToolEvent_GetEntityInputs> g_GetNameBinding_7;
CProtobufBinding<-1, ToolEvent_GetEntityInputsResult> g_GetNameBinding_8;
CProtobufBinding<-1, ToolEvent_SFMRecordingStateChanged> g_GetNameBinding_9;
CProtobufBinding<-1, ToolEvent_SFMToolActiveStateChanged> g_GetNameBinding_10;
CProtobufBinding<-1, ToolTraceRayResult> g_GetNameBinding_11;
CProtobufBinding<-1, TraceRayServerToolEvent> g_GetNameBinding_12;
CProtobufBinding<22, CCLCMsg_VoiceData> g_GetNameBinding_13;
CProtobufBinding<47, CSVCMsg_VoiceData> g_GetNameBinding_14;
CProtobufBinding<62, CSVCMsg_HLTVStatus> g_GetNameBinding_15;
CProtobufBinding<101, CUserMessageAchievementEvent> g_GetNameBinding_16;
CProtobufBinding<102, CUserMessageCloseCaption> g_GetNameBinding_17;
CProtobufBinding<103, CUserMessageCloseCaptionDirect> g_GetNameBinding_18;
CProtobufBinding<104, CUserMessageCurrentTimescale> g_GetNameBinding_19;
CProtobufBinding<105, CUserMessageDesiredTimescale> g_GetNameBinding_20;
CProtobufBinding<106, CUserMessageFade> g_GetNameBinding_21;
CProtobufBinding<107, CUserMessageGameTitle> g_GetNameBinding_22;
CProtobufBinding<109, CUserMessageHintText> g_GetNameBinding_23;
CProtobufBinding<110, CUserMessageHudMsg> g_GetNameBinding_24;
CProtobufBinding<111, CUserMessageHudText> g_GetNameBinding_25;
CProtobufBinding<112, CUserMessageKeyHintText> g_GetNameBinding_26;
CProtobufBinding<113, CUserMessageColoredText> g_GetNameBinding_27;
CProtobufBinding<114, CUserMessageRequestState> g_GetNameBinding_28;
CProtobufBinding<115, CUserMessageResetHUD> g_GetNameBinding_29;
CProtobufBinding<116, CUserMessageRumble> g_GetNameBinding_30;
CProtobufBinding<117, CUserMessageSayText> g_GetNameBinding_31;
CProtobufBinding<118, CUserMessageSayText2> g_GetNameBinding_32;
CProtobufBinding<119, CUserMessageSayTextChannel> g_GetNameBinding_33;
CProtobufBinding<120, CUserMessageShake> g_GetNameBinding_34;
CProtobufBinding<121, CUserMessageShakeDir> g_GetNameBinding_35;
CProtobufBinding<124, CUserMessageTextMsg> g_GetNameBinding_36;
CProtobufBinding<125, CUserMessageScreenTilt> g_GetNameBinding_37;
CProtobufBinding<126, CUserMessageTrain> g_GetNameBinding_38;
CProtobufBinding<127, CUserMessageVGUIMenu> g_GetNameBinding_39;
CProtobufBinding<128, CUserMessageVoiceMask> g_GetNameBinding_40;
CProtobufBinding<129, CUserMessageVoiceSubtitle> g_GetNameBinding_41;
CProtobufBinding<130, CUserMessageSendAudio> g_GetNameBinding_42;
CProtobufBinding<131, CUserMessageItemPickup> g_GetNameBinding_43;
CProtobufBinding<132, CUserMessageAmmoDenied> g_GetNameBinding_44;
CProtobufBinding<133, CUserMessageCrosshairAngle> g_GetNameBinding_45;
CProtobufBinding<134, CUserMessageShowMenu> g_GetNameBinding_46;
CProtobufBinding<135, CUserMessageCreditsMsg> g_GetNameBinding_47;
CProtobufBinding<137, CEntityMessageScreenOverlay> g_GetNameBinding_48;
CProtobufBinding<138, CEntityMessageRemoveAllDecals> g_GetNameBinding_49;
CProtobufBinding<139, CEntityMessagePropagateForce> g_GetNameBinding_50;
CProtobufBinding<140, CEntityMessageDoSpark> g_GetNameBinding_51;
CProtobufBinding<141, CEntityMessageFixAngle> g_GetNameBinding_52;
CProtobufBinding<142, CUserMessageCloseCaptionPlaceholder> g_GetNameBinding_53;
CProtobufBinding<143, CUserMessageCameraTransition> g_GetNameBinding_54;
CProtobufBinding<144, CUserMessageAudioParameter> g_GetNameBinding_55;
CProtobufBinding<145, CUserMsg_ParticleManager> g_GetNameBinding_56;
CProtobufBinding<146, CUserMsg_HudError> g_GetNameBinding_57;
CProtobufBinding<150, CUserMessageHapticsManagerPulse> g_GetNameBinding_58;
CProtobufBinding<151, CUserMessageHapticsManagerEffect> g_GetNameBinding_59;
CProtobufBinding<201, CMsgPlaceDecalEvent> g_GetNameBinding_60;
CProtobufBinding<202, CMsgClearWorldDecalsEvent> g_GetNameBinding_61;
CProtobufBinding<203, CMsgClearEntityDecalsEvent> g_GetNameBinding_62;
CProtobufBinding<204, CMsgClearDecalsForSkeletonInstanceEvent> g_GetNameBinding_63;
CProtobufBinding<205, CMsgSource1LegacyGameEventList> g_GetNameBinding_64;
CProtobufBinding<206, CMsgSource1LegacyListenEvents> g_GetNameBinding_65;
CProtobufBinding<207, CMsgSource1LegacyGameEvent> g_GetNameBinding_66;
CProtobufBinding<208, CMsgSosStartSoundEvent> g_GetNameBinding_67;
CProtobufBinding<209, CMsgSosStopSoundEvent> g_GetNameBinding_68;
CProtobufBinding<210, CMsgSosSetSoundEventParams> g_GetNameBinding_69;
CProtobufBinding<211, CMsgSosSetLibraryStackFields> g_GetNameBinding_70;
CProtobufBinding<212, CMsgSosStopSoundEventHash> g_GetNameBinding_71;
CProtobufBinding<256, CP2P_TextMessage> g_GetNameBinding_72;
CProtobufBinding<257, CP2P_Voice> g_GetNameBinding_73;
CProtobufBinding<258, CP2P_Ping> g_GetNameBinding_74;
CProtobufBinding<282, CClientMsg_ClientUIEvent> g_GetNameBinding_75;
CProtobufBinding<285, CClientMsg_RotateAnchor> g_GetNameBinding_76;
CProtobufBinding<400, CMsgTEEffectDispatch> g_GetNameBinding_77;
CProtobufBinding<401, CMsgTEArmorRicochet> g_GetNameBinding_78;
CProtobufBinding<402, CMsgTEBeamEntPoint> g_GetNameBinding_79;
CProtobufBinding<403, CMsgTEBeamEnts> g_GetNameBinding_80;
CProtobufBinding<404, CMsgTEBeamPoints> g_GetNameBinding_81;
CProtobufBinding<405, CMsgTEBeamRing> g_GetNameBinding_82;
CProtobufBinding<407, CMsgTEBSPDecal> g_GetNameBinding_83;
CProtobufBinding<408, CMsgTEBubbles> g_GetNameBinding_84;
CProtobufBinding<409, CMsgTEBubbleTrail> g_GetNameBinding_85;
CProtobufBinding<410, CMsgTEDecal> g_GetNameBinding_86;
CProtobufBinding<411, CMsgTEWorldDecal> g_GetNameBinding_87;
CProtobufBinding<412, CMsgTEEnergySplash> g_GetNameBinding_88;
CProtobufBinding<413, CMsgTEFizz> g_GetNameBinding_89;
CProtobufBinding<414, CMsgTEShatterSurface> g_GetNameBinding_90;
CProtobufBinding<415, CMsgTEGlowSprite> g_GetNameBinding_91;
CProtobufBinding<416, CMsgTEImpact> g_GetNameBinding_92;
CProtobufBinding<417, CMsgTEMuzzleFlash> g_GetNameBinding_93;
CProtobufBinding<418, CMsgTEBloodStream> g_GetNameBinding_94;
CProtobufBinding<419, CMsgTEExplosion> g_GetNameBinding_95;
CProtobufBinding<420, CMsgTEDust> g_GetNameBinding_96;
CProtobufBinding<421, CMsgTELargeFunnel> g_GetNameBinding_97;
CProtobufBinding<422, CMsgTESparks> g_GetNameBinding_98;
CProtobufBinding<423, CMsgTEPhysicsProp> g_GetNameBinding_99;
CProtobufBinding<424, CMsgTEPlayerDecal> g_GetNameBinding_100;
CProtobufBinding<425, CMsgTEProjectedDecal> g_GetNameBinding_101;
CProtobufBinding<426, CMsgTESmoke> g_GetNameBinding_102;
CProtobufBinding<148, CBaseCmdKeyValues<CUserMsg_CustomGameEvent>> g_GetNameKVBinding_0;
CProtobufBinding<280, CBaseCmdKeyValues<CClientMsg_CustomGameEvent>> g_GetNameKVBinding_1;
CProtobufBinding<281, CBaseCmdKeyValues<CClientMsg_CustomGameEventBounce>> g_GetNameKVBinding_2;
