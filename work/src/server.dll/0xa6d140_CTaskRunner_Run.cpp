// src: str ("TF Error: %s\n", tier0.dll!Msg), server.dll:0xa6d140 (66 B)
#include <atomic>
#include <cstdint>

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);

class ITaskItem_a6d140 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Execute();           // +0x10
    virtual const char* GetError();   // +0x18
};

struct CTaskRunner_a6d140 {
    ITaskItem_a6d140* m_pTask;
    std::atomic<int32_t> m_nCompleted;

    int32_t Run();
};

int32_t CTaskRunner_a6d140::Run() {
    if (!m_pTask->Execute()) {
        Msg("TF Error: %s\n", m_pTask->GetError());
    }
    m_nCompleted.store(1);
    (void)m_nCompleted.load(std::memory_order_relaxed);
    return 0;
}
