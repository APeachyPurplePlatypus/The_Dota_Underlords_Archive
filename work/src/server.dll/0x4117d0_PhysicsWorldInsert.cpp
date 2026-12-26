// src: str - server.dll 0x4175ae names the physics world map in NewNode.
// The same specialization is used by client.dll 0x2ec110.
#include "batch11_rbtree_physicsworld.cpp"

using PhysicsWorldTree = CUtlRBTree<PhysicsWorldMap_t::Node_t, unsigned short, PhysicsWorldMap_t::CKeyLess>;
static_assert(sizeof(PhysicsWorldTree::Node_t) == 48, "physics world tree node");

// src: guess - insert with the equal-key branch preserved in this specialization.
template <>
unsigned short PhysicsWorldTree::InsertAllowDuplicates(const PhysicsWorldMap_t::Node_t& value) {
    unsigned short parent = InvalidIndex();
    bool left = false;

    auto findPosition = [&]() -> bool {
        unsigned short current = Root();
        while (current != InvalidIndex()) {
            parent = current;
            if (m_LessFunc(value, Element(current))) {
                left = true;
                current = LeftChild(current);
            } else if (m_LessFunc(Element(current), value)) {
                left = false;
                current = RightChild(current);
            } else {
                return true;
            }
        }
        return false;
    };

    auto found = findPosition();
    if (found) {
        unsigned short node = NewNode(&value);
        LinkToParent(node, parent, false);
        InsertRebalance(node);
        ++m_NumElements;
        return node;
    }

    unsigned short node = NewNode(&value);
    LinkToParent(node, parent, left);
    InsertRebalance(node);
    ++m_NumElements;
    return node;
}
