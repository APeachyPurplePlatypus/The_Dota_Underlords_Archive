#pragma once
// The factory object of the server's CSoundOpGameSystem (server.dll:0x11f4260, 0x20 bytes) and its initialiser 0x57df0.
// src: RTTI (.?AV?$CGameSystemReallocatingFactory@VCSoundOpGameSystem@@V1@@@, bases CBaseGameSystemFactory and
//      IGameSystemFactory); public hl2sdk game/shared/igamesystemfactory.h (classes, slot names, constructor).
// The object holds the address of g_pSoundOpGameSystem. A link group whose code uses that global includes this file, because
// the shipped link knew that the address is taken (work/notes/link-globals-alias-ab2.md).
// Include it in one source of a program only: it defines the object.
#include <stddef.h>

#include "server_sound_event_params.h"

class IGameSystemFactory {
public:
    virtual bool Init() = 0;
    virtual void PostInit() = 0;
    virtual void Shutdown() = 0;
    virtual IGameSystem* CreateGameSystem() = 0;
    virtual void DestroyGameSystem(IGameSystem* pGameSystem) = 0;
    virtual bool ShouldAutoAdd() = 0;
    virtual int GetPriority() = 0;
    virtual void SetGlobalPtr(void* pValue) = 0;
    virtual bool IsReallocating() = 0;
    virtual IGameSystem* GetStaticGameSystem() = 0;
};

class CBaseGameSystemFactory : public IGameSystemFactory {
protected:
    CBaseGameSystemFactory(const char* pName)
    {
        m_pName = pName;
        m_pNext = CBaseGameSystemFactory::sm_pFirst;
        CBaseGameSystemFactory::sm_pFirst = this;
    }

private:
    CBaseGameSystemFactory* m_pNext; // +0x08
    const char* m_pName;             // +0x10

public:
    static CBaseGameSystemFactory* sm_pFirst; // src: server.dll:0x12a8978
};

// The shared template (gamesystem_factory.h) declares only the first slots and no base. The bodies are shipped functions of
// their own, shared by all these factories, so they are declared here.
template <typename TBase>
class CGameSystemReallocatingFactory<CSoundOpGameSystem, TBase> : public CBaseGameSystemFactory {
public:
    CGameSystemReallocatingFactory(const char* pName, TBase** ppGlobalPointer = nullptr) : CBaseGameSystemFactory(pName)
    {
        m_ppGlobalPointer = ppGlobalPointer;
    }

    bool Init() override;                                   // server.dll:0x951f0
    void PostInit() override;                               // server.dll:0x95180
    void Shutdown() override;                               // server.dll:0x95180
    TBase* CreateGameSystem() override;                     // server.dll:0x40fca0
    void DestroyGameSystem(IGameSystem* pGameSystem) override; // server.dll:0x9a080
    bool ShouldAutoAdd() override;                          // server.dll:0x951f0
    int GetPriority() override;                             // server.dll:0x95270
    void SetGlobalPtr(void* pValue) override;               // server.dll:0x9a070
    bool IsReallocating() override;                         // server.dll:0x951f0
    IGameSystem* GetStaticGameSystem() override;            // server.dll:0x95270

private:
    TBase** m_ppGlobalPointer; // +0x18
};
static_assert(sizeof(CGameSystemReallocatingFactory<CSoundOpGameSystem, CSoundOpGameSystem>) == 0x20, "factory size");

// server.dll:0x57df0 (29 B) initialises it. guess: the object's name. The cast is there because our headers split the class in
// two (CServerSoundOpGameSystem in server_sound_event_params.h).
static CGameSystemReallocatingFactory<CSoundOpGameSystem, CSoundOpGameSystem>
    s_SoundOpGameSystemFactory("SoundOpGameSystem", reinterpret_cast<CSoundOpGameSystem**>(&g_pSoundOpGameSystem));
