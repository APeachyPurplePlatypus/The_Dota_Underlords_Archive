// src: RTTI CConCommandMemberAccessor<T> scalar deleting destructor: ConCommand with two callback interfaces, non-virtual cleanup call then out-of-line base destructor (generated sweep, w30_sdd)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
template <int N> struct CConCommandBase { virtual ~CConCommandBase(); char m_Pad[N - 8]; };
struct ICommandCallback { virtual void CommandCallback() = 0; };
struct ICommandCompletionCallback { virtual void CommandCompletionCallback() = 0; };
template <int kTag>
class CCls_18bec0 : public CConCommandBase<96>, public ICommandCallback, public ICommandCompletionCallback { // client.dll 0x18bec0
public:
    uint64_t unk70; uint64_t unk78; uint64_t unk80;
    void Cleanup();
    virtual ~CCls_18bec0() { Cleanup(); }
    virtual void CommandCallback() {}
    virtual void CommandCompletionCallback() {}
};
template class CCls_18bec0<0>;
template <int kTag>
class CCls_6d4610 : public CConCommandBase<96>, public ICommandCallback, public ICommandCompletionCallback { // client.dll 0x6d4610
public:
    uint64_t unk70; uint64_t unk78; uint64_t unk80;
    void Cleanup();
    virtual ~CCls_6d4610() { Cleanup(); }
    virtual void CommandCallback() {}
    virtual void CommandCompletionCallback() {}
};
template class CCls_6d4610<0>;
template <int kTag>
class CCls_812500 : public CConCommandBase<96>, public ICommandCallback, public ICommandCompletionCallback { // client.dll 0x812500
public:
    uint64_t unk70; uint64_t unk78; uint64_t unk80;
    void Cleanup();
    virtual ~CCls_812500() { Cleanup(); }
    virtual void CommandCallback() {}
    virtual void CommandCompletionCallback() {}
};
template class CCls_812500<0>;
template <int kTag>
class CCls_835010 : public CConCommandBase<96>, public ICommandCallback, public ICommandCompletionCallback { // client.dll 0x835010
public:
    uint64_t unk70; uint64_t unk78; uint64_t unk80;
    void Cleanup();
    virtual ~CCls_835010() { Cleanup(); }
    virtual void CommandCallback() {}
    virtual void CommandCompletionCallback() {}
};
template class CCls_835010<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_18bec0<0>) == 136, "CCls_18bec0 size");
static_assert(sizeof(CCls_6d4610<0>) == 136, "CCls_6d4610 size");
static_assert(sizeof(CCls_812500<0>) == 136, "CCls_812500 size");
static_assert(sizeof(CCls_835010<0>) == 136, "CCls_835010 size");
