// src: str - server.dll 0xe15410 identifies the complete flex mapping tree type.
#include "flex_local_to_global_newnode.cpp"

// src: guess - Insert a local-to-global flex index mapping. The caller at
// server.dll 0x3af670 looks up the header before constructing a new mapping.
template <>
unsigned short FlexMap::CTree::InsertAllowDuplicates(const FlexMap::Node_t& value) {
    IndexType_t parent = InvalidIndex();
    bool left = false;
    IndexType_t current = Root();
    while (current != InvalidIndex()) {
        parent = current;
        if (m_LessFunc(value, Element(current))) {
            left = true;
            current = LeftChild(current);
        } else if (m_LessFunc(Element(current), value)) {
            left = false;
            current = RightChild(current);
        } else {
            IndexType_t node = NewNode(&value);
            LinkToParent(node, current, false);
            InsertRebalance(node);
            ++m_NumElements;
            return node;
        }
    }

    IndexType_t node = NewNode(&value);
    LinkToParent(node, parent, left);
    InsertRebalance(node);
    ++m_NumElements;
    return node;
}
