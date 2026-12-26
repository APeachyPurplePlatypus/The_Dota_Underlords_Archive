#pragma once
// src: public Source SDK game/shared/util_shared.h (DECLARE_AUTO_LIST / IMPLEMENT_AUTO_LIST): a class keeps a static
//      CUtlVector of its live instances; the interface constructor adds, the destructor removes.
//      Shipped users: IPointHintUiAutoList (server.dll:0x0a0440 / client.dll:0x084300 destructors, vectors at
//      server.dll:0x126f1e8 / client.dll:0x11440f8), IPointHintUIHighlightModelAutoList (client.dll:0x082c90,
//      vector at client.dll:0x11440e0).

#include "tier1/utlvector.h"

#define DECLARE_AUTO_LIST(interfaceName) \
    class interfaceName; \
    class interfaceName { \
    public: \
        interfaceName(bool bAutoAdd = true); \
        virtual ~interfaceName(); \
        static void AddToAutoList(interfaceName* pElement) { m_##interfaceName##AutoList.AddToTail(pElement); } \
        static void RemoveFromAutoList(interfaceName* pElement) { m_##interfaceName##AutoList.FindAndFastRemove(pElement); } \
        static const CUtlVector<interfaceName*>& AutoList(void) { return m_##interfaceName##AutoList; } \
    private: \
        static CUtlVector<interfaceName*> m_##interfaceName##AutoList; \
    };

#define IMPLEMENT_AUTO_LIST(interfaceName) \
    CUtlVector<class interfaceName*> interfaceName::m_##interfaceName##AutoList; \
    interfaceName::interfaceName(bool bAutoAdd) { \
        if (bAutoAdd) { \
            AddToAutoList(this); \
        } \
    } \
    interfaceName::~interfaceName() { RemoveFromAutoList(this); }
