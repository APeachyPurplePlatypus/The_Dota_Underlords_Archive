// src: RTTI (all 205 shipped CNetMessagePB<ID, T, G, R, U>::CProtobufBinding vtables across server.dll [98] + client.dll [107]);
//      disasm server.dll:0x0a1d80..0x0a1e03 (131 B, 3 CHAININFO chunks).
// Canonical recipe: area=protobuf_gen (14.29.30037, --profile valve, /Ob3, /Iwork/include).

#include "source2/protobuf_binding.h"

class CClientMsg_ClientUIEvent;
class CClientMsg_CustomGameEvent;
class CClientMsg_CustomGameEventBounce;
class CMsgSosStartSoundEvent;
class CMsgSosStopSoundEvent;
class CMsgSosStopSoundEventHash;
class CMsgSosSetSoundEventParams;
class CMsgSosSetLibraryStackFields;
class ToolEvent_SFMRecordingStateChanged;
class CUserMsg_CustomGameEvent;
class CUserMessageSayText2;
class CMsgSource1LegacyGameEventList;
class CMsgSource1LegacyListenEvents;
class CMsgSource1LegacyGameEvent;
class DestroyEntityToolEvent;
class DestroyAllEntitiesToolEvent;
class RestartMapToolEvent;
class ToolEvent_FireEntityInput;
class TraceRayServerToolEvent;
class ToolTraceRayResult;
class SpawnEntityToolEvent;
class SpawnEntityToolEventResult;
class ToolEvent_GetEntityInfo;
class ToolEvent_GetEntityInfoResult;
class ToolEvent_GetEntityInputs;
class ToolEvent_GetEntityInputsResult;
class ToolEvent_SFMToolActiveStateChanged;
class CUserMsg_ParticleManager;
class CUserMessageCurrentTimescale;
class CUserMessageDesiredTimescale;
class CUserMessageHintText;
class CUserMessageRequestState;
class CUserMessageVoiceMask;
class CUserMessageKeyHintText;
class CUserMessageItemPickup;
class CUserMessageAmmoDenied;
class CUserMessageCrosshairAngle;
class CUserMessageVGUIMenu;
class CUserMessageSayText;
class CUserMessageColoredText;
class CUserMessageSayTextChannel;
class CUserMessageShake;
class CUserMessageShakeDir;
class CUserMessageFade;
class CUserMessageTextMsg;
class CUserMessageAchievementEvent;
class CUserMessageRumble;
class CUserMessageScreenTilt;
class CUserMessageShowMenu;
class CUserMessageVoiceSubtitle;
class CUserMessageSendAudio;
class CUserMessageCloseCaption;
class CUserMessageCloseCaptionDirect;
class CUserMessageCloseCaptionPlaceholder;
class CUserMessageCameraTransition;
class CUserMessageAudioParameter;
class CUserMessageHudMsg;
class CUserMessageHudText;
class CUserMessageResetHUD;
class CUserMessageGameTitle;
class CUserMessageTrain;
class CUserMessageCreditsMsg;
class CEntityMessageScreenOverlay;
class CEntityMessageRemoveAllDecals;
class CEntityMessagePropagateForce;
class CEntityMessageDoSpark;
class CEntityMessageFixAngle;
class CUserMsg_HudError;
class CUserMessageHapticsManagerPulse;
class CUserMessageHapticsManagerEffect;
class CSVCMsg_HLTVStatus;
class CClientMsg_RotateAnchor;
class CMsgTEExplosion;
class CMsgTEArmorRicochet;
class CMsgTEBeamEntPoint;
class CMsgTEBeamEnts;
class CMsgTEBeamPoints;
class CMsgTEBeamRing;
class CMsgTEBloodStream;
class CMsgTEBSPDecal;
class CMsgTEBubbles;
class CMsgTEBubbleTrail;
class CMsgTEDecal;
class CMsgTEEffectDispatch;
class CMsgTEEnergySplash;
class CMsgTEFizz;
class CMsgTEDust;
class CMsgTEShatterSurface;
class CMsgTEGlowSprite;
class CMsgTEImpact;
class CMsgTELargeFunnel;
class CMsgTEMuzzleFlash;
class CMsgTEPhysicsProp;
class CMsgTEPlayerDecal;
class CMsgTEProjectedDecal;
class CMsgTESmoke;
class CMsgTESparks;
class CMsgTEWorldDecal;
class CP2P_TextMessage;
class CP2P_Voice;
class CP2P_Ping;
class CCLCMsg_VoiceData;
class CSVCMsg_VoiceData;
class CMsgPlaceDecalEvent;
class CMsgClearWorldDecalsEvent;
class CMsgClearEntityDecalsEvent;
class CMsgClearDecalsForSkeletonInstanceEvent;

