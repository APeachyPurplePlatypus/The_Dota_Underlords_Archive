// src: RTTI (CNetMessagePB<ID, T, G, R, U>::CProtobufBinding vtables of client.dll); disasm client.dll:0xc70840 (105 B).
// Atexit destructors (??__F) of CNetMessagePB<...>::CProtobufBinding::s_strName, the std::string that
// GetName() fills with "<type name> [<id>]" on first use. Each destructor's relocations point at its static;
// the GetName instantiation that reads the same address names the message (108 statics in client.dll;
// the server.dll statics are in work/src/server.dll/). Instantiations are listed in destructor address order.
// guess: member name s_strName (see work/include/source2/protobuf_binding.h).
// Recipe: area protobuf_gen (14.29.30037, --profile valve, /Ob3). Generator: work/cal/i11/gen_pbname.py.

#include "../../include/source2/protobuf_binding.h"

template <class T> class CBaseCmdKeyValues;
class CCLCMsg_VoiceData;
class CClientMsg_ClientUIEvent;
class CClientMsg_CustomGameEvent;
class CClientMsg_CustomGameEventBounce;
class CClientMsg_RotateAnchor;
class CEntityMessageDoSpark;
class CEntityMessageFixAngle;
class CEntityMessagePropagateForce;
class CEntityMessageRemoveAllDecals;
class CEntityMessageScreenOverlay;
class CMsgClearDecalsForSkeletonInstanceEvent;
class CMsgClearEntityDecalsEvent;
class CMsgClearWorldDecalsEvent;
class CMsgPlaceDecalEvent;
class CMsgSosSetLibraryStackFields;
class CMsgSosSetSoundEventParams;
class CMsgSosStartSoundEvent;
class CMsgSosStopSoundEvent;
class CMsgSosStopSoundEventHash;
class CMsgSource1LegacyGameEvent;
class CMsgSource1LegacyGameEventList;
class CMsgSource1LegacyListenEvents;
class CMsgTEArmorRicochet;
class CMsgTEBSPDecal;
class CMsgTEBeamEntPoint;
class CMsgTEBeamEnts;
class CMsgTEBeamPoints;
class CMsgTEBeamRing;
class CMsgTEBloodStream;
class CMsgTEBubbleTrail;
class CMsgTEBubbles;
class CMsgTEDecal;
class CMsgTEDust;
class CMsgTEEffectDispatch;
class CMsgTEEnergySplash;
class CMsgTEExplosion;
class CMsgTEFizz;
class CMsgTEGlowSprite;
class CMsgTEImpact;
class CMsgTELargeFunnel;
class CMsgTEMuzzleFlash;
class CMsgTEPhysicsProp;
class CMsgTEPlayerDecal;
class CMsgTEProjectedDecal;
class CMsgTEShatterSurface;
class CMsgTESmoke;
class CMsgTESparks;
class CMsgTEWorldDecal;
class CP2P_Ping;
class CP2P_TextMessage;
class CP2P_Voice;
class CSVCMsg_HLTVStatus;
class CSVCMsg_VoiceData;
class CUserMessageAchievementEvent;
class CUserMessageAmmoDenied;
class CUserMessageAudioParameter;
class CUserMessageCameraTransition;
class CUserMessageCloseCaption;
class CUserMessageCloseCaptionDirect;
class CUserMessageCloseCaptionPlaceholder;
class CUserMessageColoredText;
class CUserMessageCreditsMsg;
class CUserMessageCrosshairAngle;
class CUserMessageCurrentTimescale;
class CUserMessageDesiredTimescale;
class CUserMessageFade;
class CUserMessageGameTitle;
class CUserMessageHapticsManagerEffect;
class CUserMessageHapticsManagerPulse;
class CUserMessageHintText;
class CUserMessageHudMsg;
class CUserMessageHudText;
class CUserMessageItemPickup;
class CUserMessageKeyHintText;
class CUserMessageRequestState;
class CUserMessageResetHUD;
class CUserMessageRumble;
class CUserMessageSayText;
class CUserMessageSayText2;
class CUserMessageSayTextChannel;
class CUserMessageScreenTilt;
class CUserMessageSendAudio;
class CUserMessageShake;
class CUserMessageShakeDir;
class CUserMessageShowMenu;
class CUserMessageTextMsg;
class CUserMessageTrain;
class CUserMessageVGUIMenu;
class CUserMessageVoiceMask;
class CUserMessageVoiceSubtitle;
class CUserMsg_CustomGameEvent;
class CUserMsg_HudError;
class CUserMsg_ParticleManager;
class ChangeMapToolEvent;
class DestroyAllEntitiesToolEvent;
class DestroyEntityToolEvent;
class RestartMapToolEvent;
class SpawnEntityToolEvent;
class SpawnEntityToolEventResult;
class ToolEvent_FireEntityInput;
class ToolEvent_GetEntityInfo;
class ToolEvent_GetEntityInfoResult;
class ToolEvent_GetEntityInputs;
class ToolEvent_GetEntityInputsResult;
class ToolEvent_SFMRecordingStateChanged;
class ToolEvent_SFMToolActiveStateChanged;
class ToolTraceRayResult;
class TraceRayServerToolEvent;

