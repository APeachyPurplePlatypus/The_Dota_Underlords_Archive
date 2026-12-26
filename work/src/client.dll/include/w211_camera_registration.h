#pragma once
// src: str "camera_simple" / "camera_baseanimating" / "camera_free" / "camera_noclip" / "camera_track2";
//      disasm client.dll:0x0464a0, 0x045e20, 0x045fb0, 0x046310, 0x0392d0 (camera name/factory registration
//      dynamic initializers, 391-399 B each).
//      RTTI .?AVCSimpleCamera@@, .?AVCBaseAnimatingCamera@@, .?AVCFreeCamera@@, .?AVCNoClipCamera@@,
//      .?AVCDACTrack2Camera@@, .?AVICamera@@, .?AVICameraManager@@ (factory vtables: client.dll:0x816a20 ->
//      CSimpleCamera, 0x811580 -> CBaseAnimatingCamera, 0x8118c0 -> CFreeCamera, 0x8169c0 -> CNoClipCamera,
//      0x6cd9a0 -> CDACTrack2Camera).
//      str "CUtlRBTree<struct CUtlMap<K,V,I,L>::Node_t,I,class CUtlMap<K,V,I,L>::CKeyLess,class CUtlMemory<...> >::NewNode"
//      (public/tier1/utlmap.h keeps a CUtlRBTree<Node_t, I, CKeyLess>).
//
// Both registries are function-local statics (thread-safe guards at client.dll:0x119cf20 / 0x119cf58):
//   name -> camera type: CUtlDict<int, int> (CaseInsensitiveStringLessFunc client.dll:0x2f70e0, int index,
//                        keys duplicated on insert), tree insert client.dll:0x835b50
//   camera type -> factory: CUtlMap<int, CameraFactoryFn_t> (DefLessFunc(int) client.dll:0xb8a40,
//                        unsigned short index), tree insert client.dll:0x835150
//
// The shared frozen source2/tier1/utlrbtree.h declares CUtlRBTree without the less-function constructor or
// Insert, so the tier1 container subset used here is declared below (same names and layout as public/tier1);
// this header does not include the shared tier1 container headers.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "../../../include/source2/tier0_memalloc.h"

// ---- public/tier1/utlmemory.h (subset) ----
// The frozen source2/tier1/utlmemory.h only has the zero-initialising default constructor; with it the
// int-indexed dictionary tree initialises in a different store order (first difference at client.dll:0x045fb0
// +0x46). The (growSize, initSize) constructor below goes through Init(), which sets the grow size before the
// allocation count as public tier1 CUtlMemory::Init does; the shipped initialisers need that order.
template <class T, class I = int>
class CUtlMemory {
public:
    class Iterator_t {
    public:
        Iterator_t(I i) : index(i) {}
        I index;
    };

    CUtlMemory(int nGrowSize = 0, int nInitAllocationCount = 0) : m_pMemory(0), m_nAllocationCount(0), m_nGrowSize(0) {
        Init(nGrowSize, nInitAllocationCount);
    }
    ~CUtlMemory() { Purge(); }

    void Init(int nGrowSize, int nInitSize) {
        m_nGrowSize = nGrowSize;
        m_nAllocationCount = nInitSize;
        if (m_nAllocationCount) {
            m_pMemory = (T*)g_pMemAlloc->Alloc(m_nAllocationCount * sizeof(T));
        }
    }
    void Purge();

    static I InvalidIndex() { return (I)-1; }
    Iterator_t InvalidIterator() const { return Iterator_t(InvalidIndex()); }
    T* Base() { return m_pMemory; }

protected:
    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;
};

// ---- public/tier1/utlrbtree.h (subset) ----
template <class I>
struct UtlRBTreeLinks_t {
    I m_Left;
    I m_Right;
    I m_Parent;
    I m_Tag;
};

template <class T, class I>
struct UtlRBTreeNode_t : public UtlRBTreeLinks_t<I> {
    T m_Data;
};

template <typename T>
class CDefOps {
public:
    static bool LessFunc(const T& lhs, const T& rhs) { return (lhs < rhs); }
};

#define DefLessFunc(type) CDefOps<type>::LessFunc

template <class T, class I = unsigned short, typename L = bool (*)(const T&, const T&),
          class M = CUtlMemory<UtlRBTreeNode_t<T, I>, I> >
class CUtlRBTree {
public:
    typedef L LessFunc_t;
    typedef UtlRBTreeNode_t<T, I> Node_t;
    typedef typename M::Iterator_t ElemIterator_t;

    explicit CUtlRBTree(const LessFunc_t& lessfunc)
        : m_LessFunc(lessfunc),
          m_Elements(0, 0),
          m_Root(InvalidIndex()),
          m_NumElements(0),
          m_FirstFree(InvalidIndex()),
          m_LastAlloc(m_Elements.InvalidIterator()) {
        ResetDbgInfo();
    }
    ~CUtlRBTree() { Purge(); }

