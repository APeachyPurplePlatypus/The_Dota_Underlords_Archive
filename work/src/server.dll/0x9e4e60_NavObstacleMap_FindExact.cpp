// src: called in front of a walk over the elements of one key (server.dll:0x9e3e0c)
// server.dll:0x9e4e60 (201 B): first element of a key in a tree that allows equal keys. guess: names
#include "source2/tier1/utlrbtree.h"

struct NavObstacleEntry_t { // guess: names; the search element has these defaults
    explicit NavObstacleEntry_t(const void* pKey) : m_pKey(pKey), m_pUnk08(nullptr), m_flUnk10(-1.0f), m_flUnk14(-1.0f) {}

    const void* m_pKey;
    void* m_pUnk08;
    float m_flUnk10;
    float m_flUnk14;
};

typedef bool (*NavObstacleLess_t)(const NavObstacleEntry_t&, const NavObstacleEntry_t&);

class CNavObstacleTree : public CUtlRBTree<NavObstacleEntry_t, unsigned int, NavObstacleLess_t> {
public:
    int FindFirstOfKey(const void* pKey) const;

private:
    // public SDK tier1/utlrbtree.h FindClosest with k_EGreaterThan
    unsigned int FindNext(const NavObstacleEntry_t& search) const {
        unsigned int iBest = InvalidIndex();
        unsigned int i = Root();
        while (i != InvalidIndex()) {
            if (m_LessFunc(search, Element(i))) {
                iBest = i;
                i = LeftChild(i);
            } else if (m_LessFunc(Element(i), search)) {
                i = RightChild(i);
            } else {
                i = RightChild(i);
            }
        }
        return iBest;
    }
};

// server.dll:0x9e4e60
int CNavObstacleTree::FindFirstOfKey(const void* pKey) const {
    unsigned int i = FindNext(NavObstacleEntry_t(pKey));
    if (i != InvalidIndex() && Element(i).m_pKey == pKey)
        return i;
    return InvalidIndex();
}
