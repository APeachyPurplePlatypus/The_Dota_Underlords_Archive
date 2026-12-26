#pragma once
// src: RTTI (.?AVCSoundEmitterSystem@@ in client.dll:0x897440)
// Canonical Source 2 CSoundEmitterSystem header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

class ISoundEmitterFileSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16();
    virtual const char* GetManifestPath(); // slot 17 (+0x88)
};

class ISoundEmitterBase {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void AddSoundManifest(const char* pszPath); // slot 19 (+0x98)
};

extern ISoundEmitterBase* g_pSoundEmitterBase;         // src: client.dll:0x111b5f8
extern ISoundEmitterFileSystem* g_pSoundEmitterFS;     // src: client.dll:0x111be48

class CSoundEmitterSystem {
public:
    virtual ~CSoundEmitterSystem() {}
    void LoadManifest(); // src: client.dll:0x897440
};
