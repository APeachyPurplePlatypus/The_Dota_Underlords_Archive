// src: RTTI CDebugVisualizerAbsTime scalar deleting destructor, deregisters from a global interface then base vptr (generated w38_sdd2)
#include <stddef.h>
void operator delete(void*, size_t);
class IGlobalSvc { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void Unregister(void*); };
extern IGlobalSvc* g_pSvc_aff420;
struct IDebugVisualizer { virtual ~IDebugVisualizer() {} };
class CDebugVisualizerAbsTime : public IDebugVisualizer { public: CDebugVisualizerAbsTime(); public: void* m_p8; 
    virtual ~CDebugVisualizerAbsTime() { g_pSvc_aff420->Unregister(m_p8); } };
CDebugVisualizerAbsTime::CDebugVisualizerAbsTime() {}
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CDebugVisualizerAbsTime) == 16, "CDebugVisualizerAbsTime size");
static_assert(offsetof(CDebugVisualizerAbsTime, m_p8) == 8, "CDebugVisualizerAbsTime::m_p8");
