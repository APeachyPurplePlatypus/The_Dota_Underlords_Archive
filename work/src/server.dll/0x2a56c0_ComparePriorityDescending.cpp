// src: disasm (server.dll:0x2a56c0, virtual comparator vtable+0x18 returning -1/1)
class ISortableByPriority18 {
public:
    virtual ~ISortableByPriority18() = 0;
    virtual int Vfn01() = 0;
    virtual int Vfn02() = 0;
    virtual int GetPriority() const = 0;
};

// src: guess - descending comparator returning -1 when a > b, else 1
int ComparePriorityDescending(const ISortableByPriority18* const* ppA, const ISortableByPriority18* const* ppB) {
    const ISortableByPriority18* pA = *ppA;
    const ISortableByPriority18* pB = *ppB;
    int nB = pB->GetPriority();
    int nA = pA->GetPriority();
    return (nA > nB) ? -1 : 1;
}
