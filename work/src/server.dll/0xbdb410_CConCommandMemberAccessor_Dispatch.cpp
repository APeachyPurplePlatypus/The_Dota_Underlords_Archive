// Compiler: MSVC 14.16 (--toolset 14.16)
// src: RTTI ?$CConCommandMemberAccessor@VCLoopModeGame@@ (server.dll:0xbdb410, client.dll:0xbf9b70) - command dispatch thunk
#include <stdint.h>
struct CCommandContext;
struct CCommand { int m_nArgc; };
class ICommandCallback { public: virtual int Dispatch(CCommandContext* pCtx, CCommand* pArgs); };
typedef void (*FnCommandCallback)(CCommandContext* pCtx, CCommand* pArgs);
struct CCommandInfo {
    uint64_t unk0; uint64_t unk8; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28;
    union { ICommandCallback* m_pCallback; FnCommandCallback m_pfn; };
    uint32_t m_nFlags;
};
class CConCommandBase { public: CCommandInfo* unk8; CCommandInfo* unk10; CCommandInfo* unk18; CCommandInfo* unk20; CCommandInfo* unk28; CCommandInfo* unk30; CCommandInfo* unk38; CCommandInfo* unk40; CCommandInfo* unk48; CCommandInfo* unk50; CCommandInfo* unk58; CCommandInfo* m_pInfo; };
template <class T> class CConCommandMemberAccessor : public CConCommandBase {
public:
    int Dispatch(CCommandContext* pCtx, CCommand* pArgs) {
        CCommandInfo* pInfo = m_pInfo;
        if (pInfo->m_nFlags & 2) {
            ICommandCallback* pCb = pInfo->m_pCallback;
            if (pCb) return pCb->Dispatch(pCtx, pArgs);
            return 0;
        }
        FnCommandCallback pfn = pInfo->m_pfn;
        if (!pfn) return 0;
        pfn(pCtx, pArgs);
        return pArgs->m_nArgc;
    }
};
class CLoopModeGame;
template class CConCommandMemberAccessor<CLoopModeGame>;
