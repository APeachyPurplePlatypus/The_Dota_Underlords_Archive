// src: RTTI CSource2ClientMiniDumpCommentBuilder scalar deleting destructor (calls imported tier0 ~CMiniDumpCommentBuilderBase) (generated w38_sdd2)
#include <stdint.h>
#include <stddef.h>
void operator delete(void*, size_t);
class __declspec(dllimport) CMiniDumpCommentBuilderBase { public: virtual ~CMiniDumpCommentBuilderBase(); };
template <int kTag>
class __declspec(novtable) CCls_81aed0 : public CMiniDumpCommentBuilderBase { // client.dll 0x81aed0
public:
    uint64_t unk08;
    virtual ~CCls_81aed0() {}
};
template class CCls_81aed0<0>;
// layout checks (offsets taken from the shipped destructor)
static_assert(sizeof(CCls_81aed0<0>) == 16, "CCls_81aed0 size");
