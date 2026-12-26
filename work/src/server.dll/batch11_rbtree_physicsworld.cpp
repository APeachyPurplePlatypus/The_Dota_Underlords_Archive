// src: str "CUtlRBTree<struct CUtlMap<class CUtlStringToken,struct CPhysicsGameSystem::PhysicsWorld_t,unsigned short,...>::Node_t,unsigned short,...>::NewNode"
//      str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h" (line 0x322, CUtlRBTree overflow)
// Targets: server.dll:0x417440 (682 B x2 w/ client.dll:0x2ec110 = 1,364 B)
#include <stdint.h>
#include "source2/tier1/utlrbtree.h"

class CUtlStringToken {
public:
    CUtlStringToken() : m_nHashCode(0) {}
    uint32_t m_nHashCode;
};

struct CPhysicsGameSystem {
    struct PhysicsWorld_t {
        virtual ~PhysicsWorld_t() {} // +0x00 (vptr at node+0x10)
        void* m_pField08;            // +0x08
        void* m_pField10;            // +0x10
        bool m_bField18;             // +0x18

        PhysicsWorld_t() : m_pField08(nullptr), m_pField10(nullptr), m_bField18(false) {}
        PhysicsWorld_t(const PhysicsWorld_t& o)
            : m_pField08(o.m_pField08), m_pField10(o.m_pField10), m_bField18(o.m_bField18) {}
    };
};
static_assert(sizeof(CPhysicsGameSystem::PhysicsWorld_t) == 0x20, "PhysicsWorld_t size");

template <typename K, typename T, typename I = unsigned short, typename LessFunc_t = bool (*)(const K&, const K&)>
class CUtlMap {
public:
    struct Node_t {
        K key;
        T elem;
    };
    class CKeyLess {
    public:
        CKeyLess(const LessFunc_t& lessFunc) : m_LessFunc(lessFunc) {}
        bool operator()(const Node_t& left, const Node_t& right) const { return m_LessFunc(left.key, right.key); }
        LessFunc_t m_LessFunc;
    };
};

typedef CUtlMap<CUtlStringToken, CPhysicsGameSystem::PhysicsWorld_t, unsigned short, bool (*)(const CUtlStringToken&, const CUtlStringToken&)> PhysicsWorldMap_t;
template unsigned short CUtlRBTree<PhysicsWorldMap_t::Node_t, unsigned short, PhysicsWorldMap_t::CKeyLess, CUtlMemory<UtlRBTreeNode_t<PhysicsWorldMap_t::Node_t, unsigned short>, unsigned short> >::NewNode(const PhysicsWorldMap_t::Node_t*);
