// src: RTTI - GCSDK::COutputToEmitGroup wrapper (client.dll:0xa9f120, 36 B)
#include <stdint.h>

namespace GCSDK {

class IOutputFunctor {
public:
    virtual void Execute() = 0;
};

class COutputToEmitGroup : public IOutputFunctor {
public:
    explicit COutputToEmitGroup(void* pEmitGroup) : m_pEmitGroup(pEmitGroup) {}
    virtual void Execute() override;

    void* m_pEmitGroup;
};

class CEmitRunner {
public:
    void Run(const IOutputFunctor& fn);
    void EmitToGroup(void* pEmitGroup);
};

void CEmitRunner::EmitToGroup(void* pEmitGroup) {
    COutputToEmitGroup output(pEmitGroup);
    Run(output);
}

} // namespace GCSDK
