#pragma once
// src: RTTI (.?AVCClientUIDialogManager@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x09bf60 (61 B), 0x09bfa0 (53 B).
// Standalone Source 2 server CClientUIDialogManager header.

#include <stddef.h>
#include <stdint.h>

class CClientUIDialogManager;

struct CClientUIDialogDelegate;

class IClientUIDialogDispatcher {
public:
    virtual void Dd00(); virtual void Dd01(); virtual void Dd02(); virtual void Dd03();
    virtual void Dd04(); virtual void Dd05(); virtual void Dd06(); virtual void Dd07();
    virtual void Dd08(); virtual void Dd09(); virtual void Dd10(); virtual void Dd11();
    virtual void RegisterListener(int32_t nGroup, const CClientUIDialogDelegate& cb, void* pEventType, int32_t nPriority); // slot 12 (+0x60)
    virtual void UnregisterListener(int32_t nGroup, const CClientUIDialogDelegate& cb, void* pEventType);                  // slot 13 (+0x68)
};

extern IClientUIDialogDispatcher* g_pClientUIDialogDispatcher; // src: server.dll:0x12be0b0
extern void* g_pClientUIDialogEventType;                       // src: server.dll:0x125e2f0

// ---- CClientUIDialogManager (server.dll:0x09bf60, 0x09bfa0) ----
class CClientUIDialogManager {
public:
    void OnDialogMessage(); // src: server.dll:0x09bfe0
    void Init();            // server.dll:0x09bf60 (61 B)
    void Shutdown();        // server.dll:0x09bfa0 (53 B)
};

struct CClientUIDialogDelegate {
    CClientUIDialogManager* m_pObject;
    void (CClientUIDialogManager::*m_pfnCallback)();
};
static_assert(sizeof(CClientUIDialogDelegate) == 0x10, "CClientUIDialogDelegate size");