template std::string CNetMessagePB<282, CClientMsg_ClientUIEvent, 14, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x08a5a0 reads 0x10a8518; atexit dtor 0xc70840)
template std::string CNetMessagePB<-1, ToolEvent_SFMRecordingStateChanged, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x2f0c90 reads 0x10abf80; atexit dtor 0xc73fe0)
template std::string CNetMessagePB<211, CMsgSosSetLibraryStackFields, 4, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x2f0650 reads 0x10abf60; atexit dtor 0xc74050)
template std::string CNetMessagePB<210, CMsgSosSetSoundEventParams, 4, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x2f0090 reads 0x10abf40; atexit dtor 0xc740c0)
template std::string CNetMessagePB<212, CMsgSosStopSoundEventHash, 4, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x2efa40 reads 0x10abf20; atexit dtor 0xc74130)
template std::string CNetMessagePB<209, CMsgSosStopSoundEvent, 4, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x2ef470 reads 0x10abf00; atexit dtor 0xc741a0)
template std::string CNetMessagePB<208, CMsgSosStartSoundEvent, 4, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x2eee20 reads 0x10abee0; atexit dtor 0xc74210)
template std::string CNetMessagePB<-1, ToolEvent_FireEntityInput, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x787e60 reads 0x10ac160; atexit dtor 0xc74280)
template std::string CNetMessagePB<-1, ToolEvent_GetEntityInputsResult, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78b780 reads 0x10ac140; atexit dtor 0xc742f0)
template std::string CNetMessagePB<-1, ToolEvent_GetEntityInputs, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78b190 reads 0x10ac120; atexit dtor 0xc74360)
template std::string CNetMessagePB<-1, ToolEvent_GetEntityInfoResult, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78ad00 reads 0x10ac100; atexit dtor 0xc743d0)
template std::string CNetMessagePB<-1, ToolEvent_GetEntityInfo, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78a8b0 reads 0x10ac0e0; atexit dtor 0xc74440)
template std::string CNetMessagePB<-1, RestartMapToolEvent, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x787910 reads 0x10ac0c0; atexit dtor 0xc744b0)
template std::string CNetMessagePB<-1, DestroyEntityToolEvent, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x786fe0 reads 0x10ac0a0; atexit dtor 0xc74520)
template std::string CNetMessagePB<-1, SpawnEntityToolEventResult, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78a380 reads 0x10ac080; atexit dtor 0xc74590)
template std::string CNetMessagePB<-1, SpawnEntityToolEvent, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x789e90 reads 0x10ac060; atexit dtor 0xc74600)
template std::string CNetMessagePB<-1, ToolTraceRayResult, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x7898c0 reads 0x10ac040; atexit dtor 0xc74670)
template std::string CNetMessagePB<-1, TraceRayServerToolEvent, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x789470 reads 0x10ac020; atexit dtor 0xc746e0)
template std::string CNetMessagePB<-1, ChangeMapToolEvent, 11, 1, 0>::CProtobufBinding::s_strName;
    // guess: ChangeMapToolEvent binding (static 0x10ac000, atexit dtor 0xc74750; no GetName or vtable survives; slot = first message of gametoolevents.proto, args of the TU's tool-event bindings)
