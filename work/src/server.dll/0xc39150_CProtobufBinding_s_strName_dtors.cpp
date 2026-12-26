// src: RTTI (CNetMessagePB<ID, T, G, R, U>::CProtobufBinding vtables of server.dll); disasm server.dll:0xc39150 (105 B).
// Atexit destructors (??__F) of CNetMessagePB<...>::CProtobufBinding::s_strName, the std::string that
// GetName() fills with "<type name> [<id>]" on first use. Each destructor's relocations point at its static;
// the GetName instantiation that reads the same address names the message (99 statics in server.dll;
// the client.dll statics are in work/src/client.dll/). Instantiations are listed in destructor address order.
// guess: member name s_strName (see work/include/source2/protobuf_binding.h).
// Recipe: area protobuf_gen (14.29.30037, --profile valve, /Ob3). Generator: work/cal/i11/gen_pbname.py.

#include "../../include/source2/protobuf_binding.h"

template <class T> class CBaseCmdKeyValues;
class CClientMsg_ClientUIEvent;
class CClientMsg_CustomGameEvent;
class CClientMsg_CustomGameEventBounce;
class CClientMsg_RotateAnchor;
class CEntityMessageDoSpark;
class CEntityMessageFixAngle;
class CEntityMessagePropagateForce;
class CEntityMessageRemoveAllDecals;
class CEntityMessageScreenOverlay;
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
class CSVCMsg_HLTVStatus;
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
    // src: RTTI (GetName server.dll:0x0a1660 reads 0x11ee6d0; atexit dtor 0xc39150)
template std::string CNetMessagePB<-1, ToolEvent_SFMRecordingStateChanged, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x41ce00 reads 0x11f4520; atexit dtor 0xc3e250)
template std::string CNetMessagePB<211, CMsgSosSetLibraryStackFields, 4, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x41c7c0 reads 0x11f4500; atexit dtor 0xc3e2c0)
template std::string CNetMessagePB<210, CMsgSosSetSoundEventParams, 4, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x41c2c0 reads 0x11f44e0; atexit dtor 0xc3e330)
template std::string CNetMessagePB<212, CMsgSosStopSoundEventHash, 4, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x41bd30 reads 0x11f44c0; atexit dtor 0xc3e3a0)
template std::string CNetMessagePB<209, CMsgSosStopSoundEvent, 4, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x41b810 reads 0x11f44a0; atexit dtor 0xc3e410)
template std::string CNetMessagePB<208, CMsgSosStartSoundEvent, 4, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x41b270 reads 0x11f4480; atexit dtor 0xc3e480)
template std::string CNetMessagePB<281, CBaseCmdKeyValues<CClientMsg_CustomGameEventBounce>, 14, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x41ad90 reads 0x11f4460; atexit dtor 0xc3e4f0)
template std::string CNetMessagePB<280, CBaseCmdKeyValues<CClientMsg_CustomGameEvent>, 14, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x41a7d0 reads 0x11f4440; atexit dtor 0xc3e560)
template std::string CNetMessagePB<-1, ToolEvent_FireEntityInput, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7774c0 reads 0x11f46c0; atexit dtor 0xc3e5d0)
template std::string CNetMessagePB<-1, ToolEvent_GetEntityInputsResult, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x77df70 reads 0x11f46a0; atexit dtor 0xc3e640)
template std::string CNetMessagePB<-1, ToolEvent_GetEntityInputs, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x77d980 reads 0x11f4680; atexit dtor 0xc3e6b0)
template std::string CNetMessagePB<-1, ToolEvent_GetEntityInfoResult, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x77d4f0 reads 0x11f4660; atexit dtor 0xc3e720)
template std::string CNetMessagePB<-1, ToolEvent_GetEntityInfo, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x77d0a0 reads 0x11f4640; atexit dtor 0xc3e790)
template std::string CNetMessagePB<-1, RestartMapToolEvent, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x776f70 reads 0x11f4620; atexit dtor 0xc3e800)
template std::string CNetMessagePB<-1, DestroyEntityToolEvent, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x776640 reads 0x11f4600; atexit dtor 0xc3e870)
template std::string CNetMessagePB<-1, SpawnEntityToolEventResult, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x77cb70 reads 0x11f45e0; atexit dtor 0xc3e8e0)
template std::string CNetMessagePB<-1, SpawnEntityToolEvent, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x77c680 reads 0x11f45c0; atexit dtor 0xc3e950)
template std::string CNetMessagePB<-1, ToolTraceRayResult, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x77c0b0 reads 0x11f45a0; atexit dtor 0xc3e9c0)
template std::string CNetMessagePB<-1, TraceRayServerToolEvent, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x77bc60 reads 0x11f4580; atexit dtor 0xc3ea30)
template std::string CNetMessagePB<-1, ChangeMapToolEvent, 11, 1, 0>::CProtobufBinding::s_strName;
    // guess: ChangeMapToolEvent binding (static 0x11f4560, atexit dtor 0xc3eaa0; no GetName or vtable survives; slot = first message of gametoolevents.proto, args of the TU's tool-event bindings)
