// src: disasm (server.dll:0xaff3e0, 29 B; twin client.dll:0xa2b4c0, 29 B);
//      MSVC UCRT _invoke_watson(nullptr, nullptr, nullptr, 0, 0) noreturn abort wrapper (called on invalid parameter).

#include <stdlib.h>

// src: guess - noreturn wrapper invoking _invoke_watson with null parameters (server.dll:0xaff3e0)
[[noreturn]] void InvokeWatsonInvalidParam() {
    _invoke_watson(nullptr, nullptr, nullptr, 0, 0);
}