    static I InvalidIndex() { return (I)M::InvalidIndex(); }

    I Insert(const T& insert);
    void Purge();

protected:
    void ResetDbgInfo() { m_pElements = (Node_t*)m_Elements.Base(); }

    L m_LessFunc;
    M m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    ElemIterator_t m_LastAlloc;
    Node_t* m_pElements;
};

// ---- public/tier1/utlmap.h (subset) ----
template <typename K, typename T, typename I = unsigned short, typename LessFunc_t = bool (*)(const K&, const K&)>
class CUtlMap {
public:
    typedef K KeyType_t;
    typedef T ElemType_t;
    typedef I IndexType_t;

    explicit CUtlMap(LessFunc_t lessfunc) : m_Tree(CKeyLess(lessfunc)) {}

    I Insert(const KeyType_t& key, const ElemType_t& insert) {
        Node_t node;
        node.key = key;
        node.elem = insert;
        return m_Tree.Insert(node);
    }

    struct Node_t {
        KeyType_t key;
        ElemType_t elem;
    };

    class CKeyLess {
    public:
        CKeyLess(const LessFunc_t& lessFunc) : m_LessFunc(lessFunc) {}
        bool operator()(const Node_t& left, const Node_t& right) const { return m_LessFunc(left.key, right.key); }
        LessFunc_t m_LessFunc;
    };

    typedef CUtlRBTree<Node_t, I, CKeyLess> CTree;

protected:
    CTree m_Tree;
};

// ---- public/tier1/utlrbtree.h / strtools string less functions ----
bool CaseInsensitiveStringLessFunc(const char* const& lhs, const char* const& rhs); // src: client.dll:0x2f70e0

// ---- public/tier1/utldict.h (subset: the default case-insensitive dictionary) ----
template <class T, class I = int>
class CUtlDict {
public:
    typedef CUtlMap<const char*, T, I> DictElementMap_t;

    CUtlDict() : m_Elements(CaseInsensitiveStringLessFunc) {}

    I Insert(const char* pName, const T& element) { return m_Elements.Insert(DictStrDup(pName), element); }

private:
    // The dictionary owns a heap copy of every key: Alloc(len + 1) and a byte copy up to the terminator,
    // inlined in the shipped callers. guess: written as a copy loop (the strcpy intrinsic re-materialises the
    // source pointer after the Alloc call; the shipped code keeps it in rbx across the call).
    static char* DictStrDup(const char* pName) {
        size_t nLen = strlen(pName);
        char* pCopy = new char[nLen + 1];
        char* pDest = pCopy;
        while ((*pDest++ = *pName++) != '\0') {
        }
        return pCopy;
    }

    DictElementMap_t m_Elements;
};

// ---- client camera system ----
class ICamera;        // src: RTTI .?AVICamera@@
class ICameraManager; // src: RTTI .?AVICameraManager@@

// guess: factory argument; the factories store it at camera +0x20 (client.dll:0x816a20 / 0x811580 / 0x6cd9a0)
typedef ICamera* (*CameraFactoryFn_t)(ICameraManager* pManager);

// One instantiation per camera class (client.dll:0x816a20, 0x811580, 0x8118c0, 0x8169c0, 0x6cd9a0:
// g_pMemAlloc->Alloc(sizeof(T)) + T's constructor taking the factory argument).
// guess: factory template name
template <class T>
ICamera* CreateCamera(ICameraManager* pManager);

// guess: accessor name (non-virtual, no symbol); the static is shared by all five initializers (guard 0x119cf20)
inline CUtlDict<int, int>& CameraTypeDictionary() {
    static CUtlDict<int, int> s_CameraTypes;
    return s_CameraTypes;
}

// guess: accessor name (guard client.dll:0x119cf58)
inline CUtlMap<int, CameraFactoryFn_t>& CameraFactoryMap() {
    static CUtlMap<int, CameraFactoryFn_t> s_CameraFactories(DefLessFunc(int));
    return s_CameraFactories;
}

// guess: registration helper and macro names (no RTTI, no strings); the shape -- one static object per camera
// whose constructor fills both registries -- is what the five initializers show.
class CCameraRegistration {
public:
    CCameraRegistration(const char* pszName, int nCameraType, CameraFactoryFn_t pfnFactory) {
        CameraTypeDictionary().Insert(pszName, nCameraType);
        CameraFactoryMap().Insert(nCameraType, pfnFactory);
    }
};

#define LINK_CAMERA_TO_CLASS(mapName, cameraType, className) \
    static CCameraRegistration g_CameraRegistration_##mapName(#mapName, cameraType, &CreateCamera<className>);
