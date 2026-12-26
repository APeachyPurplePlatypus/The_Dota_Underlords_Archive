// src: RTTI (.?AVCDecalGameSystem@@ at client.dll:0xe86430,
//      .?AV?$CConCommandMemberAccessor@VCDecalGameSystem@@@@ at 0xe83f10/0xe84000/0xe83ff0,
//      .?AVIGameSystem@@ at 0xd08e00)
// client.dll:0x83d720 (1076 B, build 552) - CDecalGameSystem::~CDecalGameSystem

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

extern void ConCommand_Unregister(void* pCmd);   // src: client.dll:0xbfadb0
extern void DecalListRemoveAll(void* pList);     // src: client.dll:0x851b30

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class ICommandCallback {
public:
    virtual void Run(const void* pArgs) = 0;
};

class ICommandCompletionCallback {
public:
    virtual int Complete(const void* pPartial) = 0;
};

class ConCommandBase {
public:
    virtual ~ConCommandBase();
    uint64_t m_nField08[11]; // +0x08..+0x5f
};
static_assert(sizeof(ConCommandBase) == 0x60, "ConCommandBase");

class ConCommand : public ConCommandBase {
public:
    ~ConCommand(); // src: client.dll:0xbf97a0
};

template <class T>
class CConCommandMemberAccessor : public ConCommand, public ICommandCallback, public ICommandCompletionCallback {
public:
    ~CConCommandMemberAccessor() { ConCommand_Unregister(this); }
    void Run(const void*) override {}
    int Complete(const void*) override { return 0; }
    uint64_t m_nField70[5]; // +0x70..+0x97
};
static_assert(sizeof(CConCommandMemberAccessor<class CDecalGameSystem>) == 0x98, "CConCommandMemberAccessor");

struct DecalSub10_t {
    uint64_t m_nField00[8];
    ~DecalSub10_t(); // src: client.dll:0x2598d0
};
static_assert(sizeof(DecalSub10_t) == 0x40, "DecalSub10_t");

struct DecalSub3E0_t {
    uint64_t m_nField00[16];
    ~DecalSub3E0_t(); // src: client.dll:0x71d650
};
static_assert(sizeof(DecalSub3E0_t) == 0x80, "DecalSub3E0_t");

struct DecalInnerVec_t {
    int32_t m_Size;
    int32_t m_nPad04;
    CUtlMemory<uint8_t> m_Memory;
    ~DecalInnerVec_t() {
        m_Size = 0;
    }
};
static_assert(sizeof(DecalInnerVec_t) == 0x18, "DecalInnerVec_t");

struct DecalVecOfVec_t {
    int32_t m_Size;
    int32_t m_nPad04;
    DecalInnerVec_t* m_pElements;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    ~DecalVecOfVec_t() {
        int32_t nCount = m_Size;
        for (int32_t i = 0; i < nCount; ++i) {
            m_pElements[i].~DecalInnerVec_t();
        }
        PurgeRaw();
    }
    void PurgeRaw(); // src: client.dll:0x08e930
};
static_assert(sizeof(DecalVecOfVec_t) == 0x18, "DecalVecOfVec_t");

struct DecalLinkedList5F0_t {
    uint64_t m_nField00;
    CUtlMemory<uint8_t> m_Memory;
    ~DecalLinkedList5F0_t() {
        DecalListRemoveAll(this);
    }
};
static_assert(sizeof(DecalLinkedList5F0_t) == 0x18, "DecalLinkedList5F0_t");

class CDecalGameSystem : public IGameSystem {
public:
    ~CDecalGameSystem() override;

    uint64_t m_nField08;                                         // +0x08
    DecalSub10_t m_Sub10;                                        // +0x10..+0x4f
    CConCommandMemberAccessor<CDecalGameSystem> m_Cmd0;          // +0x50..+0xe7
    CConCommandMemberAccessor<CDecalGameSystem> m_Cmd1;          // +0xe8..+0x17f
    CConCommandMemberAccessor<CDecalGameSystem> m_Cmd2;          // +0x180..+0x217
    CConCommandMemberAccessor<CDecalGameSystem> m_Cmd3;          // +0x218..+0x2af
    CConCommandMemberAccessor<CDecalGameSystem> m_Cmd4;          // +0x2b0..+0x347
    CConCommandMemberAccessor<CDecalGameSystem> m_Cmd5;          // +0x348..+0x3df
    DecalSub3E0_t m_Sub3E0;                                      // +0x3e0..+0x45f
    CUtlVector<uint8_t> m_Vec460;                                // +0x460..+0x477
    DecalVecOfVec_t m_Vec478;                                    // +0x478..+0x48f
    uint64_t m_nField490[6];                                     // +0x490..+0x4bf
    DecalVecOfVec_t m_Vec4C0;                                    // +0x4c0..+0x4d7
    uint64_t m_nField4D8[3];                                     // +0x4d8..+0x4ef
    DecalVecOfVec_t m_Vec4F0;                                    // +0x4f0..+0x507
    uint64_t m_nField508[3];                                     // +0x508..+0x51f
    CUtlVector<uint8_t> m_Arr520[3];                             // +0x520..+0x567
    uint64_t m_nField568[11];                                    // +0x568..+0x5bf
    CUtlVector<uint8_t> m_Vec5C0;                                // +0x5c0..+0x5d7
    uint64_t m_nField5D8[3];                                     // +0x5d8..+0x5ef
    DecalLinkedList5F0_t m_List5F0;                              // +0x5f0..+0x607

    uint8_t m_aUnnamedTail[0x618 - 0x608]; // +0x608; src: size passed to operator delete at client.dll:0x83d6e0
};
static_assert(offsetof(CDecalGameSystem, m_Sub10) == 0x10, "m_Sub10");
static_assert(offsetof(CDecalGameSystem, m_Cmd0) == 0x50, "m_Cmd0");
static_assert(offsetof(CDecalGameSystem, m_Sub3E0) == 0x3e0, "m_Sub3E0");
static_assert(offsetof(CDecalGameSystem, m_Vec460) == 0x460, "m_Vec460");
static_assert(offsetof(CDecalGameSystem, m_Vec478) == 0x478, "m_Vec478");
static_assert(offsetof(CDecalGameSystem, m_Vec4C0) == 0x4c0, "m_Vec4C0");
static_assert(offsetof(CDecalGameSystem, m_Vec4F0) == 0x4f0, "m_Vec4F0");
static_assert(offsetof(CDecalGameSystem, m_Arr520) == 0x520, "m_Arr520");
static_assert(offsetof(CDecalGameSystem, m_Vec5C0) == 0x5c0, "m_Vec5C0");
static_assert(offsetof(CDecalGameSystem, m_List5F0) == 0x5f0, "m_List5F0");

CDecalGameSystem::~CDecalGameSystem() {
}
