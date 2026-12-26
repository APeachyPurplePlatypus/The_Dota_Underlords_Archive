// src: RTTI (.?AVCFlexSceneFileManager@@ in server.dll & client.dll);
//      str "expressions/%s.vfe", "GAME";
//      str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`.
// Authentic /GL LTCG unity group (COMMON.md LTCG rules 1-5):
//   - server.dll:0x9485c0 & client.dll:0x890250 (512 B) CFlexSceneFileManager::FindSceneFile
//   - server.dll:0x963be0 & client.dll:0x895620 (354 B) CUtlRBTree<..., int>::Insert(node, nMode = 0)
// Under /GL + /LTCG, MSVC constant-propagates nMode = 0 from FindSceneFile into Insert,
// omitting the third argument at the call site and emitting the shipped [rsi+rax+4] SIB order.

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlmap.h"
#include "include/utlrbtree_insert_mode.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);
__declspec(dllimport) void V_FixSlashes(char* pname, char separator);
}

const char* VarArgs(const char* format, ...);

struct flexsettinghdr_t;

class IHasLocalToGlobalFlexSettings {
public:
    void EnsureTranslations(const flexsettinghdr_t* pSettinghdr); // src: server.dll:0x3af670
};

class IFileSystemFlex {
public:
    virtual ~IFileSystemFlex() = 0;
    virtual void Unk_01() = 0; virtual void Unk_02() = 0; virtual void Unk_03() = 0; virtual void Unk_04() = 0;
    virtual void Unk_05() = 0; virtual void Unk_06() = 0; virtual void Unk_07() = 0; virtual void Unk_08() = 0;
    virtual void Unk_09() = 0; virtual void Unk_0a() = 0; virtual void Unk_0b() = 0; virtual void Unk_0c() = 0;
    virtual void Unk_0d() = 0; virtual void Unk_0e() = 0; virtual void Unk_0f() = 0; virtual void Unk_10() = 0;
    virtual void Unk_11() = 0; virtual void Unk_12() = 0; virtual void Unk_13() = 0; virtual void Unk_14() = 0;
    virtual void Unk_15() = 0; virtual void Unk_16() = 0; virtual void Unk_17() = 0; virtual void Unk_18() = 0;
    virtual void Unk_19() = 0; virtual void Unk_1a() = 0; virtual void Unk_1b() = 0; virtual void Unk_1c() = 0;
    virtual void Unk_1d() = 0; virtual void Unk_1e() = 0; virtual void Unk_1f() = 0; virtual void Unk_20() = 0;
    virtual void Unk_21() = 0; virtual void Unk_22() = 0; virtual void Unk_23() = 0; virtual void Unk_24() = 0;
    virtual void Unk_25() = 0; virtual void Unk_26() = 0; virtual void Unk_27() = 0; virtual void Unk_28() = 0;
    virtual void Unk_29() = 0; virtual void Unk_2a() = 0; virtual void Unk_2b() = 0; virtual void Unk_2c() = 0;
    virtual void Unk_2d() = 0; virtual void Unk_2e() = 0; virtual void Unk_2f() = 0; virtual void Unk_30() = 0;
    virtual void Unk_31() = 0; virtual void Unk_32() = 0; virtual void Unk_33() = 0; virtual void Unk_34() = 0;
    virtual void Unk_35() = 0; virtual void Unk_36() = 0; virtual void Unk_37() = 0; virtual void Unk_38() = 0;
    virtual void Unk_39() = 0; virtual void Unk_3a() = 0; virtual void Unk_3b() = 0; virtual void Unk_3c() = 0;
    virtual void Unk_3d() = 0; virtual void Unk_3e() = 0; virtual void Unk_3f() = 0; virtual void Unk_40() = 0;
    virtual void Unk_41() = 0; virtual void Unk_42() = 0; virtual void Unk_43() = 0; virtual void Unk_44() = 0;
    virtual void Unk_45() = 0; virtual void Unk_46() = 0; virtual void Unk_47() = 0; virtual void Unk_48() = 0;
    virtual void Unk_49() = 0; virtual void Unk_4a() = 0; virtual void Unk_4b() = 0; virtual void Unk_4c() = 0;
    virtual void Unk_4d() = 0; virtual void Unk_4e() = 0; virtual void Unk_4f() = 0; virtual void Unk_50() = 0;
    virtual void Unk_51() = 0; virtual void Unk_52() = 0; virtual void Unk_53() = 0; virtual void Unk_54() = 0;
    virtual void Unk_55() = 0; virtual void Unk_56() = 0;
    virtual int ReadFileEx(const char* pFileName, const char* pPath, void** ppBuf,
                           bool bNullTerminate, bool bOptimalAlloc, int nMaxBytes,
                           int nStartingByte, void* pfnAlloc) = 0; // slot +0x2b8
};

