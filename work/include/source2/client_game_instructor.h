#pragma once

#include <stdint.h>

// src: RTTI - client.dll:0x7f8790, scalar deleting destructor.
class C_GameInstructor {
public:
    C_GameInstructor();
    virtual ~C_GameInstructor();
    void UpdateInactiveLesson(class CInstructorOpenLesson* pLesson); // client.dll:0x7fa8a0 (public SDK name)
    bool Init(); // src: guess - client.dll:0x7f8a50 loads instructor lessons
    uint8_t m_OpaqueState[0x100 - 0x08]; // RULE-EXCEPTION: filler-member, opaque non-schema C_GameInstructor state (sizeof 0x100 from client.dll:0x7f8790)
};
static_assert(sizeof(C_GameInstructor) == 0x100, "C_GameInstructor size");

// src: guess - client.dll:0x7f8a50 identifies the local player slot by scanning this array.
extern C_GameInstructor g_GameInstructors[1];