template std::string CNetMessagePB<281, CBaseCmdKeyValues<CClientMsg_CustomGameEventBounce>, 14, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x2f5630 reads 0x10abfe0; atexit dtor 0xc747c0)
template std::string CNetMessagePB<280, CBaseCmdKeyValues<CClientMsg_CustomGameEvent>, 14, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x2f5070 reads 0x10abfc0; atexit dtor 0xc74830)
template std::string CNetMessagePB<148, CBaseCmdKeyValues<CUserMsg_CustomGameEvent>, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x2f4b60 reads 0x10abfa0; atexit dtor 0xc748a0)
template std::string CNetMessagePB<145, CUserMsg_ParticleManager, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x723db0 reads 0x10b3280; atexit dtor 0xc78f10)
template std::string CNetMessagePB<207, CMsgSource1LegacyGameEvent, 5, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x72e8a0 reads 0x10b3300; atexit dtor 0xc78f80)
template std::string CNetMessagePB<206, CMsgSource1LegacyListenEvents, 10, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x72e330 reads 0x10b32e0; atexit dtor 0xc78ff0)
template std::string CNetMessagePB<205, CMsgSource1LegacyGameEventList, 10, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x72dcf0 reads 0x10b32c0; atexit dtor 0xc79060)
template std::string CNetMessagePB<118, CUserMessageSayText2, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x72d720 reads 0x10b32a0; atexit dtor 0xc790d0)
template std::string CNetMessagePB<-1, DestroyAllEntitiesToolEvent, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x7874b0 reads 0x10b4b40; atexit dtor 0xc7aa40)
template std::string CNetMessagePB<151, CUserMessageHapticsManagerEffect, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x798970 reads 0x10b50a0; atexit dtor 0xc7aab0)
template std::string CNetMessagePB<150, CUserMessageHapticsManagerPulse, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x798510 reads 0x10b5080; atexit dtor 0xc7ab20)
template std::string CNetMessagePB<146, CUserMsg_HudError, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x7980b0 reads 0x10b5060; atexit dtor 0xc7ab90)
template std::string CNetMessagePB<141, CEntityMessageFixAngle, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x797c10 reads 0x10b5040; atexit dtor 0xc7ac00)
template std::string CNetMessagePB<140, CEntityMessageDoSpark, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x797700 reads 0x10b5020; atexit dtor 0xc7ac70)
template std::string CNetMessagePB<139, CEntityMessagePropagateForce, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x7971f0 reads 0x10b5000; atexit dtor 0xc7ace0)
template std::string CNetMessagePB<138, CEntityMessageRemoveAllDecals, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x796d00 reads 0x10b4fe0; atexit dtor 0xc7ad50)
template std::string CNetMessagePB<137, CEntityMessageScreenOverlay, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x7968e0 reads 0x10b4fc0; atexit dtor 0xc7adc0)
template std::string CNetMessagePB<135, CUserMessageCreditsMsg, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x796360 reads 0x10b4fa0; atexit dtor 0xc7ae30)
template std::string CNetMessagePB<126, CUserMessageTrain, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x795e30 reads 0x10b4f80; atexit dtor 0xc7aea0)
template std::string CNetMessagePB<107, CUserMessageGameTitle, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x7959d0 reads 0x10b4f60; atexit dtor 0xc7af10)
template std::string CNetMessagePB<115, CUserMessageResetHUD, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x795580 reads 0x10b4f40; atexit dtor 0xc7af80)
template std::string CNetMessagePB<111, CUserMessageHudText, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x7950b0 reads 0x10b4f20; atexit dtor 0xc7aff0)
template std::string CNetMessagePB<110, CUserMessageHudMsg, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x794bb0 reads 0x10b4f00; atexit dtor 0xc7b060)
template std::string CNetMessagePB<144, CUserMessageAudioParameter, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x794680 reads 0x10b4ee0; atexit dtor 0xc7b0d0)
template std::string CNetMessagePB<143, CUserMessageCameraTransition, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x794200 reads 0x10b4ec0; atexit dtor 0xc7b140)
template std::string CNetMessagePB<142, CUserMessageCloseCaptionPlaceholder, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x793cc0 reads 0x10b4ea0; atexit dtor 0xc7b1b0)
template std::string CNetMessagePB<103, CUserMessageCloseCaptionDirect, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x7937b0 reads 0x10b4e80; atexit dtor 0xc7b220)
template std::string CNetMessagePB<102, CUserMessageCloseCaption, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x793350 reads 0x10b4e60; atexit dtor 0xc7b290)
template std::string CNetMessagePB<130, CUserMessageSendAudio, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x792da0 reads 0x10b4e40; atexit dtor 0xc7b300)
template std::string CNetMessagePB<129, CUserMessageVoiceSubtitle, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x792920 reads 0x10b4e20; atexit dtor 0xc7b370)
template std::string CNetMessagePB<134, CUserMessageShowMenu, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x792430 reads 0x10b4e00; atexit dtor 0xc7b3e0)
template std::string CNetMessagePB<125, CUserMessageScreenTilt, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x791f00 reads 0x10b4de0; atexit dtor 0xc7b450)
template std::string CNetMessagePB<116, CUserMessageRumble, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x791960 reads 0x10b4dc0; atexit dtor 0xc7b4c0)
template std::string CNetMessagePB<101, CUserMessageAchievementEvent, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x791430 reads 0x10b4da0; atexit dtor 0xc7b530)
template std::string CNetMessagePB<124, CUserMessageTextMsg, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x791000 reads 0x10b4d80; atexit dtor 0xc7b5a0)
template std::string CNetMessagePB<106, CUserMessageFade, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x790b20 reads 0x10b4d60; atexit dtor 0xc7b610)
template std::string CNetMessagePB<121, CUserMessageShakeDir, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x790690 reads 0x10b4d40; atexit dtor 0xc7b680)
template std::string CNetMessagePB<120, CUserMessageShake, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x7901c0 reads 0x10b4d20; atexit dtor 0xc7b6f0)
template std::string CNetMessagePB<119, CUserMessageSayTextChannel, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78fce0 reads 0x10b4d00; atexit dtor 0xc7b760)
template std::string CNetMessagePB<113, CUserMessageColoredText, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78f7c0 reads 0x10b4ce0; atexit dtor 0xc7b7d0)
template std::string CNetMessagePB<117, CUserMessageSayText, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78f220 reads 0x10b4cc0; atexit dtor 0xc7b840)
template std::string CNetMessagePB<127, CUserMessageVGUIMenu, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78edb0 reads 0x10b4ca0; atexit dtor 0xc7b8b0)
template std::string CNetMessagePB<133, CUserMessageCrosshairAngle, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78e860 reads 0x10b4c80; atexit dtor 0xc7b920)
template std::string CNetMessagePB<132, CUserMessageAmmoDenied, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78e2f0 reads 0x10b4c60; atexit dtor 0xc7b990)
template std::string CNetMessagePB<131, CUserMessageItemPickup, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78de10 reads 0x10b4c40; atexit dtor 0xc7ba00)
template std::string CNetMessagePB<112, CUserMessageKeyHintText, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78d9d0 reads 0x10b4c20; atexit dtor 0xc7ba70)
template std::string CNetMessagePB<128, CUserMessageVoiceMask, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78d4b0 reads 0x10b4c00; atexit dtor 0xc7bae0)
template std::string CNetMessagePB<114, CUserMessageRequestState, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78d050 reads 0x10b4be0; atexit dtor 0xc7bb50)
template std::string CNetMessagePB<109, CUserMessageHintText, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78cb80 reads 0x10b4bc0; atexit dtor 0xc7bbc0)
template std::string CNetMessagePB<105, CUserMessageDesiredTimescale, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78c610 reads 0x10b4ba0; atexit dtor 0xc7bc30)
template std::string CNetMessagePB<104, CUserMessageCurrentTimescale, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78c0e0 reads 0x10b4b80; atexit dtor 0xc7bca0)
template std::string CNetMessagePB<-1, ToolEvent_SFMToolActiveStateChanged, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x78bbc0 reads 0x10b4b60; atexit dtor 0xc7bd10)
template std::string CNetMessagePB<47, CSVCMsg_VoiceData, 6, 0, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x815690 reads 0x10b9be0; atexit dtor 0xc7d870)
template std::string CNetMessagePB<22, CCLCMsg_VoiceData, 6, 0, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x815080 reads 0x10b9bc0; atexit dtor 0xc7d8e0)
template std::string CNetMessagePB<258, CP2P_Ping, 0, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8148b0 reads 0x10b9ba0; atexit dtor 0xc7d950)
template std::string CNetMessagePB<257, CP2P_Voice, 6, 2, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x814370 reads 0x10b9b80; atexit dtor 0xc7d9c0)
template std::string CNetMessagePB<256, CP2P_TextMessage, 0, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x813d10 reads 0x10b9b60; atexit dtor 0xc7da30)
template std::string CNetMessagePB<201, CMsgPlaceDecalEvent, 12, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8526e0 reads 0x10be0e0; atexit dtor 0xc7fcc0)
template std::string CNetMessagePB<204, CMsgClearDecalsForSkeletonInstanceEvent, 12, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8544e0 reads 0x10be140; atexit dtor 0xc7fd30)
template std::string CNetMessagePB<203, CMsgClearEntityDecalsEvent, 12, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x854080 reads 0x10be120; atexit dtor 0xc7fda0)
template std::string CNetMessagePB<202, CMsgClearWorldDecalsEvent, 12, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x853c20 reads 0x10be100; atexit dtor 0xc7fe10)
template std::string CNetMessagePB<62, CSVCMsg_HLTVStatus, 0, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x869840 reads 0x10bec20; atexit dtor 0xc80860)
template std::string CNetMessagePB<285, CClientMsg_RotateAnchor, 14, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8856b0 reads 0x10bf280; atexit dtor 0xc80f50)
template std::string CNetMessagePB<410, CMsgTEDecal, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8cd320 reads 0x10c8890; atexit dtor 0xc83bc0)
template std::string CNetMessagePB<409, CMsgTEBubbleTrail, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8ccef0 reads 0x10c8870; atexit dtor 0xc83c30)
template std::string CNetMessagePB<408, CMsgTEBubbles, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8ccac0 reads 0x10c8850; atexit dtor 0xc83ca0)
template std::string CNetMessagePB<407, CMsgTEBSPDecal, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8cc660 reads 0x10c8830; atexit dtor 0xc83d10)
template std::string CNetMessagePB<418, CMsgTEBloodStream, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8cc1e0 reads 0x10c8810; atexit dtor 0xc83d80)
template std::string CNetMessagePB<405, CMsgTEBeamRing, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8cbdb0 reads 0x10c87f0; atexit dtor 0xc83df0)
template std::string CNetMessagePB<404, CMsgTEBeamPoints, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8cb850 reads 0x10c87d0; atexit dtor 0xc83e60)
template std::string CNetMessagePB<403, CMsgTEBeamEnts, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8cb3f0 reads 0x10c87b0; atexit dtor 0xc83ed0)
template std::string CNetMessagePB<402, CMsgTEBeamEntPoint, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8cadd0 reads 0x10c8790; atexit dtor 0xc83f40)
template std::string CNetMessagePB<401, CMsgTEArmorRicochet, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8ca960 reads 0x10c8770; atexit dtor 0xc83fb0)
template std::string CNetMessagePB<411, CMsgTEWorldDecal, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8d7c40 reads 0x10c9598; atexit dtor 0xc84b50)
template std::string CNetMessagePB<422, CMsgTESparks, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8d7800 reads 0x10c9578; atexit dtor 0xc84bc0)
template std::string CNetMessagePB<426, CMsgTESmoke, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8d73e0 reads 0x10c9558; atexit dtor 0xc84c30)
template std::string CNetMessagePB<425, CMsgTEProjectedDecal, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8d6ea0 reads 0x10c9538; atexit dtor 0xc84ca0)
template std::string CNetMessagePB<424, CMsgTEPlayerDecal, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8d6a80 reads 0x10c9518; atexit dtor 0xc84d10)
template std::string CNetMessagePB<423, CMsgTEPhysicsProp, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8d6490 reads 0x10c94f8; atexit dtor 0xc84d80)
template std::string CNetMessagePB<417, CMsgTEMuzzleFlash, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8d6010 reads 0x10c94d8; atexit dtor 0xc84df0)
template std::string CNetMessagePB<421, CMsgTELargeFunnel, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8d5be0 reads 0x10c94b8; atexit dtor 0xc84e60)
template std::string CNetMessagePB<416, CMsgTEImpact, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8d5620 reads 0x10c9498; atexit dtor 0xc84ed0)
template std::string CNetMessagePB<415, CMsgTEGlowSprite, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8d5130 reads 0x10c9478; atexit dtor 0xc84f40)
template std::string CNetMessagePB<414, CMsgTEShatterSurface, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8d4b20 reads 0x10c9458; atexit dtor 0xc84fb0)
template std::string CNetMessagePB<420, CMsgTEDust, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8d46a0 reads 0x10c9438; atexit dtor 0xc85020)
template std::string CNetMessagePB<413, CMsgTEFizz, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8d42a0 reads 0x10c9418; atexit dtor 0xc85090)
template std::string CNetMessagePB<419, CMsgTEExplosion, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8d3e60 reads 0x10c93f8; atexit dtor 0xc85100)
template std::string CNetMessagePB<412, CMsgTEEnergySplash, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8d39e0 reads 0x10c93d8; atexit dtor 0xc85170)
template std::string CNetMessagePB<400, CMsgTEEffectDispatch, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName client.dll:0x8d34e0 reads 0x10c93b8; atexit dtor 0xc851e0)