template std::string CNetMessagePB<148, CBaseCmdKeyValues<CUserMsg_CustomGameEvent>, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x41fc00 reads 0x11f4540; atexit dtor 0xc3eb10)
template std::string CNetMessagePB<-1, DestroyAllEntitiesToolEvent, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x776b10 reads 0x11f71a0; atexit dtor 0xc3ffd0)
template std::string CNetMessagePB<207, CMsgSource1LegacyGameEvent, 5, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x776200 reads 0x11f7180; atexit dtor 0xc40040)
template std::string CNetMessagePB<206, CMsgSource1LegacyListenEvents, 10, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x775c90 reads 0x11f7160; atexit dtor 0xc400b0)
template std::string CNetMessagePB<205, CMsgSource1LegacyGameEventList, 10, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x775650 reads 0x11f7140; atexit dtor 0xc40120)
template std::string CNetMessagePB<118, CUserMessageSayText2, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x775080 reads 0x11f7120; atexit dtor 0xc40190)
template std::string CNetMessagePB<-1, ToolEvent_SFMToolActiveStateChanged, 11, 1, 0>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x77e3f0 reads 0x11f71c0; atexit dtor 0xc40200)
template std::string CNetMessagePB<145, CUserMsg_ParticleManager, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x780810 reads 0x11f71e0; atexit dtor 0xc40270)
template std::string CNetMessagePB<151, CUserMessageHapticsManagerEffect, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a6e50 reads 0x11f80b8; atexit dtor 0xc40550)
template std::string CNetMessagePB<150, CUserMessageHapticsManagerPulse, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a69f0 reads 0x11f8098; atexit dtor 0xc405c0)
template std::string CNetMessagePB<146, CUserMsg_HudError, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a6590 reads 0x11f8078; atexit dtor 0xc40630)
template std::string CNetMessagePB<141, CEntityMessageFixAngle, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a60f0 reads 0x11f8058; atexit dtor 0xc406a0)
template std::string CNetMessagePB<140, CEntityMessageDoSpark, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a5be0 reads 0x11f8038; atexit dtor 0xc40710)
template std::string CNetMessagePB<139, CEntityMessagePropagateForce, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a56d0 reads 0x11f8018; atexit dtor 0xc40780)
template std::string CNetMessagePB<138, CEntityMessageRemoveAllDecals, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a51e0 reads 0x11f7ff8; atexit dtor 0xc407f0)
template std::string CNetMessagePB<137, CEntityMessageScreenOverlay, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a4cd0 reads 0x11f7fd8; atexit dtor 0xc40860)
template std::string CNetMessagePB<135, CUserMessageCreditsMsg, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a4750 reads 0x11f7fb8; atexit dtor 0xc408d0)
template std::string CNetMessagePB<126, CUserMessageTrain, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a4220 reads 0x11f7f98; atexit dtor 0xc40940)
template std::string CNetMessagePB<107, CUserMessageGameTitle, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a3dc0 reads 0x11f7f78; atexit dtor 0xc409b0)
template std::string CNetMessagePB<115, CUserMessageResetHUD, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a3970 reads 0x11f7f58; atexit dtor 0xc40a20)
template std::string CNetMessagePB<111, CUserMessageHudText, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a34a0 reads 0x11f7f38; atexit dtor 0xc40a90)
template std::string CNetMessagePB<110, CUserMessageHudMsg, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a2fa0 reads 0x11f7f18; atexit dtor 0xc40b00)
template std::string CNetMessagePB<144, CUserMessageAudioParameter, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a2a70 reads 0x11f7ef8; atexit dtor 0xc40b70)
template std::string CNetMessagePB<143, CUserMessageCameraTransition, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a25f0 reads 0x11f7ed8; atexit dtor 0xc40be0)
template std::string CNetMessagePB<142, CUserMessageCloseCaptionPlaceholder, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a1f90 reads 0x11f7eb8; atexit dtor 0xc40c50)
template std::string CNetMessagePB<103, CUserMessageCloseCaptionDirect, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a1a80 reads 0x11f7e98; atexit dtor 0xc40cc0)
template std::string CNetMessagePB<102, CUserMessageCloseCaption, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a1620 reads 0x11f7e78; atexit dtor 0xc40d30)
template std::string CNetMessagePB<130, CUserMessageSendAudio, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a1070 reads 0x11f7e58; atexit dtor 0xc40da0)
template std::string CNetMessagePB<129, CUserMessageVoiceSubtitle, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a0bf0 reads 0x11f7e38; atexit dtor 0xc40e10)
template std::string CNetMessagePB<134, CUserMessageShowMenu, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a0700 reads 0x11f7e18; atexit dtor 0xc40e80)
template std::string CNetMessagePB<125, CUserMessageScreenTilt, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x7a01d0 reads 0x11f7df8; atexit dtor 0xc40ef0)
template std::string CNetMessagePB<116, CUserMessageRumble, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79fc30 reads 0x11f7dd8; atexit dtor 0xc40f60)
template std::string CNetMessagePB<101, CUserMessageAchievementEvent, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79f700 reads 0x11f7db8; atexit dtor 0xc40fd0)
template std::string CNetMessagePB<124, CUserMessageTextMsg, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79f280 reads 0x11f7d98; atexit dtor 0xc41040)
template std::string CNetMessagePB<106, CUserMessageFade, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79eda0 reads 0x11f7d78; atexit dtor 0xc410b0)
template std::string CNetMessagePB<121, CUserMessageShakeDir, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79e910 reads 0x11f7d58; atexit dtor 0xc41120)
template std::string CNetMessagePB<120, CUserMessageShake, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79e440 reads 0x11f7d38; atexit dtor 0xc41190)
template std::string CNetMessagePB<119, CUserMessageSayTextChannel, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79df60 reads 0x11f7d18; atexit dtor 0xc41200)
template std::string CNetMessagePB<113, CUserMessageColoredText, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79da40 reads 0x11f7cf8; atexit dtor 0xc41270)
template std::string CNetMessagePB<117, CUserMessageSayText, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79d4a0 reads 0x11f7cd8; atexit dtor 0xc412e0)
template std::string CNetMessagePB<127, CUserMessageVGUIMenu, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79d030 reads 0x11f7cb8; atexit dtor 0xc41350)
template std::string CNetMessagePB<133, CUserMessageCrosshairAngle, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79cae0 reads 0x11f7c98; atexit dtor 0xc413c0)
template std::string CNetMessagePB<132, CUserMessageAmmoDenied, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79c570 reads 0x11f7c78; atexit dtor 0xc41430)
template std::string CNetMessagePB<131, CUserMessageItemPickup, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79c090 reads 0x11f7c58; atexit dtor 0xc414a0)
template std::string CNetMessagePB<112, CUserMessageKeyHintText, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79bc00 reads 0x11f7c38; atexit dtor 0xc41510)
template std::string CNetMessagePB<128, CUserMessageVoiceMask, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79b6e0 reads 0x11f7c18; atexit dtor 0xc41580)
template std::string CNetMessagePB<114, CUserMessageRequestState, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79b180 reads 0x11f7bf8; atexit dtor 0xc415f0)
template std::string CNetMessagePB<109, CUserMessageHintText, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79acb0 reads 0x11f7bd8; atexit dtor 0xc41660)
template std::string CNetMessagePB<105, CUserMessageDesiredTimescale, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79a740 reads 0x11f7bb8; atexit dtor 0xc416d0)
template std::string CNetMessagePB<104, CUserMessageCurrentTimescale, 13, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x79a210 reads 0x11f7b98; atexit dtor 0xc41740)
template std::string CNetMessagePB<62, CSVCMsg_HLTVStatus, 0, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x867e90 reads 0x11f8e88; atexit dtor 0xc436b0)
template std::string CNetMessagePB<285, CClientMsg_RotateAnchor, 14, 1, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x908de0 reads 0x11f9d10; atexit dtor 0xc44ba0)
template std::string CNetMessagePB<419, CMsgTEExplosion, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0x98dfe0 reads 0x11fa808; atexit dtor 0xc45cc0)
template std::string CNetMessagePB<415, CMsgTEGlowSprite, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa64a70 reads 0x11fbcb8; atexit dtor 0xc48890)
template std::string CNetMessagePB<414, CMsgTEShatterSurface, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa64460 reads 0x11fbc98; atexit dtor 0xc48900)
template std::string CNetMessagePB<420, CMsgTEDust, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa63fe0 reads 0x11fbc78; atexit dtor 0xc48970)
template std::string CNetMessagePB<413, CMsgTEFizz, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa63be0 reads 0x11fbc58; atexit dtor 0xc489e0)
template std::string CNetMessagePB<412, CMsgTEEnergySplash, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa63740 reads 0x11fbc38; atexit dtor 0xc48a50)
template std::string CNetMessagePB<400, CMsgTEEffectDispatch, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa63240 reads 0x11fbc18; atexit dtor 0xc48ac0)
template std::string CNetMessagePB<410, CMsgTEDecal, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa62d10 reads 0x11fbbf8; atexit dtor 0xc48b30)
template std::string CNetMessagePB<409, CMsgTEBubbleTrail, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa628e0 reads 0x11fbbd8; atexit dtor 0xc48ba0)
template std::string CNetMessagePB<408, CMsgTEBubbles, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa624b0 reads 0x11fbbb8; atexit dtor 0xc48c10)
template std::string CNetMessagePB<407, CMsgTEBSPDecal, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa62050 reads 0x11fbb98; atexit dtor 0xc48c80)
template std::string CNetMessagePB<418, CMsgTEBloodStream, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa61bd0 reads 0x11fbb78; atexit dtor 0xc48cf0)
template std::string CNetMessagePB<405, CMsgTEBeamRing, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa617a0 reads 0x11fbb58; atexit dtor 0xc48d60)
template std::string CNetMessagePB<404, CMsgTEBeamPoints, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa61240 reads 0x11fbb38; atexit dtor 0xc48dd0)
template std::string CNetMessagePB<403, CMsgTEBeamEnts, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa60de0 reads 0x11fbb18; atexit dtor 0xc48e40)
template std::string CNetMessagePB<402, CMsgTEBeamEntPoint, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa607c0 reads 0x11fbaf8; atexit dtor 0xc48eb0)
template std::string CNetMessagePB<401, CMsgTEArmorRicochet, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa60350 reads 0x11fbad8; atexit dtor 0xc48f20)
template std::string CNetMessagePB<411, CMsgTEWorldDecal, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa69f20 reads 0x11fc3f8; atexit dtor 0xc49690)
template std::string CNetMessagePB<422, CMsgTESparks, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa69ae0 reads 0x11fc3d8; atexit dtor 0xc49700)
template std::string CNetMessagePB<426, CMsgTESmoke, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa696c0 reads 0x11fc3b8; atexit dtor 0xc49770)
template std::string CNetMessagePB<425, CMsgTEProjectedDecal, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa69180 reads 0x11fc398; atexit dtor 0xc497e0)
template std::string CNetMessagePB<424, CMsgTEPlayerDecal, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa68d60 reads 0x11fc378; atexit dtor 0xc49850)
template std::string CNetMessagePB<423, CMsgTEPhysicsProp, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa68770 reads 0x11fc358; atexit dtor 0xc498c0)
template std::string CNetMessagePB<417, CMsgTEMuzzleFlash, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa682f0 reads 0x11fc338; atexit dtor 0xc49930)
template std::string CNetMessagePB<421, CMsgTELargeFunnel, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa67ec0 reads 0x11fc318; atexit dtor 0xc499a0)
template std::string CNetMessagePB<416, CMsgTEImpact, 5, 0, 1>::CProtobufBinding::s_strName;
    // src: RTTI (GetName server.dll:0xa67900 reads 0x11fc2f8; atexit dtor 0xc49a10)
