#pragma once
// What the client keeps about this device and sends to the GC (client.dll). Include after dac_gcmessages_client.pb.h.
// src: function-local static client.dll:0x1198a40 (accessor 0x641f30), RTTI .?AVCMsgWebAPIClientDeviceInfo@@.
// guess: every name in this header except the message's.
#include <stdint.h>

class CDACClientDeviceInfo {
public:
    CDACClientDeviceInfo() : m_bLoaded(false), m_unLastSendTime(0) {} // src: expanded in client.dll:0x641f30

    void Save(); // src: client.dll:0x642170 (writes the serialized message)
    void Send(); // src: client.dll:0x642270 (not again within 120 of the time unit of +0x04)

    bool m_bLoaded;                      // +0x00
    uint32_t m_unLastSendTime;           // +0x04
    CMsgWebAPIClientDeviceInfo m_Info;   // +0x08
};

CDACClientDeviceInfo& ClientDeviceInfo(); // src: client.dll:0x641f30