extern IFileSystemFlex* g_pFullFileSystem;

template <class T, class I = int>
class CFlexSceneFileDict {
public:
    struct Node_t {
        const char* key;
        T elem;
    };
    class CKeyLess {
    public:
        bool (*m_LessFunc)(const char* const&, const char* const&);
        bool operator()(const Node_t& a, const Node_t& b) const {
            return m_LessFunc(a.key, b.key);
        }
    };
    typedef CUtlRBTreeInsertable<Node_t, I, CKeyLess> Tree_t;

    static I InvalidIndex() { return Tree_t::InvalidIndex(); }

    I Find(const char* pName) const {
        Node_t dummy;
        dummy.key = pName;
        if (pName) {
            return m_Elements.Find(dummy);
        }
        return InvalidIndex();
    }

    T& Element(I i) { return m_Elements.Element(i).elem; }

    static char* DuplicateName(const char* pName) {
        if (!pName) {
            return nullptr;
        }
        size_t nLen = static_cast<int>(strlen(pName));
        char* pCopy = static_cast<char*>(g_pMemAlloc->Alloc(nLen + 1));
        return strcpy(pCopy, pName);
    }

    I Insert(const char* pName, const T& element) {
        Node_t node;
        node.key = DuplicateName(pName);
        node.elem = element;
        return m_Elements.Insert(node, 0);
    }

    Tree_t m_Elements;
};

class CFlexSceneFileManager {
public:
    virtual ~CFlexSceneFileManager() = 0;
    void* m_pSystemData08; // +0x08 (IGameSystem / base header)
    CFlexSceneFileDict<const flexsettinghdr_t*, int> m_FileList; // +0x10

    const flexsettinghdr_t* FindSceneFile(IHasLocalToGlobalFlexSettings* pInstance,
                                          const char* filename,
                                          bool allowCreating);
};
static_assert(offsetof(CFlexSceneFileManager, m_FileList) == 0x10, "m_FileList offset");

// server.dll:0x9485c0 & client.dll:0x890250 (512 B)
const flexsettinghdr_t* CFlexSceneFileManager::FindSceneFile(
    IHasLocalToGlobalFlexSettings* pInstance,
    const char* filename,
    bool allowCreating)
{
    char szFileName[260];
    _V_strncpy(szFileName, filename, sizeof(szFileName));
    V_FixSlashes(szFileName, '\\');

    const flexsettinghdr_t* pFile = nullptr;
    int idx = m_FileList.Find(filename);
    if (idx != m_FileList.InvalidIndex()) {
        pFile = m_FileList.Element(idx);
        if (pInstance) {
            pInstance->EnsureTranslations(pFile);
        }
        return pFile;
    }

    if (!allowCreating) {
        return nullptr;
    }

    if (!g_pFullFileSystem->ReadFileEx(
            VarArgs("expressions/%s.vfe", szFileName),
            "GAME",
            (void**)&pFile,
            false,
            true,
            0,
            0,
            nullptr))
    {
        return nullptr;
    }

    m_FileList.Insert(szFileName, pFile);
    if (pInstance) {
        pInstance->EnsureTranslations(pFile);
    }
    return pFile;
}
