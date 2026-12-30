#pragma once
// src: public Source SDK tier1/utldict.h (string-keyed dictionary over CUtlMap, as in the tree type name
//      `CUtlRBTree<CUtlMap<const char*,..>::Node_t,..>` of host.dll:0x2cbbc0); shipped use: the time zoom lookup of
//      CChoreoScene, client.dll:0xa3a10c (destructor) and 0xa3c730 (insertion, 0x20-byte nodes).
// Do not include together with tier1/tier1_utldict_ops.h: that older header declares its own CUtlDict.
#include <string.h>
#include "utlmap.h"

template <class T, class I = int>
class CUtlDict {
public:
    typedef CUtlMap<const char*, T, I> DictElementMap_t;

    ~CUtlDict() { Purge(); }

    // Both are only declared; a source that needs a body writes the loop over the keys itself.
    void Purge();     // src: server.dll:0xa583b0 for <int, unsigned short>, client.dll:0x851f50 (frees every key, then purges the tree)
    void RemoveAll(); // src: server.dll:0xa58060 for <int, unsigned short> (frees every key, then empties the tree)
    void PurgeAndDeleteElements();

    unsigned int Count() const { return m_Elements.Count(); } // public SDK
    static I InvalidIndex() { return DictElementMap_t::InvalidIndex(); }
    bool IsValidIndex(I i) const { return m_Elements.IsValidIndex(i); }

    // src: public SDK; expanded in server.dll:0x9b96c0
    I Find(const char* pName) const { return pName ? m_Elements.FindKey(pName) : InvalidIndex(); }
    // src: public SDK; expanded in client.dll:0x5cb1c0
    I First() const { return m_Elements.FirstInorder(); }
    I Next(I i) const { return m_Elements.NextInorder(i); }
    T& operator[](I i) { return m_Elements.Element(i); }
    const char* GetElementName(I i) const { return m_Elements.Key(i); } // public SDK; expanded in server.dll:0xa57bc0
    void RemoveAt(I i) {
        g_pMemAlloc->Free(const_cast<char*>(m_Elements.Key(i)));
        m_Elements.RemoveAt(i);
    }
    I Insert(const char* pName, const T& element) { return m_Elements.Insert(DuplicateName(pName), element); }
    // guess: name; client.dll:0x7055c1 calls the insertion that does not test for an equal key (0x94bac0)
    I InsertWithDupes(const char* pName, const T& element) { return m_Elements.InsertWithDupes(DuplicateName(pName), element); }
    // src: public SDK 1-arg Insert(pName) pattern with duplicate-allowing tree insertion (client.dll:0x81e050)
    I InsertWithDupes(const char* pName) { return m_Elements.InsertWithDupes(DuplicateName(pName)); }

    DictElementMap_t m_Elements;

private:
    // public SDK strdup; a null name stays null
    static char* DuplicateName(const char* pName) {
        if (!pName) {
            return nullptr;
        }
        size_t nLen = static_cast<int>(strlen(pName));
        char* pCopy = static_cast<char*>(g_pMemAlloc->Alloc(nLen + 1));
        return strcpy(pCopy, pName);
    }
};

// src: public Source SDK tier1/utldict.h (loop); server.dll:0xbd7590, client.dll:0xbf4d70 for <ResponseGroup*, short>. The public
//      text ends with RemoveAll(); the shipped one frees the nodes too (server.dll:0xbd7490).
template <class T, class I>
void CUtlDict<T, I>::PurgeAndDeleteElements() {
    I index = m_Elements.FirstInorder();
    while (index != m_Elements.InvalidIndex()) {
        g_pMemAlloc->Free(const_cast<char*>(m_Elements.Key(index)));
        delete m_Elements[index];
        index = m_Elements.NextInorder(index);
    }
    m_Elements.Purge();
}
