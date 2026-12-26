// src: guess - dispatches via global interface slot 21 and sub-interface slot 1 (client.dll:0x160140, 77 B)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

class ISubDispatch_View {
public:
    virtual void v0();
    virtual void Dispatch(void* pTarget, uint8_t nMode, float flA, float flB, float flC); // slot 1 (+0x8)
};

class IRootDispatch_View {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
    virtual ISubDispatch_View* GetSubInterface(); // slot 21 (+0xa8)
};

extern IRootDispatch_View* g_pRootDispatch;

bool DispatchPanelAction(void* pUnused, void* pTarget) {
    g_pRootDispatch->GetSubInterface()->Dispatch(pTarget, 2, 1.0f, 0.5f, 1.0f);
    return true;
}
