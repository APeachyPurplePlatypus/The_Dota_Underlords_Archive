// client.dll:0x5daf20 (301 B): PropBreakableCreateAll — break a prop immediately or defer to physics queue.
// src: public Source SDK 2013 game/shared/props_shared.cpp (PropBreakableCreateAll); RTTI .?AVCPropsBreakableSystem@@
#include "source2/props_breakable_system.h"
#include "source2/studio_hdr.h"

extern template CUtlVector<PropBreakEvent_t>::~CUtlVector(); // src: client.dll:0x5dd5e0

inline const CModel* ModelFromHandle(const CWeakHandle<InfoForResourceTypeCModel>& hModel) { // src: guess - model binding deref
    return *reinterpret_cast<CModel* const*>(hModel.m_pBinding);
}

void PropBreakableCreateAll(CWeakHandle<InfoForResourceTypeCModel> hModel, IPhysAggregateInstance* pPhysics, const breakablepropparams_t& params,
                            CBaseEntity* pEntity, int nPrecomputedBreakableCount) {
    if (!hModel.m_pBinding || !ModelFromHandle(hModel)->HasPhysicsData())
        return;

    if (!g_DeferredBreakableSystems.m_bDeferred) {
        CPropsBreakableSystem system;
        system.Add(hModel, pPhysics, params, pEntity, nPrecomputedBreakableCount);
        system.ProcessQueue();
    } else {
        IBreakableSystem*& pProps = g_DeferredBreakableSystems.m_pProps;
        if (!pProps)
            pProps = new CPropsBreakableSystem;
        static_cast<CPropsBreakableSystem*>(pProps)->Add(hModel, pPhysics, params, pEntity, nPrecomputedBreakableCount);
    }
}
