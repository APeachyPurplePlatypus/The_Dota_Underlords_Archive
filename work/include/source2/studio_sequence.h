#pragma once
// Sequence handle and the sequence interface of the model library (modellib / animationsystem).
// src: RTTI .?AVCEmptySequence@@ -> IVSSequence -> ISequence -> IBaseSequence (client.dll vtable 0xcbcb58,
//      server.dll vtable 0xc78300, 60 slots each; the same class in animationsystem.dll 0x217580 and in
//      worldrenderer.dll); the static CEmptySequence at client.dll:0x104b930 / server.dll:0x1135c38 is what
//      CStudioHdr's sequence getter (client.dll:0xaef2b0 / server.dll:0xba03e0) returns for a model without
//      sequence data.
//      str "HSequence" (schema type name of the m_hSequence fields); public SDK animation.cpp for the callers.
// Slot positions are from the shipped vtables. Slot NAMES are known only where game code calls the slot;
// every other slot keeps its number (none of them is overridden or called by client.dll / server.dll code).
// guess: the split of the 60 slots over the three interface classes (5 + 54 + 1). Evidence: in the Linux and
//        macOS builds (work/ext/) CEmptySequence defines its overrides in vtable order for slots 5..58 only;
//        the bodies of slots 1..4 and 59 sit out of sequence, as overrides of other bases would.

#include <stdint.h>

struct mstudioevent_t;

// src: schema type name "HSequence"; 4 bytes, passed and returned BY VALUE as a class (hidden return
//      pointer in client.dll:0xaf1690 / 0x625900 / 0x5e81f0; register choice in the GetSequence* family).
// guess: member name m_Value.
// The free functions return it through a hidden pointer too (server.dll:0xba2210, 0xba20a0), so it has a constructor.
struct HSequence {
    HSequence() {}
    HSequence(int32_t nValue) : m_Value(nValue) {}
    int32_t m_Value;
};
static_assert(sizeof(HSequence) == 4, "HSequence size");

class IBaseSequence {
public:
    virtual ~IBaseSequence();                              // slot 0
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
};

class ISequence : public IBaseSequence {
public:
    virtual const char* GetName() const;  // slot 5 (+0x28) src: str "Unknown" fallback of GetSequenceName (client.dll:0xaf03f0 tail-jumps here); CEmptySequence returns ""
    virtual void Unk_06();
    virtual bool IsLooping() const;  // slot 7 (+0x38) guess: name (server.dll:0xb9f1a0 returns the result as a bool): called at client.dll:0x5f812e, server.dll:0x7e7a8d (bool result)
    virtual void Unk_08();  // slot 8 (+0x40) signature not established: called at server.dll:0x8c55ac region (through this interface at +0x40)
    virtual void Unk_09();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual bool IsSnap() const;  // slot 12 (+0x60) guess: name (SDK STUDIO_SNAP): called at client.dll:0x5e0bf8, 0x890ee7 (bool result)
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();  // slot 16 (+0x80) signature not established: called at server.dll:0x7e7d2f region; CEmptySequence returns the pointer at +8
    virtual int GetNumEvents() const;  // slot 17 (+0x88) guess: client.dll:0xaf0020 (animation-event walk) returns when it is 0, then tests flag 0x2000 (SDK STUDIO_EVENT) = SDK `seqdesc.numevents == 0`
    virtual mstudioevent_t* GetEvent(int i) const;  // slot 18 (+0x90) src: server.dll:0xba0fc3, 0xba2a08; client.dll:0xaf00d3 (returns mstudioevent_t* for event index i)
    virtual void Unk_19();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual int GetNumActivityModifiers() const;  // slot 22 (+0xb0) guess: count read by the activity-map builder client.dll:0xaef7e6 and by 0xaf1690 before its modifier loop (SDK seqdesc.numactivitymodifiers)
    virtual const char* GetActivityName(int nIndex) const;  // slot 23 (+0xb8) src: client.dll:0xaf0380 GetSequenceActivityName tail-jumps here with 0; result compared with V_stricmp_fast at 0xaf0fd8
    virtual float GetActivityWeight(int nIndex) const;  // slot 24 (+0xc0) guess: client.dll:0xaf14ff, float result compared `< 0` right after the activity compare (SDK seqdesc.actweight)
    virtual int GetActivity(int nIndex) const;  // slot 25 (+0xc8) guess: client.dll:0xaf14eb, result compared with the wanted activity; CEmptySequence returns -1
    virtual void Unk_26();
    virtual void SetActivity(int nActivity);  // slot 27 (+0xd8) guess: client.dll:0xaf1a06 stores the activity index found for GetActivityName(0) (SDK SetActivityForSequence)
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual bool IsFlagSet(int nFlag) const;  // slot 33 (+0x108) guess: called with 0x1000 / 0x2000 (SDK STUDIO_ACTIVITY / STUDIO_EVENT) before the lazy setup, client.dll:0xaf0736, 0xaf11cc
    virtual void SetFlag(int nFlag);  // slot 34 (+0x110) guess: client.dll:0xaf1967 passes 0x1000 (SDK `seqdesc.flags |= STUDIO_ACTIVITY`)
    virtual void Unk_35();
    virtual float GetFadeInTime() const;  // slot 36 (+0x120) guess: name (SDK seqdesc.fadeintime): server.dll:0x6edef9 / client.dll:0x5e0c39
    virtual float GetFadeOutTime() const;  // slot 37 (+0x128) guess: name (SDK seqdesc.fadeouttime): server.dll:0x6fd570 multiplies it by the cycle rate, as the SDK's GetLastVisibleCycle does
    virtual void Unk_38();
    virtual int GetNodeFlags() const;  // slot 39 (+0x138) guess: name (SDK seqdesc.nodeflags): server.dll:0xba0c50 (SDK FindTransitionSequence) tests it before the reverse search; 0 in CEmptySequence
    virtual int GetEntryNode() const;  // slot 40 (+0x140) guess: server.dll:0xb9d0a0, read for both ends of the transition search 0xba13c0 (SDK FindTransitionSequence: EntryNode)
    virtual int GetExitNode() const;   // slot 41 (+0x148) guess: server.dll:0xb9d120 (the same, ExitNode)
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
};

class IVSSequence : public ISequence {
public:
    virtual void Unk_59();
};

void SetEventIndexForSequence(ISequence* pSeq); // src: server.dll:0xba29a0, client.dll:0xaf1ab0; SDK name
