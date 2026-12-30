#pragma once
// src: build 552 libengine2.dylib CEngineClient (174 slots, RTTI verified)
//      ("Source2EngineToClient001") + live Windows call-site verification on
//      client.dll:0x118e828 (217 KB) and client.dll:0x111bea8 (25.4 KB).
//      IAppSystem base (slots 0..10), zero virtual destructor shift (Win slot == macOS slot).

#include <stdint.h>
#include "iapp_system.h"
#include "source2/entityindex.h"

class CEntityIndex; // entityindex.h
class CMsgPlayerInfo; // networkbasetypes.proto
class IWorldSession;  // client_loopmodegame.h
class IPrerequisite;  // client_loopmodegame.h

class IVEngineClient2 : public IAppSystem {
public:
    virtual bool IsPaused() const = 0;                                                                   // slot 11  (+0x58) // src: guess - client.dll:0x7b474d returns bool
    virtual float GetTimescale() const = 0;                                                              // slot 12  (+0x60) // src: guess - client.dll:0x2c3bbf
    virtual IWorldSession* LoadWorldSession(const char* pszName, IPrerequisite* pPrerequisite) = 0;      // slot 13  (+0x68) // guess: name; client.dll:0x73b8ba, "defaultSession"; the caller releases the result
    virtual void* QueryEngineClientState(void* a, void* b, void* c, void* d, void* e) = 0;               // slot 14  (+0x70) // src: guess - client.dll:0x2ce189
    virtual void EcSlot15() = 0;
    virtual void EcSlot16() = 0;
    virtual void EcSlot17() = 0;
    virtual void SetClientCommandBuffer(int nSplitSlot, const char* pszCmd) = 0;                         // slot 18  (+0x90) // src: guess - client.dll:0x6e92ae
    virtual void ClientCmd_Unrestricted(int nSplitSlot, const char* pszCmd) = 0;                         // slot 19  (+0x98) // src: guess - client.dll:0xaf077 "event_add_currency 1 1"
    virtual bool GetPlayerInfo(int entityIndex, CMsgPlayerInfo* info) = 0;                               // slot 20  (+0xa0) // src: guess - client.dll:0x7defcb
    virtual void EcSlot21() = 0;
    virtual CEntityIndex GetLocalPlayer(int nSplitScreenSlot = 0) = 0;                                   // slot 22  (+0xb0) // src: guess - client.dll:0x2630ce (40 callers); returned through a hidden pointer, 0x26335c..0x26336e
    virtual void ForceClientFrameUpdate() = 0;                                                           // slot 23  (+0xb8) // src: guess - client.dll:0x5e6639
    virtual int GetMaxClients() const = 0;                                                               // slot 24  (+0xc0) // src: guess - client.dll:0x7c85cd returns int
    virtual void EcSlot25() = 0;
    virtual bool IsInGame() const = 0;                                                                   // slot 26  (+0xd0) // src: guess - client.dll:0x11657d returns bool (24 callers)
    virtual bool IsConnectedToServer() const = 0;                                                        // slot 27  (+0xd8) // src: guess - client.dll:0x64e1de returns bool
    virtual void Con_NPrintf(int nPos, const char* pszFmt, ...) = 0;                                     // slot 28  (+0xe0) // src: guess - client.dll:0x82bf1f "Pitch: %6.1f..."
    virtual void Con_NXPrintf(const void* pInfo, const char* pszFmt, ...) = 0;                           // slot 29  (+0xe8) // src: guess - libengine2.dylib "%s"
    virtual void* GetNetChannelInfo(int nSplitSlot = 0) = 0;                                             // slot 30  (+0xf0) // src: guess - client.dll:0x7c9e5e returns ptr
    virtual bool IsConnected() const = 0;                                                                // slot 31  (+0xf8) // src: guess - client.dll:0x7b46fe
    virtual void EcSlot32() = 0;
    virtual bool IsPlayingDemo() const = 0;                                                              // slot 33  (+0x108) // src: guess - client.dll:0x7c9fc0 returns bool
    virtual void SetActiveSplitScreenPlayerSlot(int nSlot) = 0;                                          // slot 34  (+0x110) // src: guess - input_forceuser
    virtual int GetActiveSplitScreenPlayerSlot() const = 0;                                              // slot 35  (+0x118) // src: guess - input_forceuser
    virtual void ClientCmd(const char* pszCmd) = 0;                                                      // slot 36  (+0x120) // src: guess - client.dll:0x6ba3a0, 0x6453bd "changelevel <empty> ..."
    virtual void EcSlot37() = 0;
    virtual void EcSlot38() = 0;
    virtual bool IsLowViolence() const = 0;                                                              // slot 39  (+0x138) // src: guess - client.dll:0x209104 returns bool
    virtual void GetScreenSize(int& nWidth, int& nHeight) = 0;                                           // slot 40  (+0x140) // src: guess - client.dll:0x7dada1
    virtual bool IsConsoleVisible() const = 0;                                                           // slot 41  (+0x148) // src: guess - client.dll:0x7c137f returns bool
    virtual void EcSlot42() = 0;
    virtual void EcSlot43() = 0;
    virtual void EcSlot44() = 0;
    virtual void EcSlot45() = 0;
    virtual void GetWindowSize(int& nWidth, int& nHeight) = 0;                                           // slot 46  (+0x170) // src: guess - client.dll:0x6c9451, 0x830580; guess: name
    virtual void EcSlot47() = 0;
    virtual void OnEngineLevelLoadingFinished() = 0;                                                     // slot 48  (+0x180) // src: libengine2.dylib
    virtual const char* GetLevelName() const = 0;                                                        // slot 49  (+0x188) // src: guess - libengine2.dylib "Dedicated Server"
    virtual const char* GetLevelNameShort() const = 0;                                                   // slot 50  (+0x190) // src: guess - client.dll:0x6e1ffa "<empty>", "dedicated"
    virtual void EcSlot51() = 0;
    virtual void NotifyClientRenderBegin() = 0;                                                          // slot 52  (+0x1a0) // src: guess - client.dll:0x8a5aec
    virtual void NotifyClientRenderEnd() = 0;                                                            // slot 53  (+0x1a8) // src: guess - client.dll:0x8a5f12
    virtual void EcSlot54() = 0;
    virtual void EcSlot55() = 0;
    virtual bool IsClientActiveInGame() const = 0;                                                       // slot 56  (+0x1c0) // src: guess - client.dll:0x6ea17b returns bool
    virtual void EcSlot57() = 0;
    virtual void EcSlot58() = 0;
    virtual void EcSlot59() = 0;
    virtual void EcSlot60() = 0;
    virtual void EcSlot61() = 0;
    virtual void EcSlot62() = 0;
    virtual bool IsHLTV() const = 0;                                                                     // slot 63  (+0x1f8) // src: guess - client.dll:0x81cd77 returns bool
    virtual void EcSlot64() = 0;
    virtual void GetEngineBuildString(char* pszBuf, int nBufLen) = 0;                                    // slot 65  (+0x208) // src: guess - client.dll:0x8b62df (buf, 0x40)
    virtual void EcSlot66() = 0;
    virtual float ComputeRenderAspectRatio(int nWidth, int nHeight) = 0;                                 // slot 67  (+0x218) // src: guess - client.dll:0x8a57b5 returns float
    virtual void EcSlot68() = 0;
    virtual void EcSlot69() = 0;
    virtual void EcSlot70() = 0;
    virtual void EcSlot71() = 0;
    virtual void EcSlot72() = 0;
    virtual void EcSlot73() = 0;
    virtual uint32_t GetAppID() = 0;                                                                     // slot 74  (+0x250) // src: guess - client.dll:0x1d10f9 formats it as "embedded_appid=%d"
    virtual void EcSlot75() = 0;
    virtual void EcSlot76() = 0;
    virtual void EcSlot77() = 0;
    virtual void EcSlot78() = 0;
    virtual void EcSlot79() = 0;
    virtual void GetClientCameraState(void* pOut) = 0;                                                   // slot 80  (+0x280) // src: guess - client.dll:0x74a4e
    virtual void GetGameDirectory(char* pszOut, int nLen) = 0;                                           // slot 81  (+0x288) // src: guess - client.dll:0x73cf0b
    virtual void ReportEngineClientAssert(const char* pszFile, int nLine, void* pArg3) = 0;              // slot 82  (+0x290) // src: guess - client.dll:0x73ce19
    virtual void EcSlot83() = 0;
    virtual void EcSlot84() = 0;
    virtual void EcSlot85() = 0;
    virtual void EcSlot86() = 0;
    virtual void EcSlot87() = 0;
    virtual void EcSlot88() = 0;
    virtual void EcSlot89() = 0;
    virtual void EcSlot90() = 0;
    virtual void EcSlot91() = 0;
    virtual void EcSlot92() = 0;
    virtual void EcSlot93() = 0;
    virtual void EcSlot94() = 0;
    virtual void EcSlot95() = 0;
    virtual void EcSlot96() = 0;
    virtual void EcSlot97() = 0;
    virtual void EcSlot98() = 0;
    virtual void BeginDebugStatsCapture() = 0;                                                           // slot 99  (+0x318) // src: guess - client.dll:0x821134
    virtual void QueryDebugStatsSummary(void* pArg1, void* pOut) = 0;                                    // slot 100 (+0x320) // src: guess - client.dll:0x820ec3
    virtual void EcSlot101() = 0;
    virtual void EcSlot102() = 0;
    virtual void EcSlot103() = 0;
    virtual void EcSlot104() = 0;
    virtual void EcSlot105() = 0;
    virtual void EcSlot106() = 0;
    virtual void EcSlot107() = 0;
    virtual void EcSlot108() = 0;
    virtual void EcSlot109() = 0;
    virtual void EcSlot110() = 0;
    virtual void ResetClientEngineState() = 0;                                                           // slot 111 (+0x378) // src: guess - client.dll:0x73ba31
    virtual void EcSlot112() = 0;
    virtual void EcSlot113() = 0;
    virtual void EcSlot114() = 0;
    virtual void EcSlot115() = 0;
    virtual CEntityIndex GetClientViewEntity(int nSlot) = 0; // slot 116 (+0x3a0) guess: name; client.dll:0x7c7fcf compares the result with an entity's index
    virtual void SetClientViewEntity(void* pEntity, void* pArg2 = nullptr, void* pArg3 = nullptr) = 0;   // slot 117 (+0x3a8) // src: guess - client.dll:0x7f1b4d
    virtual void GetClientViewMatrices(void* pOutA, void* pOutB) = 0;                                    // slot 118 (+0x3b0) // src: guess - client.dll:0x7dba97
    virtual void SetClientTickRateMode(int nMode) = 0;                                                   // slot 119 (+0x3b8) // src: guess - client.dll:0x2cb9ce
    virtual void EcSlot120() = 0;
    virtual void EcSlot121() = 0;
    virtual void EcSlot122() = 0;
    virtual void EcSlot123() = 0;
    virtual void PostClientNetMessage(void* pMsg, void* pArg2) = 0;                                      // slot 124 (+0x3e0) // src: guess - client.dll:0x6450bc
    virtual void EcSlot125() = 0;
    virtual void EcSlot126() = 0;
    virtual void EcSlot127() = 0;
    virtual void EcSlot128() = 0;
    virtual void EcSlot129() = 0;
    virtual void EcSlot130() = 0;
    virtual void EcSlot131() = 0;
    virtual void EcSlot132() = 0;
    virtual uint32_t LoadSpawnGroup(const struct CSpawnGroupDesc& desc) = 0;                             // slot 133 (+0x428) // src: client.dll:0x673b1e passes a spawn group description and keeps the handle; guess: name (server form in ivengineserver2.h)
    virtual void EcSlot134() = 0;
    virtual void SetSpawnGroupDescription(uint32_t hGroup, const char* pszDesc) = 0;                      // slot 135 (+0x438) // src: client.dll:0x1b7122 (twin of IVEngineServer2::SetSpawnGroupDescription)
    virtual void EcSlot136() = 0;
    virtual void EcSlot137() = 0;
    virtual void EcSlot138() = 0;
    virtual void SetDemoPlaybackTick(int nTick) = 0;                                                     // slot 139 (+0x458) // src: guess - client.dll:0x28d23b
    virtual void SetClientConVarOverride(int nVal) = 0;                                                  // slot 140 (+0x460) // src: guess - client.dll:0x66a119
    virtual void EcSlot141() = 0;
    virtual void EcSlot142() = 0;
    virtual void EcSlot143() = 0;
    virtual int GetClientSignonState() const = 0;                                                        // slot 144 (+0x480) // src: guess - client.dll:0x8073e0 returns int
    virtual void EcSlot145() = 0;
    virtual void EcSlot146() = 0;
    virtual void EcSlot147() = 0;
    virtual void EcSlot148() = 0;
    virtual void EcSlot149() = 0;
    virtual void* GetDemoFileInterface() = 0;                                                            // slot 150 (+0x4b0) // src: guess - client.dll:0x206a5b returns ptr
    virtual void SetDemoPlaybackContext(void* pCtx) = 0;                                                 // slot 151 (+0x4b8) // src: guess - client.dll:0x2085a1
    virtual bool IsRecordingDemo() const = 0;                                                            // slot 152 (+0x4c0) // src: guess - client.dll:0x206992 returns bool
    virtual void EcSlot153() = 0;
    virtual void EcSlot154() = 0;
    virtual void FlushClientConfig() = 0;                                                                // slot 155 (+0x4d8) // src: guess - client.dll:0x207e2e
    virtual void BeginClientFrameProfile(void* pArg) = 0;                                                // slot 156 (+0x4e0) // src: guess - client.dll:0x2c3b50
    virtual void EndClientFrameProfile() = 0;                                                            // slot 157 (+0x4e8) // src: guess - client.dll:0x2c3bfd
    virtual int SteamLogOn(const char* pszUsername, const char* pszPassword, const char* pszSteamGuardCode, const char* pszTwoFactorCode, bool bFlag) = 0; // slot 158 (+0x4f0) // guess: name (0x1d09c0, 0x1d0bb0 pass the login popup's texts; the result is an EResult; 0x17c900 reconnects with null texts)
    virtual void EcSlot159() = 0;
    virtual void RegisterClientStatsCallback(void* pCallback) = 0;                                       // slot 160 (+0x500) // src: guess - client.dll:0xf8377
    virtual bool IsClientDisconnecting() const = 0;                                                      // slot 161 (+0x508) // src: guess - client.dll:0x17c91e returns bool
    virtual void SteamLogOff() = 0;                                                                      // slot 162 (+0x510) // guess: name (the handler of "DACSteamLogout", client.dll:0x17c960, only calls it)
    virtual void EcSlot163() = 0;
    virtual void SetClientWindowFocused(bool bFocused) = 0;                                              // slot 164 (+0x520) // src: guess - client.dll:0x17d921
    virtual const char* GetLanguageSetting(int eType) = 0;                                               // slot 165 (+0x528) // guess: name - client.dll:0x206dec, the short name chosen in the settings or null; type 1 for text
    virtual void SetLanguageSetting(int eType, const char* pszLanguage) = 0;                             // slot 166 (+0x530) // guess: name - client.dll:0x208787 stores the choice of the language drop-down
    virtual bool IsLanguageForced(int eType) const = 0;                                                  // slot 167 (+0x538) // guess: name - client.dll:0x206cfa, true leaves only the present language to choose
    virtual void EcSlot168() = 0;
    virtual void EcSlot169() = 0;
    virtual void EcSlot170() = 0;
    virtual void PrintSystemInformation(void* pOutBuf) = 0;                                              // slot 171 (+0x558) // src: guess - client.dll:0x20bb4a "--- System Information ---"
    virtual bool IsClientEngineMinimized() const = 0;                                                    // slot 172 (+0x560) // src: guess - client.dll:0x207932 returns bool
    virtual void SetClientLowPowerMode(bool bEnable) = 0;                                                // slot 173 (+0x568) // src: guess - client.dll:0x2090eb
};

extern IVEngineClient2* g_pEngineClient; // src: client.dll:0x118e828, client.dll:0x111bea8
extern IVEngineClient2* g_pEngineToClient; // guess: name; client.dll:0x111be78, a copy of 0x111bea8 (0x81985f)
