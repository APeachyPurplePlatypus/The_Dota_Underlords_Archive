// client.dll 0xc783b0 (62 B): atexit destructor of the static CGameNetBufferHandler<4, CDACNetBuffer_Debug> object at
// .data 0x10af208. Same code shape as the CGameMessageHandler destructors (0xc71180_GameMsgHandler_AtexitDtors.cpp) but
// another template: ~CGameNetBufferHandler removes the handler with FUN_6bf8b0 before the IGameNetBufferHandler vptr is restored.
// src: RTTI .?AV?$CGameNetBufferHandler@$03VCDACNetBuffer_Debug@@@@, .?AVIGameNetBufferHandler@@; FUN_6be050, FUN_6bf8b0
struct CGameMessageRegistry;
extern CGameMessageRegistry* FUN_6be050(); // src: FUN_6be050
extern void FUN_6bf8b0(CGameMessageRegistry* pRegistry, int nBufferId, void* pHandler); // src: FUN_6bf8b0
// guess: registration counterpart of FUN_6bf8b0 is not referenced by this function; the constructor is declared only.
class IGameNetBufferHandler { public: virtual ~IGameNetBufferHandler() {} };
template <int kBufferId, class TBuffer> class CGameNetBufferHandler : public IGameNetBufferHandler {
public:
    CGameNetBufferHandler();
    virtual ~CGameNetBufferHandler() { FUN_6bf8b0(FUN_6be050(), kBufferId, this); }
};
class CDACNetBuffer_Debug;
// guess: variable name; the object is .data 0x10af208
static CGameNetBufferHandler<4, CDACNetBuffer_Debug> g_DACNetBuffer_Debug_Handler_10af208;
