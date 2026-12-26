// src: RTTI - rr2::CResponseDB factory helper allocating 0xa0-byte CResponseDB (server.dll:0xbd32d0)
#include <stddef.h>
#include <stdint.h>

extern void* operator new(size_t nSize); // src: server.dll:0x993470
extern void InitResponseDBInner(void* pInner, int nArg1, int nCapacity, bool bFlag); // src: server.dll:0xbe8cd0

namespace rr2 {

struct CResponseDBInner {
    uint64_t m_Words[16];

    CResponseDBInner() {
        InitResponseDBInner(this, 0, 0x40, true);
    }
};

struct IResponseDB {
    CResponseDBInner m_Inner; // +0x08..+0x87

    virtual ~IResponseDB() = default;
    virtual void Query() {}
};

struct CResponseDB : IResponseDB {
    uint32_t m_nCount;        // +0x88
    uint32_t m_nReserved8c;   // +0x8c
    void* m_pListHead;        // +0x90
    void* m_pListTail;        // +0x98

    CResponseDB()
        : m_nCount(0)
        , m_pListHead(nullptr)
        , m_pListTail(nullptr) {}

    void Query() override {}
};

static_assert(sizeof(CResponseDB) == 0xa0, "CResponseDB size");

// src: RTTI - allocate and construct rr2::CResponseDB
IResponseDB* CreateResponseDB() {
    return new CResponseDB();
}

} // namespace rr2