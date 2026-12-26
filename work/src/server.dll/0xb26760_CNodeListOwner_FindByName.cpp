// src: guess - walk linked list of wrapper nodes matching object name
#include <stdint.h>

class INamedObject {
public:
    virtual const char* GetName() const = 0;
};

struct ListNode {
    INamedObject* m_pObject;
    uint64_t m_Reserved[10];
    ListNode* m_pNext;
};

struct SearchAnchor {
    uint64_t m_Reserved[2];
    ListNode* m_pNode;
};

extern bool NamesMatch(const char* pszA, const char* pszB);

class CNodeListOwner {
public:
    INamedObject* FindByName(const SearchAnchor* pAfter, const char* pszName);

private:
    uint64_t m_Reserved[0x218 / 8];
    ListNode* m_pHead;
};

INamedObject* CNodeListOwner::FindByName(const SearchAnchor* pAfter, const char* pszName) {
    ListNode* pNode = pAfter ? pAfter->m_pNode->m_pNext : m_pHead;
    while (pNode) {
        INamedObject* pObj = pNode->m_pObject;
        if (NamesMatch(pObj->GetName(), pszName)) {
            return pObj;
        }
        pNode = pNode->m_pNext;
    }
    return nullptr;
}
