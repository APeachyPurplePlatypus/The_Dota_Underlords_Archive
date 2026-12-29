#pragma once
// src: RTTI (.?AVCToolGameSimulationAPI@@ in server.dll, COL off=0x0);
//      str (`"GAME"`, `"maps"`, `"save %s"`, `"disconnect"`);
//      imp (tier0.dll!V_IsAbsolutePath, tier0.dll!_V_strnicmp_fast, tier0.dll!_V_StripExtension).
// Standalone Source 2 server CToolGameSimulationAPI header.

#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) bool V_IsAbsolutePath(const char* pStr);
__declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n);
__declspec(dllimport) void _V_StripExtension(const char* in, char* out, int outLen);
}

class Vector;
class IToolSimFileSystem {
public:
    virtual void Fs0();  virtual void Fs1();  virtual void Fs2();  virtual void Fs3();
    virtual void Fs4();  virtual void Fs5();  virtual void Fs6();  virtual void Fs7();
    virtual void Fs8();  virtual void Fs9();  virtual void Fs10(); virtual void Fs11();
    virtual void Fs12(); virtual void Fs13(); virtual void Fs14(); virtual void Fs15();
    virtual void Fs16(); virtual void Fs17(); virtual void Fs18(); virtual void Fs19();
    virtual void Fs20(); virtual void Fs21(); virtual void Fs22(); virtual void Fs23();
    virtual void Fs24(); virtual void Fs25(); virtual void Fs26(); virtual void Fs27();
    virtual void Fs28(); virtual void Fs29(); virtual void Fs30(); virtual void Fs31();
    virtual void Fs32(); virtual void Fs33(); virtual void Fs34(); virtual void Fs35();
    virtual void Fs36(); virtual void Fs37(); virtual void Fs38(); virtual void Fs39();
    virtual void Fs40(); virtual void Fs41(); virtual void Fs42(); virtual void Fs43();
    virtual void Fs44(); virtual void Fs45(); virtual void Fs46(); virtual void Fs47();
    virtual bool FullPathToRelativePathEx(const char* pFullpath, const char* pPathId, char* pDest, int maxLenInChars); // slot 48 (+0x180)
};

class IToolSimEngineServer {
public:
    virtual void Es0();  virtual void Es1();  virtual void Es2();  virtual void Es3();
    virtual void Es4();  virtual void Es5();  virtual void Es6();  virtual void Es7();
    virtual void Es8();  virtual void Es9();  virtual void Es10(); virtual void Es11();
    virtual void Es12(); virtual void Es13(); virtual void Es14();
    virtual void ChangeLevel(const char* s1, const char* s2, int32_t nFlags, const char* s3); // slot 15 (+0x78)
    virtual void LoadSaveGame(const char* pszSave, const char* pszMapName, const char* pszArgs); // slot 16 (+0x80)
};

class IToolSimEngineClientCmd {
public:
    virtual void Ec0();  virtual void Ec1();  virtual void Ec2();  virtual void Ec3();
    virtual void Ec4();  virtual void Ec5();  virtual void Ec6();  virtual void Ec7();
    virtual void Ec8();  virtual void Ec9();  virtual void Ec10(); virtual void Ec11();
    virtual void Ec12(); virtual void Ec13(); virtual void Ec14(); virtual void Ec15();
    virtual void Ec16(); virtual void Ec17(); virtual void Ec18(); virtual void Ec19();
    virtual void Ec20(); virtual void Ec21(); virtual void Ec22(); virtual void Ec23();
    virtual void Ec24();
    virtual void ClientCommand(int32_t nMode, const char* pszCmd, int32_t nArg3, int32_t nArg4); // slot 25 (+0xc8)
};

class IToolSimEngineHost {
public:
    virtual void Eh0();  virtual void Eh1();  virtual void Eh2();  virtual void Eh3();
    virtual void Eh4();  virtual void Eh5();  virtual void Eh6();  virtual void Eh7();
    virtual void Eh8();  virtual void Eh9();  virtual void Eh10(); virtual void Eh11();
    virtual void Eh12(); virtual void Eh13(); virtual void Eh14(); virtual void Eh15();
    virtual void Eh16(); virtual void Eh17(); virtual void Eh18(); virtual void Eh19();
    virtual void Eh20(); virtual void Eh21(); virtual void Eh22(); virtual void Eh23();
    virtual void Eh24(); virtual void Eh25(); virtual void Eh26(); virtual void Eh27();
    virtual void Eh28();
    virtual const char* GetLevelName();                         // slot 29 (+0xe8)
    virtual bool IsActive(int32_t nArg1, int32_t nArg2);        // slot 30 (+0xf0)
    virtual void Eh31(); virtual void Eh32(); virtual void Eh33();
    virtual void EnsureHostState();                             // slot 34 (+0x110)
};

struct CToolSimFmtStr {
    CToolSimFmtStr(const char* pszFormat, ...); // src: server.dll:0x98d7d0
    char m_szFormattedText[512];
    int32_t m_nLength;
    bool m_bQuietTruncation;
};
static_assert(sizeof(CToolSimFmtStr) == 0x208, "CToolSimFmtStr size");

struct CToolSimMapArgs {
    const char* GetString(); // src: server.dll:0xbe36d0
};

extern IToolSimFileSystem* g_pToolSimFileSystem;           // src: server.dll:0x1254320
extern IToolSimEngineServer* g_pToolSimEngineServer;       // src: server.dll:0x12545e0
extern IToolSimEngineHost* g_pToolSimEngineHost;           // src: server.dll:0x1254618
extern IToolSimEngineClientCmd* g_pToolSimEngineClientCmd; // src: server.dll:0x1254638

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
bool IsDedicatedServer(); // src: guess - server.dll:0xbfefc0

class CToolGameSimulationAPI {
public:
    virtual void TgSlot0();
    virtual void FireBullets(int nShots, const Vector& vecSrc, const Vector& vecDir, const Vector& vecSpread, float flDistance, const char* pszAmmoType); // slot 1 (0x96c820), guess: name
    virtual void TgSlot2();
    virtual bool IsGodModeEnabled(); // slot 3 (0x96cd30), guess: host flag bit 14
    virtual void SetGodModeEnabled(bool bEnable); // slot 4 (0x96cdd0), guess: name
    virtual bool IsNoTargetEnabled(); // slot 5 (0x96ced0), guess: host flag bit 15
    virtual void SetNoTargetEnabled(bool bEnable); // slot 6 (0x96cf70), guess: name
    virtual void TgSlot7();
    virtual void LoadMap(const char* pszMapName, CToolSimMapArgs* pArgs); // slot 8  (0x96d2e0, 213 B)
    virtual void LoadSavegame(const char* pszSaveName, CToolSimMapArgs* pArgs); // slot 9  (0x96d3c0, 293 B), str "CToolGameSimulationAPI::LoadSavegame"
    virtual void SaveGame(const char* pszSaveName);                       // slot 10 (0x96d4f0, 71 B)
    virtual void TgSlot11();
    virtual const char* GetActiveMapName();                               // slot 12 (0x96d560, 73 B)
    virtual void TgSlot13();
    virtual void TgSlot14();
    virtual void Disconnect();                                            // slot 15 (0x96d5c0, 47 B)
};
