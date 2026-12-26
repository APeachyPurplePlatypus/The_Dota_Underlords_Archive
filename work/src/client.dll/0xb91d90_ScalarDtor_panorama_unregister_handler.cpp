// src: RTTI panorama::CDebugStyleAnimation scalar deleting destructor (unregisters its event handler from the UI engine, then base destructor)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
namespace panorama {
struct CPanelSymbol { unsigned short m_Index; CPanelSymbol(const CPanelSymbol& o) : m_Index(o.m_Index) {} };
struct CUtlAbstractDelegate { void* m_pObject; void* m_pfnMethod; };
template <typename T> struct CUtlDelegate;
template <> struct CUtlDelegate<void()> { void* m_pObject; void* m_pfnMethod; CUtlDelegate(void* o, void* f) : m_pObject(o), m_pfnMethod(f) {} CUtlDelegate(const CUtlDelegate& r) : m_pObject(r.m_pObject), m_pfnMethod(r.m_pfnMethod) {} };
class IUIEngine { public:
  virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
  virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
  virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
  virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
  virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
  virtual void UnregisterEventHandler(CPanelSymbol, CUtlDelegate<void()>); // slot 46 (+0x170)
};
}
extern panorama::IUIEngine* g_pUIEngine;
extern panorama::CPanelSymbol g_sym_b91d90;
namespace panorama {
class CPanel2D { public: virtual ~CPanel2D(); uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; };
class CDebugStyleAnimation : public CPanel2D { public: CDebugStyleAnimation();
public:
    uint64_t unk30; uint64_t unk38; uint64_t unk40;
    void OnEvent_b91d90();
    virtual ~CDebugStyleAnimation() {
        if (g_pUIEngine) {
            union { void (CDebugStyleAnimation::*m)(); void* p; } u; u.m = &CDebugStyleAnimation::OnEvent_b91d90;
            g_pUIEngine->UnregisterEventHandler(g_sym_b91d90, CUtlDelegate<void()>(this, u.p));
        }
    }
};
CDebugStyleAnimation::CDebugStyleAnimation() {}
}
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(panorama::CPanel2D) == 48, "CPanel2D size");
static_assert(sizeof(panorama::CDebugStyleAnimation) == 72, "CDebugStyleAnimation size");
