// src: MSVC STL 14.29.30037 <xstring>, std::basic_string<char>::basic_string(_String_constructor_concat_tag, basic_string&, basic_string&)
//   client.dll:0x08b650 (twin server.dll:0x0a1e30), reached through operator+(string&&, string&&) from the
//   CNetMessagePB/CProtobufBinding string formatters (callers 0x08a5a0, 0x2eee20, 0x723db0 ...).
// Allocation is the inline tier0 operator new (g_pMemAlloc->Alloc); the free path is the out-of-line sized
// operator delete (client.dll:0xacbeb0), hence SOURCE2_NO_GLOBAL_DELETE. Recipe: protobuf_gen
// (14.29.30037 valve /Ob3), the recipe of those callers.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include <string>

template std::string std::operator+<char, std::char_traits<char>, std::allocator<char>>(std::string&&, std::string&&);
