// src: str `C:\buildworker\dac_rel_win64\build\src\public\ordered_constructor.h` (line 0x532,
//      "COrderedConstructor_Create<class COrderedInitShutdownRefWrapper<...>>::AddRef",
//      "Ordered constructor wrapped type has no default constructor...");
//      host.dll:0x1edee0, server.dll:0x993010, client.dll:0x8d8c70 (574B, 3-DLL shared).
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#include <intrin.h>
#include <string.h>
#include "source2/tier1/tier1_ordered_constructor.h"

static COrderedConstructorState s_OrderedCtorState;

void OrderedConstructor_AddRef() {
    long nVal = _InterlockedIncrement(&s_OrderedCtorState.m_nFlags);
    while (nVal < 0) {
        _mm_pause();
        nVal = s_OrderedCtorState.m_nFlags;
    }
    if ((nVal & 0x02000000) == 0) {
        while (_InterlockedOr(&s_OrderedCtorState.m_nFlags, static_cast<long>(0x80000000u)) < 0) {
            continue;
        }
        if ((s_OrderedCtorState.m_nFlags & 0x02000000) == 0) {
            _InterlockedOr(&s_OrderedCtorState.m_nFlags, 0x20000000);
            OrderedConstructor_InstallCrtHandlers(&s_OrderedCtorState);
            if ((s_OrderedCtorState.m_nFlags & 0x20000000) != 0) {
                UTL_ERROR(
                    "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\ordered_constructor.h",
                    0x532,
                    "COrderedConstructor_Create<class COrderedInitShutdownRefWrapper<&void __cdecl EarlyInit_Common(bool,class COrderedConstructor_DependencyManagement<void> &)>,class CResolveOrderedFunc<class COrderedInitShutdownRefWrapper<&void __cdecl EarlyInit_Common(bool,class COrderedConstructor_DependencyManagement<void> &)>,&void __cdecl _ORDERED_INIT_SHUTDOWN_WRAPPER_RESOLVEFUNC<&void __cdecl EarlyInit_Common(bool,class COrderedConstructor_DependencyManagement<void> &)>(class COrderedConstructor_DependencyManagement<class COrderedInitShutdownRefWrapper<&void __cdecl EarlyInit_Common(bool,class COrderedConstructor_DependencyManagement<void> &)> > &)>,0>::AddRef",
                    "Ordered constructor wrapped type has no default constructor.\n\tYou must construct it with ORDERED_CONSTRUCT macro in the dependency resolution function.\n");
            }
            _InterlockedOr(&s_OrderedCtorState.m_nFlags, 0x02000000);
        }
        _InterlockedAnd(&s_OrderedCtorState.m_nFlags, 0x7fffffff);
    }
    if ((_InterlockedOr(&s_OrderedCtorState.m_nFlags, 0x04000000) & 0x04000000) != 0) {
        if ((_InterlockedDecrement(&s_OrderedCtorState.m_nFlags) & 0x01ffffff) == 0) {
            while (_InterlockedOr(&s_OrderedCtorState.m_nFlags, static_cast<long>(0x80000000u)) < 0) {
                continue;
            }
            if ((s_OrderedCtorState.m_nFlags & 0x01ffffff) == 0 && (s_OrderedCtorState.m_nFlags & 0x02000000)) {
                _InterlockedAnd(&s_OrderedCtorState.m_nFlags, ~0x02000000);
                OrderedConstructor_RunShutdownHook();
                for (COrderedDestructorNode* p = s_OrderedCtorState.m_List.m_pTail; p != nullptr; p = p->m_pNext) {
                    p->m_pfnDtor(p->m_pObj);
                }
                memset(&s_OrderedCtorState.m_List, 0, sizeof(s_OrderedCtorState.m_List));
            }
            _InterlockedAnd(&s_OrderedCtorState.m_nFlags, 0x7fffffff);
        }
    }
}
