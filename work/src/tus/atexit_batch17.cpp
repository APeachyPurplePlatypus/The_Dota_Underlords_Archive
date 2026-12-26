// src: RTTI (.?AVCBaseTempEntity@@, .?AV?$CNetMessagePB@$0BKD@VCMsgTEExplosion@@$04$0A@$00@@,
//      .?AV?$CNetMessagePB@$0BJO@VCMsgTEShatterSurface@@$04$0A@$00@@) in client.dll (tier1 domain).
//      Companion to Batch 8 (work/src/client.dll/0xc833b0_CBaseTempEntityAtexitDtors.cpp).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /fp:fast /Iwork/include`).

#include <stdint.h>

extern void DestroyBaseTempEntityListener(void* pListener); // src: client.dll:0x2598d0
extern void DestroyMsgTEExplosion(void* pMsg);              // src: client.dll:0x585a30
extern void DestroyMsgTEShatterSurface(void* pMsg);         // src: client.dll:0x5805f0

class CMsgTEExplosion {};
class CMsgTEShatterSurface {};

class CBaseTempEntity {
public:
    uint64_t m_Field08;
    uint64_t m_Field10;
    uint64_t m_Field18;
    uint64_t m_Field20;
    uint64_t m_Field28;
    uint64_t m_Field30;
    uint64_t m_Field38;
    uint64_t m_Field40;

    virtual ~CBaseTempEntity() {
        DestroyBaseTempEntityListener(&m_Field08);
    }
};

template <int MSG_ID, typename TMsg, int ARG3, int ARG4, int ARG5>
class CNetMessagePB {
public:
    uint64_t m_Field08;
    uint64_t m_Field10;
    uint64_t m_Field18;

    virtual ~CNetMessagePB();
};

template <>
CNetMessagePB<419, CMsgTEExplosion, 5, 0, 1>::~CNetMessagePB() {
    DestroyMsgTEExplosion(this);
}

template <>
CNetMessagePB<414, CMsgTEShatterSurface, 5, 0, 1>::~CNetMessagePB() {
    DestroyMsgTEShatterSurface(this);
}

struct CTEExplosion_17 : CBaseTempEntity {
    CNetMessagePB<419, CMsgTEExplosion, 5, 0, 1> m_Msg;
};

struct CTEShatterSurface_17 : CBaseTempEntity {
    CNetMessagePB<414, CMsgTEShatterSurface, 5, 0, 1> m_Msg;
};

// src: RTTI - atexit destructor for g_TEExplosion (client.dll:0xc841a0, 60 B)
CTEExplosion_17 g_TEExplosion;

// src: RTTI - atexit destructor for g_TEShatterSurface (client.dll:0xc84350, 60 B)
CTEShatterSurface_17 g_TEShatterSurface;
