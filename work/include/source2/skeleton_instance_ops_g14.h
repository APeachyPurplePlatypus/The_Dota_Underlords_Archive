#pragma once
// src: RTTI (.?AVCSkeletonInstance@@ in server.dll & client.dll);
//      disasm server.dll:0x78c0e0 / client.dll:0x771610 (72 B x2, ResetModelState),
//             server.dll:0x786120 / client.dll:0x768c10 (87 B x2, UpdateHierarchy);
//      reads frozen source2/client_entities.h read-only.
// Canonical Source 2 CSkeletonInstance helper ops header (0 duplicated fields).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"

extern void* GetModelStateResourceHandle(void* pStateField);   // src: server.dll:0x296b70, client.dll:0x667280
extern void ReleaseModelStateResourceHandle(void* pStateField); // src: server.dll:0xba42c0, client.dll:0xacb430

// src: guess - word pointer at +0x10 and bit count at +0x1c. Clear zeroes
// 4 * ((bitCount + 31) / 32) bytes. The same helpers serve both model masks.
extern uint32_t* GetModelMaskWords(void* mask); // client 0xed8a0, server 0x296b70
extern void ClearModelMask(void* mask);         // client 0xaf3d20, server 0xba42c0

class ISkeletonAnimHierarchyNotifier {
public:
    virtual void n00(); virtual void n01(); virtual void n02(); virtual void n03();
    virtual void n04();
    virtual void OnSkeletonHierarchyChanged(void* pArg1, void* pArg2); // slot 5 (+0x28)
};

class CSkeletonInstanceOps : public CSkeletonInstance {
public:
    void v12() override; // slot 12 (+0x60), called after the model state was reset; guess: OnModelStateChanged
    void v13() override; // slot 13 (+0x68); guess: OnSecondaryModelMaskChanged
    void ResetSecondaryModelMask();

    bool BaseUpdateHierarchy(void* pArg1, void* pArg2); // src: server.dll:0x757000, client.dll:0x714850

    void ResetModelState();                             // src: server.dll:0x78c0e0, client.dll:0x771610 (72 B x2)
    bool UpdateHierarchy(void* pArg1, void* pArg2);     // src: server.dll:0x786120, client.dll:0x768c10 (87 B x2)
};
