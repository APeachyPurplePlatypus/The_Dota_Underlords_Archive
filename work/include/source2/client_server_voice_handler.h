#pragma once
// src: RTTI (.?AVC_ServerVoiceHandlerInit@@ in client.dll:0x807a00)
// Canonical Source 2 C_ServerVoiceHandlerInit header (client.dll).

#include <stddef.h>
#include <stdint.h>

struct VoiceHandlerDelegate_t {
    void* m_pObject;
    void* m_pfnHandler;
};
static_assert(sizeof(VoiceHandlerDelegate_t) == 0x10, "VoiceHandlerDelegate_t size");

class IVoiceClientSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void UnregisterVoiceHandler(void* pHandler); // slot 26 (+0xd0)
};

class IVoiceEventHost {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27();
    virtual void* GetEventDispatcher(); // slot 28 (+0xe0)
};

class IVoiceNetChannelMgr {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61();
    virtual void* GetNetMsgDispatcher(); // slot 62 (+0x1f0)
};

struct VoiceEventSymbolHolder_t {
    void* GetEventId(); // src: client.dll:0xbf59d0
};

extern IVoiceClientSystem* g_pVoiceClientSystem;      // src: client.dll:0x111bf50
extern IVoiceEventHost* g_pVoiceEventHost;            // src: client.dll:0x111bed8
extern IVoiceNetChannelMgr* g_pVoiceNetChannelMgr;    // src: client.dll:0x111bef0
extern uint8_t g_ServerVoiceHandlerInstance;          // src: client.dll:0x10b9a10
extern VoiceEventSymbolHolder_t g_VoiceEventSymHolder;// src: client.dll:0x1073880

extern void ServerVoiceHandler_OnEvent();             // src: client.dll:0x807030
extern void ServerVoiceHandler_OnNetMsg();            // src: client.dll:0x807320
extern void VoiceEventDispatcher_Unregister(void* pDisp, const VoiceHandlerDelegate_t& del, void* pSym); // src: client.dll:0x123230
extern void VoiceNetDispatcher_Unregister(void* pDisp, const VoiceHandlerDelegate_t& del, int32_t nMsgId); // src: client.dll:0x812560

class C_ServerVoiceHandlerInit {
public:
    virtual void v00();
    void Shutdown();
};
