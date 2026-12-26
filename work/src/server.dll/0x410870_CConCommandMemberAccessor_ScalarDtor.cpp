// src: RTTI CConCommandMemberAccessor<T>
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
class IConCommandCallback { public: virtual void Run(const void*) = 0; };
class ICommandCompletionCallback { public: virtual int Complete(const void*) = 0; };
class ConCommandBase { public: virtual ~ConCommandBase(); uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; };
void ConCommand_Release(void*);
class ConCommand : public ConCommandBase {
public:
    virtual ~ConCommand();
};
template <class T>
class CConCommandMemberAccessor : public ConCommand, public IConCommandCallback, public ICommandCompletionCallback {
public:
    virtual ~CConCommandMemberAccessor() { ConCommand_Release(this); }
    virtual void Run(const void*) {}
    virtual int Complete(const void*) { return 0; }
    uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90;
};
struct CSoundOpGameSystem {};
template class CConCommandMemberAccessor<CSoundOpGameSystem>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(ConCommandBase) == 96, "ConCommandBase size");
static_assert(sizeof(CConCommandMemberAccessor<struct CSoundOpGameSystem>) == 152, "CConCommandMemberAccessor size");
