// src: MSVC STL 14.29.30037 <xstring>, std::basic_string<char>::_Reallocate_grow_by growth helpers
//   client.dll:0x090620 (append(const char*, size_t) lambda; twins server.dll:0x0a28b0, host.dll:0x1b0b80)
//   client.dll:0x663230 (append(size_t, char) lambda; twin server.dll:0x376f10)
//   client.dll:0x6d6540 (insert(size_t, size_t, char) lambda; twin server.dll:0x376d40)
// The growth lambdas are unnamed, so the helpers are instantiated through the public members that use them.
// Allocation goes through the inline tier0 operator new (g_pMemAlloc->Alloc, inlined in the shipped code);
// the shipped free path calls the out-of-line sized operator delete (client.dll:0xacbeb0), hence
// SOURCE2_NO_GLOBAL_DELETE. Recipe: protobuf_gen (14.29.30037 valve /Ob3), the same recipe as the
// CNetMessagePB/CProtobufBinding callers of 0x090620 and the neighbouring basic_string::assign (0x090ff0).
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include <string>

template std::string& std::string::append(const char*, size_t);
template std::string& std::string::append(size_t, char);
template std::string& std::string::insert(size_t, size_t, char);
