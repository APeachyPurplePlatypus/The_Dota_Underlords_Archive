// src: server.dll:0x94840, dynamic initialiser of the pointer at 0x125a168: `new` (0x993470) of a priority queue of
//      0x20 bytes with grow size 0x1000 and the less function 0xbbabd0. Users: str
//      "CNavBreadthFirstSearch:BreadthFirstSearchCore" (0xa3be20), 0xbb9070. Area game.
#include "source2/tier1/utlpriorityqueue.h"

void* operator new(size_t nSize); // src: server.dll:0x993470

class CNavArea;
class CNavMesh;

// guess: names. 0xbb90b0 drops the area pointer of an entry whose mesh is not the present one.
struct NavSearchNode_t {
    CNavArea* m_pArea;   // +0x00
    CNavMesh* m_pMesh;   // +0x08
    float m_flCost;      // +0x10
    uint32_t m_nData[3]; // +0x14 guess: use not known; copied with the entry
};
static_assert(sizeof(NavSearchNode_t) == 0x20, "NavSearchNode_t size"); // 0xa3bf1e `shl rax, 5`

// The least cost is the head of the queue.
bool NavSearchNodeLess(const NavSearchNode_t& left, const NavSearchNode_t& right); // src: server.dll:0xbbabd0

typedef CUtlPriorityQueue<NavSearchNode_t> NavSearchQueue_t;
static_assert(sizeof(NavSearchQueue_t) == 0x20, "NavSearchQueue_t size");

// guess: name and shape (an owner with one pointer; the exit handler 0xc4a2e0 deletes the queue and clears the pointer).
class CNavSearchQueuePtr {
public:
    explicit CNavSearchQueuePtr(NavSearchQueue_t* pQueue) : m_pQueue(pQueue) {}
    ~CNavSearchQueuePtr() {
        if (m_pQueue) {
            delete m_pQueue;
            m_pQueue = nullptr;
        }
    }

private:
    NavSearchQueue_t* m_pQueue;
};

CNavSearchQueuePtr g_pNavSearchQueue(new NavSearchQueue_t(0x1000, 0, &NavSearchNodeLess)); // server.dll:0x125a168
