#pragma once
// src: disasm (client.dll:0x6639a0, 0x6d68b0)
// Client match-state callback wrappers returning true after helper dispatch
// (0 filler arrays, 0 pad virtuals, 0 ODR).

extern void ClientRunMatchStateStepA(); // src: client.dll:0x642010
extern void ClientRunMatchStateStepB(); // src: client.dll:0x6b8e70

class CClientSimpleBoolCallbacks {
public:
    static bool DispatchMatchStepA(); // src: client.dll:0x6639a0 (16 B)
    static bool DispatchMatchStepB(); // src: client.dll:0x6d68b0 (16 B)
};
