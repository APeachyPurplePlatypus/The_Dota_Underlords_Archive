// src: RTTI .?AV?$CConCommandMemberAccessor@VCEntityDebugGameSystem@@@@ / .?AVIGameSystem@@
#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlhashtable.h"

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
class CEntityDebugGameSystem;
static_assert(offsetof(CConCommandMemberAccessor<CEntityDebugGameSystem>, m_aAccessorFields) == 0x70, "m_aAccessorFields");
static_assert(sizeof(CConCommandMemberAccessor<CEntityDebugGameSystem>) == 0x98, "CConCommandMemberAccessor size");

struct CEntityDebugSub10 {
    uint64_t m_aFields[28];
    ~CEntityDebugSub10();
};

struct CEntityDebugSub260 {
    uint64_t m_aFields[5];
    ~CEntityDebugSub260();
};

class CEntityDebugGameSystem : public IGameSystem {
public:
    uint64_t m_nSystemFlags;
    CEntityDebugSub10 m_sub10;
    CConCommandMemberAccessor<CEntityDebugGameSystem> m_cmdF0;
    CConCommandMemberAccessor<CEntityDebugGameSystem> m_cmd188;
    CUtlHashtable<void*, void*> m_table220;
    CUtlHashtable<void*, void*> m_table240;
    CEntityDebugSub260 m_sub260;
    CUtlVector<CUtlString> m_vec288;
    uint64_t m_nTail2a0;
};
static_assert(sizeof(CEntityDebugGameSystem) == 0x2a8, "CEntityDebugGameSystem size");
static_assert(offsetof(CEntityDebugGameSystem, m_sub10) == 0x10, "m_sub10");
static_assert(offsetof(CEntityDebugGameSystem, m_cmdF0) == 0xf0, "m_cmdF0");
static_assert(offsetof(CEntityDebugGameSystem, m_cmd188) == 0x188, "m_cmd188");
static_assert(offsetof(CEntityDebugGameSystem, m_table220) == 0x220, "m_table220");
static_assert(offsetof(CEntityDebugGameSystem, m_table240) == 0x240, "m_table240");
static_assert(offsetof(CEntityDebugGameSystem, m_sub260) == 0x260, "m_sub260");
static_assert(offsetof(CEntityDebugGameSystem, m_vec288) == 0x288, "m_vec288");

void Destroy_EntityDebugGameSystem(CEntityDebugGameSystem* p) {
    p->CEntityDebugGameSystem::~CEntityDebugGameSystem();
}
