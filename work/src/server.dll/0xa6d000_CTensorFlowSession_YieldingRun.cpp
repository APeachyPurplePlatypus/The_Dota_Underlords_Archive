// src: RTTI CTensorFlowSession (vtable server.dll:0xfb1310); str "TF Thread stall, for session %s!\n", "TF Error: %s\n";
//      imp:tier0.dll!CreateSimpleThread, ReleaseThreadHandle, Plat_FloatTime, Msg, g_pMemAlloc.
//      server.dll:0xa6d000 CTensorFlowSession::YieldingRun (308 B, 5 chained chunks, /GL LTCG with TensorFlowRunThreadFunc 0xa6d140)

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"
#include "source2/tier0_threadtools.h"
#include "source2/tier1/cojob.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

extern "C" {
__declspec(dllimport) void Msg(const char* pMsg, ...);
__declspec(dllimport) double Plat_FloatTime();

typedef void* ThreadHandle_t;
typedef uint32_t (*ThreadFunc_t)(void* pParam);
__declspec(dllimport) ThreadHandle_t CreateSimpleThread(
    ThreadFunc_t fn,
    void* pParam,
    unsigned int nStackSize = 0,
    int nPriority = 0,
    bool bCreateSuspended = false,
    const char* pszName = nullptr,
    void* pAffinity = nullptr);
__declspec(dllimport) void ReleaseThreadHandle(ThreadHandle_t hThread);
}

// public tensorflow/c/c_api.h
struct TF_Session;
struct TF_Status;
struct TF_Graph;
struct TF_Operation;
struct TF_Tensor;

struct TF_Output {
    TF_Operation* oper;
    int index;
};

class CTensorFlowSession {
public:
    virtual bool SetInput(const char* pszName, const float* pData, uint32_t nCount); // slot 0: server.dll:0xa6c9e0
    virtual bool SetOutput(const char* pszName, float* pData, uint32_t nCount);      // slot 1: server.dll:0xa6cc20
    virtual bool Run();                                                              // slot 2: server.dll:0xa6cf00
    virtual const char* GetError();                                                  // slot 3: server.dll:0xa6d190
    virtual bool YieldingRun();                                                      // slot 4: server.dll:0xa6d000
    virtual bool IsRunning();                                                        // slot 5: server.dll:0xa6c6e0
    virtual ~CTensorFlowSession();                                                   // slot 6: server.dll:0xa6c6f0

    bool m_bRunning;                          // +0x08
    TF_Session* m_pSession;                   // +0x10
    TF_Status* m_pStatus;                     // +0x18
    TF_Graph* m_pGraph;                       // +0x20
    CUtlVector<TF_Output> m_Inputs;           // +0x28
    CUtlVector<TF_Tensor*> m_InputTensors;    // +0x40
    CUtlVector<TF_Output> m_Outputs;          // +0x58
    CUtlVector<TF_Tensor*> m_OutputTensors;   // +0x70
    CUtlVector<void*> m_OutputBuffers;        // +0x88
    CUtlString m_strModelPath;                // +0xa0
};
static_assert(offsetof(CTensorFlowSession, m_strModelPath) == 0xa0, "m_strModelPath");

struct TensorFlowRunThreadParam_t {
    CTensorFlowSession* m_pSession;
    CInterlockedIntT<int> m_bDone;
};
static_assert(sizeof(TensorFlowRunThreadParam_t) == 0x10, "TensorFlowRunThreadParam_t size");

// server.dll:0xa6d140 (66 B, exact-refs)
static uint32_t TensorFlowRunThreadFunc(void* pData) {
    TensorFlowRunThreadParam_t* pParam = static_cast<TensorFlowRunThreadParam_t*>(pData);
    if (!pParam->m_pSession->Run()) {
        Msg("TF Error: %s\n", pParam->m_pSession->GetError());
    }
    pParam->m_bDone = 1;
    return 0;
}

// server.dll:0xa6d000 (308 B, 5 chained chunks)
bool CTensorFlowSession::YieldingRun() {
    if (m_bRunning) {
        return false;
    }

    m_bRunning = true;
    TensorFlowRunThreadParam_t* pParam = new TensorFlowRunThreadParam_t();
    pParam->m_pSession = this;
    pParam->m_bDone = 0;

    ThreadHandle_t hThread = CreateSimpleThread(TensorFlowRunThreadFunc, pParam);
    bool bResult;
    if (!hThread) {
        bResult = false;
    } else {
        double flStartTime = Plat_FloatTime();
        while (pParam->m_bDone == 0) {
            g_pJobCur->BYieldingWaitOneFrame();
            if (Plat_FloatTime() - flStartTime > 10.0) {
                Msg("TF Thread stall, for session %s!\n", m_strModelPath.Get());
            }
        }
        ReleaseThreadHandle(hThread);
        m_bRunning = false;
        bResult = true;
    }

    delete pParam;
    return bResult;
}