template <class T> class CBaseCmdKeyValues;

template NetMessageHandle_t CNetMessagePB<282, CClientMsg_ClientUIEvent, 14, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x0a1d80, client.dll:0x08acc0)
template NetMessageHandle_t CNetMessagePB<280, CBaseCmdKeyValues<CClientMsg_CustomGameEvent>, 14, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x41d2d0, client.dll:0x2f5b70)
template NetMessageHandle_t CNetMessagePB<281, CBaseCmdKeyValues<CClientMsg_CustomGameEventBounce>, 14, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x41d360, client.dll:0x2f5c00)
template NetMessageHandle_t CNetMessagePB<208, CMsgSosStartSoundEvent, 4, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x41e070, client.dll:0x2f2200)
template NetMessageHandle_t CNetMessagePB<209, CMsgSosStopSoundEvent, 4, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x41e100, client.dll:0x2f2290)
template NetMessageHandle_t CNetMessagePB<212, CMsgSosStopSoundEventHash, 4, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x41e190, client.dll:0x2f2320)
template NetMessageHandle_t CNetMessagePB<210, CMsgSosSetSoundEventParams, 4, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x41e220, client.dll:0x2f23b0)
template NetMessageHandle_t CNetMessagePB<211, CMsgSosSetLibraryStackFields, 4, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x41e2b0, client.dll:0x2f2440)
template NetMessageHandle_t CNetMessagePB<-1, ToolEvent_SFMRecordingStateChanged, 11, 1, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x41e340, client.dll:0x2f24d0)
template NetMessageHandle_t CNetMessagePB<148, CBaseCmdKeyValues<CUserMsg_CustomGameEvent>, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x41ff80, client.dll:0x2f5ae0)
template NetMessageHandle_t CNetMessagePB<118, CUserMessageSayText2, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7781f0, client.dll:0x72f110)
template NetMessageHandle_t CNetMessagePB<205, CMsgSource1LegacyGameEventList, 10, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7799d0, client.dll:0x730c80)
template NetMessageHandle_t CNetMessagePB<206, CMsgSource1LegacyListenEvents, 10, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x779a60, client.dll:0x730d10)
template NetMessageHandle_t CNetMessagePB<207, CMsgSource1LegacyGameEvent, 5, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x779af0, client.dll:0x730da0)
template NetMessageHandle_t CNetMessagePB<-1, DestroyEntityToolEvent, 11, 1, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x77a1a0, client.dll:0x788370)
template NetMessageHandle_t CNetMessagePB<-1, DestroyAllEntitiesToolEvent, 11, 1, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x77a230, client.dll:0x788400)
template NetMessageHandle_t CNetMessagePB<-1, RestartMapToolEvent, 11, 1, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x77a2c0, client.dll:0x788490)
template NetMessageHandle_t CNetMessagePB<-1, ToolEvent_FireEntityInput, 11, 1, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x77a350, client.dll:0x788520)
template NetMessageHandle_t CNetMessagePB<-1, TraceRayServerToolEvent, 11, 1, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x77f8b0, client.dll:0x798d30)
template NetMessageHandle_t CNetMessagePB<-1, ToolTraceRayResult, 11, 1, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x77f940, client.dll:0x798dc0)
template NetMessageHandle_t CNetMessagePB<-1, SpawnEntityToolEvent, 11, 1, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x77f9d0, client.dll:0x798e50)
template NetMessageHandle_t CNetMessagePB<-1, SpawnEntityToolEventResult, 11, 1, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x77fa60, client.dll:0x798ee0)
template NetMessageHandle_t CNetMessagePB<-1, ToolEvent_GetEntityInfo, 11, 1, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x77faf0, client.dll:0x798f70)
template NetMessageHandle_t CNetMessagePB<-1, ToolEvent_GetEntityInfoResult, 11, 1, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x77fb80, client.dll:0x799000)
template NetMessageHandle_t CNetMessagePB<-1, ToolEvent_GetEntityInputs, 11, 1, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x77fc10, client.dll:0x799090)
template NetMessageHandle_t CNetMessagePB<-1, ToolEvent_GetEntityInputsResult, 11, 1, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x77fca0, client.dll:0x799120)
template NetMessageHandle_t CNetMessagePB<-1, ToolEvent_SFMToolActiveStateChanged, 11, 1, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x77fd30, client.dll:0x7991b0)
template NetMessageHandle_t CNetMessagePB<145, CUserMsg_ParticleManager, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x781120, client.dll:0x724d00)
template NetMessageHandle_t CNetMessagePB<104, CUserMessageCurrentTimescale, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7210, client.dll:0x799240)
template NetMessageHandle_t CNetMessagePB<105, CUserMessageDesiredTimescale, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a72a0, client.dll:0x7992d0)
template NetMessageHandle_t CNetMessagePB<109, CUserMessageHintText, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7330, client.dll:0x799360)
template NetMessageHandle_t CNetMessagePB<114, CUserMessageRequestState, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a73c0, client.dll:0x7993f0)
template NetMessageHandle_t CNetMessagePB<128, CUserMessageVoiceMask, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7450, client.dll:0x799480)
template NetMessageHandle_t CNetMessagePB<112, CUserMessageKeyHintText, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a74e0, client.dll:0x799510)
template NetMessageHandle_t CNetMessagePB<131, CUserMessageItemPickup, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7570, client.dll:0x7995a0)
template NetMessageHandle_t CNetMessagePB<132, CUserMessageAmmoDenied, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7600, client.dll:0x799630)
template NetMessageHandle_t CNetMessagePB<133, CUserMessageCrosshairAngle, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7690, client.dll:0x7996c0)
template NetMessageHandle_t CNetMessagePB<127, CUserMessageVGUIMenu, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7720, client.dll:0x799750)
template NetMessageHandle_t CNetMessagePB<117, CUserMessageSayText, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a77b0, client.dll:0x7997e0)
template NetMessageHandle_t CNetMessagePB<113, CUserMessageColoredText, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7840, client.dll:0x799870)
template NetMessageHandle_t CNetMessagePB<119, CUserMessageSayTextChannel, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a78d0, client.dll:0x799900)
template NetMessageHandle_t CNetMessagePB<120, CUserMessageShake, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7960, client.dll:0x799990)
template NetMessageHandle_t CNetMessagePB<121, CUserMessageShakeDir, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a79f0, client.dll:0x799a20)
template NetMessageHandle_t CNetMessagePB<106, CUserMessageFade, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7a80, client.dll:0x799ab0)
template NetMessageHandle_t CNetMessagePB<124, CUserMessageTextMsg, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7b10, client.dll:0x799b40)
template NetMessageHandle_t CNetMessagePB<101, CUserMessageAchievementEvent, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7ba0, client.dll:0x799bd0)
template NetMessageHandle_t CNetMessagePB<116, CUserMessageRumble, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7c30, client.dll:0x799c60)
template NetMessageHandle_t CNetMessagePB<125, CUserMessageScreenTilt, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7cc0, client.dll:0x799cf0)
template NetMessageHandle_t CNetMessagePB<134, CUserMessageShowMenu, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7d50, client.dll:0x799d80)
template NetMessageHandle_t CNetMessagePB<129, CUserMessageVoiceSubtitle, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7de0, client.dll:0x799e10)
template NetMessageHandle_t CNetMessagePB<130, CUserMessageSendAudio, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7e70, client.dll:0x799ea0)
template NetMessageHandle_t CNetMessagePB<102, CUserMessageCloseCaption, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7f00, client.dll:0x799f30)
template NetMessageHandle_t CNetMessagePB<103, CUserMessageCloseCaptionDirect, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a7f90, client.dll:0x799fc0)
template NetMessageHandle_t CNetMessagePB<142, CUserMessageCloseCaptionPlaceholder, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a8020, client.dll:0x79a050)
template NetMessageHandle_t CNetMessagePB<143, CUserMessageCameraTransition, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a80b0, client.dll:0x79a0e0)
template NetMessageHandle_t CNetMessagePB<144, CUserMessageAudioParameter, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a8140, client.dll:0x79a170)
template NetMessageHandle_t CNetMessagePB<110, CUserMessageHudMsg, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a81d0, client.dll:0x79a200)
template NetMessageHandle_t CNetMessagePB<111, CUserMessageHudText, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a8260, client.dll:0x79a290)
template NetMessageHandle_t CNetMessagePB<115, CUserMessageResetHUD, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a82f0, client.dll:0x79a320)
template NetMessageHandle_t CNetMessagePB<107, CUserMessageGameTitle, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a8380, client.dll:0x79a3b0)
template NetMessageHandle_t CNetMessagePB<126, CUserMessageTrain, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a8410, client.dll:0x79a440)
template NetMessageHandle_t CNetMessagePB<135, CUserMessageCreditsMsg, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a84a0, client.dll:0x79a4d0)
template NetMessageHandle_t CNetMessagePB<137, CEntityMessageScreenOverlay, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a8530, client.dll:0x79a560)
template NetMessageHandle_t CNetMessagePB<138, CEntityMessageRemoveAllDecals, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a85c0, client.dll:0x79a5f0)
template NetMessageHandle_t CNetMessagePB<139, CEntityMessagePropagateForce, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a8650, client.dll:0x79a680)
template NetMessageHandle_t CNetMessagePB<140, CEntityMessageDoSpark, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a86e0, client.dll:0x79a710)
template NetMessageHandle_t CNetMessagePB<141, CEntityMessageFixAngle, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a8770, client.dll:0x79a7a0)
template NetMessageHandle_t CNetMessagePB<146, CUserMsg_HudError, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a8800, client.dll:0x79a830)
template NetMessageHandle_t CNetMessagePB<150, CUserMessageHapticsManagerPulse, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a8890, client.dll:0x79a8c0)
template NetMessageHandle_t CNetMessagePB<151, CUserMessageHapticsManagerEffect, 13, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x7a8920, client.dll:0x79a950)
template NetMessageHandle_t CNetMessagePB<62, CSVCMsg_HLTVStatus, 0, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x8682e0, client.dll:0x869c90)
template NetMessageHandle_t CNetMessagePB<285, CClientMsg_RotateAnchor, 14, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x9091b0, client.dll:0x885a80)
template NetMessageHandle_t CNetMessagePB<419, CMsgTEExplosion, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0x98e370, client.dll:0x8d8150)
template NetMessageHandle_t CNetMessagePB<401, CMsgTEArmorRicochet, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa64e40, client.dll:0x8cd710)
template NetMessageHandle_t CNetMessagePB<402, CMsgTEBeamEntPoint, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa64ed0, client.dll:0x8cd7a0)
template NetMessageHandle_t CNetMessagePB<403, CMsgTEBeamEnts, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa64f60, client.dll:0x8cd830)
template NetMessageHandle_t CNetMessagePB<404, CMsgTEBeamPoints, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa64ff0, client.dll:0x8cd8c0)
template NetMessageHandle_t CNetMessagePB<405, CMsgTEBeamRing, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa65080, client.dll:0x8cd950)
template NetMessageHandle_t CNetMessagePB<418, CMsgTEBloodStream, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa65110, client.dll:0x8cd9e0)
template NetMessageHandle_t CNetMessagePB<407, CMsgTEBSPDecal, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa651a0, client.dll:0x8cda70)
template NetMessageHandle_t CNetMessagePB<408, CMsgTEBubbles, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa65230, client.dll:0x8cdb00)
template NetMessageHandle_t CNetMessagePB<409, CMsgTEBubbleTrail, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa652c0, client.dll:0x8cdb90)
template NetMessageHandle_t CNetMessagePB<410, CMsgTEDecal, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa65350, client.dll:0x8cdc20)
template NetMessageHandle_t CNetMessagePB<400, CMsgTEEffectDispatch, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa653e0, client.dll:0x8d8030)
template NetMessageHandle_t CNetMessagePB<412, CMsgTEEnergySplash, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa65470, client.dll:0x8d80c0)
template NetMessageHandle_t CNetMessagePB<413, CMsgTEFizz, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa65500, client.dll:0x8d81e0)
template NetMessageHandle_t CNetMessagePB<420, CMsgTEDust, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa65590, client.dll:0x8d8270)
template NetMessageHandle_t CNetMessagePB<414, CMsgTEShatterSurface, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa65620, client.dll:0x8d8300)
template NetMessageHandle_t CNetMessagePB<415, CMsgTEGlowSprite, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa656b0, client.dll:0x8d8390)
template NetMessageHandle_t CNetMessagePB<416, CMsgTEImpact, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa6a310, client.dll:0x8d8420)
template NetMessageHandle_t CNetMessagePB<421, CMsgTELargeFunnel, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa6a3a0, client.dll:0x8d84b0)
template NetMessageHandle_t CNetMessagePB<417, CMsgTEMuzzleFlash, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa6a430, client.dll:0x8d8540)
template NetMessageHandle_t CNetMessagePB<423, CMsgTEPhysicsProp, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa6a4c0, client.dll:0x8d85d0)
template NetMessageHandle_t CNetMessagePB<424, CMsgTEPlayerDecal, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa6a550, client.dll:0x8d8660)
template NetMessageHandle_t CNetMessagePB<425, CMsgTEProjectedDecal, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa6a5e0, client.dll:0x8d86f0)
template NetMessageHandle_t CNetMessagePB<426, CMsgTESmoke, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa6a670, client.dll:0x8d8780)
template NetMessageHandle_t CNetMessagePB<422, CMsgTESparks, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa6a700, client.dll:0x8d8810)
template NetMessageHandle_t CNetMessagePB<411, CMsgTEWorldDecal, 5, 0, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (server.dll:0xa6a790, client.dll:0x8d88a0)
template NetMessageHandle_t CNetMessagePB<256, CP2P_TextMessage, 0, 1, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (client.dll:0x815a60)
template NetMessageHandle_t CNetMessagePB<257, CP2P_Voice, 6, 2, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (client.dll:0x815af0)
template NetMessageHandle_t CNetMessagePB<258, CP2P_Ping, 0, 1, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (client.dll:0x815b80)
template NetMessageHandle_t CNetMessagePB<22, CCLCMsg_VoiceData, 6, 0, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (client.dll:0x815c10)
template NetMessageHandle_t CNetMessagePB<47, CSVCMsg_VoiceData, 6, 0, 0>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (client.dll:0x815ca0)
template NetMessageHandle_t CNetMessagePB<201, CMsgPlaceDecalEvent, 12, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (client.dll:0x852b00)
template NetMessageHandle_t CNetMessagePB<202, CMsgClearWorldDecalsEvent, 12, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (client.dll:0x854b40)
template NetMessageHandle_t CNetMessagePB<203, CMsgClearEntityDecalsEvent, 12, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (client.dll:0x854bd0)
template NetMessageHandle_t CNetMessagePB<204, CMsgClearDecalsForSkeletonInstanceEvent, 12, 1, 1>::CProtobufBinding::GetNetMessageHandle(); // src: RTTI (client.dll:0x854c60)
