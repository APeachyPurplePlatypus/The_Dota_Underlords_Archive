// src: RTTI (.?AVCSoundOpGameSystem@@, .?AV?$CConCommandMemberAccessor@VCSoundOpGameSystem@@@@, .?AVIGameSystem@@)
//      client.dll:0x2c6d40 (386 B) scalar deleting destructor
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlvector.h"

void operator delete(void* ptr, size_t size);

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class ConCommandBase {
public:
    virtual ~ConCommandBase();
    uint64_t m_aBaseFields[11];
};
static_assert(sizeof(ConCommandBase) == 0x60, "ConCommandBase size");

class ConCommand : public ConCommandBase {
public:
    void Unregister();
};
static_assert(sizeof(ConCommand) == 0x60, "ConCommand size");

class ICommandCallback {
public:
    virtual void CommandCallback() {}
};

class ICommandCompletionCallback {
public:
    virtual int CommandCompletionCallback() { return 0; }
};

template <typename T>
class CConCommandMemberAccessor
    : public ConCommand
    , public ICommandCallback
    , public ICommandCompletionCallback {
public:
    ~CConCommandMemberAccessor() override {
        Unregister();
    }

    uint64_t m_aAccessorFields[5];
};

class CSoundOpEventListenerBase {
public:
    ~CSoundOpEventListenerBase(); // src: client.dll:0x2598d0
    uint64_t m_aListenerSlots[8];
};
static_assert(sizeof(CSoundOpEventListenerBase) == 0x40, "CSoundOpEventListenerBase size");

struct PendingSoundStop_t {
    uint32_t m_nGuid;
    uint32_t m_nEventHash;
    int m_nEntityIndex;
};
static_assert(sizeof(PendingSoundStop_t) == 12, "PendingSoundStop_t size");

class CSoundOpGameSystem : public IGameSystem {
public:
    CSoundOpGameSystem();
    ~CSoundOpGameSystem() override {}

    void* m_pSystemContext;                                    // +0x08
    CSoundOpEventListenerBase m_listener;                      // +0x10..+0x50
    CUtlVector<PendingSoundStop_t> m_PendingStops;             // +0x50..+0x68
    uint64_t m_nReserved68;                                    // +0x68..+0x70
    CConCommandMemberAccessor<CSoundOpGameSystem> m_cmd0;      // +0x70..+0x108
    CConCommandMemberAccessor<CSoundOpGameSystem> m_cmd1;      // +0x108..+0x1a0
    CConCommandMemberAccessor<CSoundOpGameSystem> m_cmd2;      // +0x1a0..+0x238
    CConCommandMemberAccessor<CSoundOpGameSystem> m_cmd3;      // +0x238..+0x2d0
};
static_assert(offsetof(CSoundOpGameSystem, m_listener) == 0x10, "m_listener");
static_assert(offsetof(CSoundOpGameSystem, m_PendingStops) == 0x50, "m_PendingStops");
static_assert(offsetof(CSoundOpGameSystem, m_cmd0) == 0x70, "m_cmd0");
static_assert(offsetof(CSoundOpGameSystem, m_cmd1) == 0x108, "m_cmd1");
static_assert(offsetof(CSoundOpGameSystem, m_cmd2) == 0x1a0, "m_cmd2");
static_assert(offsetof(CSoundOpGameSystem, m_cmd3) == 0x238, "m_cmd3");
static_assert(sizeof(CSoundOpGameSystem) == 0x2d0, "CSoundOpGameSystem size");

CSoundOpGameSystem::CSoundOpGameSystem() {}
