// src: str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h" and shipped NewNode __FUNCTION__ strings:
//      client.dll:0x1268f0 (362 B) CUtlMap<const CSchemaClassInfo*, CUtlVector<CEventDispatcher_Base::EventListenerInfo_t>, unsigned int>::CTree::InsertAllowDuplicates (NewNode 0x129430)
//      client.dll:0x71e4f0 (332 B) CUtlMap<ParticleIndex_t, CUtlVector<CGameParticleQueuedMessage>*, short, CDefLess<ParticleIndex_t>>::CTree::InsertAllowDuplicates (NewNode 0x729e50)
//      client.dll:0x8519b0 (378 B) CUtlRBTree<int, unsigned short>::InsertAllowDuplicates (NewNode 0x8534c0)
#include <stdint.h>

#include "source2/particle_index.h"
#include "source2/tier1/eventdispatcher.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlvector.h"

class CGameParticleQueuedMessage;

using SchemaClassPtrLess_t = bool (*)(const CSchemaClassInfo* const&, const CSchemaClassInfo* const&);
using EventListenerMap_t =
    CUtlMap<const CSchemaClassInfo*, CUtlVector<CEventDispatcher_Base::EventListenerInfo_t>, unsigned int,
            SchemaClassPtrLess_t>;
using EventListenerTree_t = EventListenerMap_t::CTree;

using ParticleQueuedMsgMap_t =
    CUtlMap<ParticleIndex_t, CUtlVector<CGameParticleQueuedMessage>*, short, CDefLess<ParticleIndex_t>>;
using ParticleQueuedMsgTree_t = ParticleQueuedMsgMap_t::CTree;

using IntU16Tree_t = CUtlRBTree<int, unsigned short, bool (*)(const int&, const int&)>;

extern template unsigned int EventListenerTree_t::NewNode(const EventListenerMap_t::Node_t* pCopyFrom);
extern template void EventListenerTree_t::InsertRebalance(unsigned int elem);

extern template short ParticleQueuedMsgTree_t::NewNode(const ParticleQueuedMsgMap_t::Node_t* pCopyFrom);
extern template void ParticleQueuedMsgTree_t::InsertRebalance(short elem);

extern template unsigned short IntU16Tree_t::NewNode(const int* pCopyFrom);
extern template void IntU16Tree_t::InsertRebalance(unsigned short elem);

template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::InsertAllowDuplicates(const T& value) {
    I parent = InvalidIndex();
    bool left = false;

    auto findPosition = [&]() -> bool {
        I current = Root();
        while (current != InvalidIndex()) {
            parent = current;
            if (m_LessFunc(value, Element(current))) {
                left = true;
                current = LeftChild(current);
            } else if (m_LessFunc(Element(current), value)) {
                left = false;
                current = RightChild(current);
            } else {
                return false;
            }
        }
        return true;
    };

    auto insertAt = [&](I p, bool isLeft) -> I {
        I node = NewNode(&value);
        LinkToParent(node, p, isLeft);
        InsertRebalance(node);
        ++m_NumElements;
        return node;
    };

    if (!findPosition()) {
        return insertAt(parent, false);
    }
    return insertAt(parent, left);
}

template unsigned int EventListenerTree_t::InsertAllowDuplicates(const EventListenerMap_t::Node_t& value);
template short ParticleQueuedMsgTree_t::InsertAllowDuplicates(const ParticleQueuedMsgMap_t::Node_t& value);
template unsigned short IntU16Tree_t::InsertAllowDuplicates(const int& value);
