#pragma once
// src: build 552 libengine2.dylib CEngineServer (94 slots, RTTI verified) + public Source 2 SDK
//      public/eiface.h ("Source2EngineToServer001").
//      __PRETTY_FUNCTION__ & string anchors verified 1:1 in libengine2.dylib:
//        slot 23 (+0xb8):  virtual int CEngineServer::PrecacheDecal(const char*, bool)
//        slot 26 (+0xd0):  virtual int CEngineServer::PrecacheGeneric(const char*, bool)
//        slot 30 (+0xf0):  GetPlayerNetInfo
//        slot 33 (+0x108): GetEntityTransmitBitsForClient
//        slot 36 (+0x120): ClientCommand ("ClientCmd")
//        slot 37 (+0x128): virtual void CEngineServer::LightStyle(int, const char*)
//        slot 45 (+0x168): SetView
//        slot 51 (+0x198): IsSplitScreenPlayer
//        slot 52 (+0x1a0): GetSplitScreenPlayerAttachToEdict

#include <stdint.h>
#include "iapp_system.h"

class KeyValues;
class CBufferString;
class INetChannelInfo;
struct Vector;
class CPlayerBitVec;

typedef int CPlayerSlot;
typedef uint32_t SpawnGroupHandle_t;

class IVEngineServer2 : public IAppSystem {
public:
    virtual void EngSrvSlot11() = 0;
    virtual void EngSrvSlot12() = 0;
    virtual void EngSrvSlot13() = 0;
    virtual void EngSrvSlot14() = 0;
    virtual void EngSrvSlot15() = 0;
    virtual void EngSrvSlot16() = 0;
    virtual void EngSrvSlot17() = 0;
    virtual void ChangeLevel(const char* s1, const char* s2) = 0;                                             // slot 18 (+0x90)
    virtual int IsMapValid(const char* pszFilename) = 0;                                                      // slot 19 (+0x98)
    virtual bool IsDedicatedServer() = 0;                                                                     // slot 20 (+0xa0)
    virtual bool IsHLTVRelay() = 0;                                                                           // slot 21 (+0xa8)
    virtual bool IsServerLocalOnly() = 0;                                                                     // slot 22 (+0xb0)
    virtual int PrecacheDecal(const char* pszName, bool bPreload = false) = 0;                                // slot 23 (+0xb8)
    virtual bool IsDecalPrecached(const char* pszName) const = 0;                                             // slot 24 (+0xc0)
    virtual int GetDecalIndexForName(const char* pszName) = 0;                                                // slot 25 (+0xc8); guess: name; server.dll:0x794b1f CDecal::Spawn
    virtual int PrecacheGeneric(const char* pszName, bool bPreload = false) = 0;                              // slot 26 (+0xd0)
    virtual bool IsGenericPrecached(const char* pszName) const = 0;                                           // slot 27 (+0xd8)
    virtual int GetPlayerUserId(CPlayerSlot nSlot) = 0;                                                       // slot 28 (+0xe0)
    virtual const char* GetPlayerNetworkIDString(CPlayerSlot nSlot) = 0;                                      // slot 29 (+0xe8)
    virtual INetChannelInfo* GetPlayerNetInfo(CPlayerSlot nSlot) = 0;                                         // slot 30 (+0xf0)
    virtual bool IsUserIDInUse(int nUserID) = 0;                                                              // slot 31 (+0xf8)
    virtual int GetLoadingProgressForUserID(int nUserID) = 0;                                                 // slot 32 (+0x100)
    virtual const void* GetEntityTransmitBitsForClient(int nClientIndex) = 0;                                 // slot 33 (+0x108)
    virtual void Message_DetermineMulticastRecipients(bool bUsePAS, const Vector& origin, CPlayerBitVec& bits) = 0; // slot 34 (+0x110)
    virtual void ServerCommand(const char* pszCmd) = 0;                                                       // slot 35 (+0x118)
    virtual void ClientCommand(CPlayerSlot nSlot, const char* szFmt, ...) = 0;                                // slot 36 (+0x120)
    virtual void LightStyle(int nStyle, const char* pszVal) = 0;                                              // slot 37 (+0x128)
    // slot 38 (+0x130), public Source SDK eiface.h; src: server.dll:0x795340 CDecal::StaticDecal
    virtual void StaticDecal(const Vector& originInEntitySpace, int decalIndex, int entityIndex, int modelIndex, bool lowpriority) = 0;
    virtual void EngSrvSlot39() = 0;
    virtual void Con_NPrintf(int nPos, const char* pszFmt, ...) = 0;                                          // slot 40 (+0x140); public Source SDK eiface.h; src: server.dll:0x8579f3 CGameMovement::CheckStuck
    virtual void EngSrvSlot41() = 0;
    virtual bool IsLowViolence() = 0;                                                                         // slot 42 (+0x150)
    virtual void EngSrvSlot43() = 0;
    virtual void EngSrvSlot44() = 0;
    virtual void SetView(CPlayerSlot nSlot, int nViewEntity) = 0;                                             // slot 45 (+0x168)
    virtual void GetGameDir(CBufferString& gameDir) = 0;                                                      // slot 46 (+0x170)
    virtual CPlayerSlot CreateFakeClient(const char* pszNetName) = 0;                                         // slot 47 (+0x178)
    virtual const char* GetClientConVarValue(CPlayerSlot nSlot, const char* pszName) = 0;                     // slot 48 (+0x180)
    virtual void LogPrint(const char* pszMsg) = 0;                                                            // slot 49 (+0x188)
    virtual bool IsLogEnabled() = 0;                                                                          // slot 50 (+0x190)
    virtual bool IsSplitScreenPlayer(CPlayerSlot nSlot) = 0;                                                  // slot 51 (+0x198)
    virtual CPlayerSlot GetSplitScreenPlayerAttachToEdict(CPlayerSlot nSlot) = 0;                             // slot 52 (+0x1a0)
    virtual CPlayerSlot GetSplitScreenPlayerForEdict(CPlayerSlot nSlot, int nSplitScreenSlot) = 0;            // slot 53 (+0x1a8)
    // Slots 54 to 71 are placed by the calls in server.dll; the names up to GetClientSteamID in the order of the public SDK eiface.h.
    virtual void EngSrvSlot54() = 0;
    virtual void EngSrvSlot55() = 0;
    virtual void UnloadSpawnGroup(SpawnGroupHandle_t hGroup, int nUnloadOption) = 0;                           // slot 56 (+0x1c0); server.dll:0x3cdab1 (handle, 0)
    virtual SpawnGroupHandle_t LoadSpawnGroup(const void* pDesc) = 0;                                          // slot 57 (+0x1c8); server.dll:0x418682
    virtual void SetSpawnGroupDescription(SpawnGroupHandle_t hGroup, const char* pszDesc) = 0;                 // slot 58 (+0x1d0); server.dll:0x4188de (handle, text)
    virtual bool IsSpawnGroupLoaded(SpawnGroupHandle_t hGroup) const = 0;                                      // slot 59 (+0x1d8); server.dll:0xa6abb8
    virtual bool IsSpawnGroupLoading(SpawnGroupHandle_t hGroup) const = 0;                                     // slot 60 (+0x1e0); server.dll:0xa6abd2
    virtual void MakeSpawnGroupActive(SpawnGroupHandle_t hGroup) = 0;                                          // slot 61 (+0x1e8); server.dll:0x40b66b
    virtual void SynchronouslySpawnGroup(SpawnGroupHandle_t hGroup) = 0;                                       // slot 62 (+0x1f0); server.dll:0x3cdd53
    virtual void SynchronizeAndBlockUntilLoaded(SpawnGroupHandle_t hGroup) = 0;                                // slot 63 (+0x1f8); no use in server.dll
    virtual void SetTimescale(float flTimescale) = 0;                                                          // slot 64 (+0x200); server.dll:0x846422 (float in xmm1)
    virtual void EngSrvSlot65() = 0;
    virtual void EngSrvSlot66() = 0;                                                                           // slot 66 (+0x210); server.dll:0x80a68e, no arguments
    virtual uint32_t GetAppID() = 0;                                                                           // slot 67 (+0x218); server.dll:0x1ada66 compares with 0xff992
    virtual const void* GetClientSteamID(CPlayerSlot nSlot) = 0;                                               // slot 68 (+0x220); server.dll:0x0997c0
    virtual void EngSrvSlot69() = 0;
    virtual void EngSrvSlot70() = 0;
    virtual void AddClientFile(const char* pszPath) = 0;                                                       // slot 71 (+0x238); guess: name; server.dll:0x7fc010
    virtual void EngSrvSlot72() = 0;
    virtual void EngSrvSlot73() = 0;
    virtual void EngSrvSlot74() = 0;
    virtual void EngSrvSlot75() = 0;
    virtual void EngSrvSlot76() = 0;
    virtual struct CGlobalVarsBase* GetGlobalVars() = 0;                                                       // slot 77 (+0x268); src: server.dll:0x84a137 -> gpGlobals
    virtual void EngSrvSlot78() = 0;
    virtual void* GetFieldChangeCallbackMgr() = 0;                                                             // slot 79 (+0x278); src: guess - server.dll:0x84a49b -> 0x12b6370
    virtual void EngSrvSlot80() = 0;
    virtual void EngSrvSlot81() = 0;
    virtual void EngSrvSlot82() = 0;
    virtual void EngSrvSlot83() = 0;
    virtual void EngSrvSlot84() = 0;
    // src: guess - slot 85 (+0x2a8), server.dll:0x40bd15 and 0x92b74c.
    virtual class IPVS* GetPVS(SpawnGroupHandle_t hGroup) = 0;
};

extern IVEngineServer2* engine; // src: server.dll:0x12b5fb8; CSource2Server::Connect stores "Source2EngineToServer001" there (0x84a0f7), public SDK gameinterface.cpp `engine`
