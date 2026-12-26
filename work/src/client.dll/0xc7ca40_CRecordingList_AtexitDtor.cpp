// src: RTTI CRecordingList : IRecordingList (vtable client.dll:0xe62f78, interface vtable 0xe62f48)
//   atexit destructor of the global object   client.dll:0xc7ca40 (137 B, .text$yd, object 0x10b52e8)
// source2/client_recording_list.h spells the vector as count / padding / pointer without teardown, so it cannot emit this.

#include <stdint.h>

#include "../../include/source2/tier1/utlvector.h"

// The interface has its own destructor: the atexit destructor ends by storing the interface vtable.
class IRecordingList {
public:
    virtual ~IRecordingList() {}
    virtual void AddRecording(int32_t nId) = 0; // client.dll:0x7c2ed0, guess: name
    virtual void Remove(int32_t nId) = 0;       // client.dll:0x7c2fe0
};

class CRecordingList : public IRecordingList {
public:
    void AddRecording(int32_t nId) override;
    void Remove(int32_t nId) override;

private:
    CUtlVector<int32_t> m_vecRecordings; // +0x08 (4-byte elements, client.dll:0x7c2f7c)
};
static_assert(sizeof(CRecordingList) == 0x20, "CRecordingList size");

static CRecordingList g_RecordingList; // guess: name
