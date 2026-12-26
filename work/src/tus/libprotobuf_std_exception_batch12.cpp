// src: RTTI (.?AVexception@std@@ in client.dll:0x9975b0, 66 B);
//      client.dll:0xc30670 (__std_exception_destroy).
// Canonical recipe: area=libprotobuf (14.0, --profile protobuf, /Iwork/include).
// Target (1 RVA / 66 B):
//   client.dll:0x9975b0 (66 B, std::exception scalar deleting dtor)

#include <stddef.h>
#include <stdint.h>

struct __std_exception_data {
    const char* _What;
    bool _DoFree;
};
extern "C" void __cdecl __std_exception_destroy(__std_exception_data* _Data);

namespace std {
class exception {
public:
    __std_exception_data _Data; // +0x08..+0x18

    exception();
    virtual ~exception() {
        __std_exception_destroy(&_Data);
    }
};
static_assert(sizeof(exception) == 0x18, "std::exception size");
exception::exception() {}
} // namespace std
