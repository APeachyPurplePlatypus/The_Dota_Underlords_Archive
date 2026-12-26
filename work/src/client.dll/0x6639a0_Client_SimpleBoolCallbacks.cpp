// src: disasm (client.dll:0x6639a0, 0x6d68b0)
// Client match-state callback wrappers returning true after helper dispatch.

#include "source2/client_simple_bool_callbacks.h"

bool CClientSimpleBoolCallbacks::DispatchMatchStepA() {
    ClientRunMatchStateStepA();
    return true;
}

bool CClientSimpleBoolCallbacks::DispatchMatchStepB() {
    ClientRunMatchStateStepB();
    return true;
}
