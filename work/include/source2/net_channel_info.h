#pragma once
// src: public Source SDK inetchannelinfo.h (order and names of the functions). Slots checked against server.dll:0x8f8520 (10) and
//      0x989040 (11, 14): the shipped interface has two more functions in front of GetLatency / GetAvgLoss than the SDK 2013 one.
class INetChannelInfo {
public:
    virtual void NciSlot0() = 0; virtual void NciSlot1() = 0; virtual void NciSlot2() = 0; virtual void NciSlot3() = 0;
    virtual void NciSlot4() = 0; virtual void NciSlot5() = 0; virtual void NciSlot6() = 0; virtual void NciSlot7() = 0;
    virtual void NciSlot8() = 0; virtual void NciSlot9() = 0;
    virtual float GetLatency(int flow) const = 0;    // slot 10 (+0x50)
    virtual float GetAvgLatency(int flow) const = 0; // slot 11 (+0x58)
    virtual void NciSlot12() = 0; virtual void NciSlot13() = 0;
    virtual float GetAvgLoss(int flow) const = 0;    // slot 14 (+0x70) guess: could be the current value; name after the SDK caller
};

enum { FLOW_OUTGOING = 0, FLOW_INCOMING = 1 }; // public SDK
