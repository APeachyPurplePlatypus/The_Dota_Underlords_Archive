#pragma once
// src: public SDK choreoevent.h ICurveDataAccessor; base of CChoreoScene and of CFlexAnimationTrack (class hierarchy at the
//      vtables of both)

// src: RTTI .?AVICurveDataAccessor@@; slots 2..4 are the public SDK interface, in the SDK order
class ICurveDataAccessor {
public:
    virtual const char* GetCurveSourceName() const = 0; // slot 0, guess: CChoreoScene returns m_szFileName (client.dll:0xa3ae60)
    virtual int GetLoggingChannel() const = 0;          // slot 1, guess: CChoreoScene returns m_nLoggingChannel (client.dll:0xa3a810)
    virtual float GetDuration() = 0;                    // slot 2, public SDK
    virtual bool CurveHasEndTime() = 0;                 // slot 3, public SDK (CChoreoScene: true, client.dll:0x74430)
    virtual int GetDefaultCurveType() = 0;              // slot 4, public SDK (CChoreoScene: 0x101, client.dll:0xa3ae80)
    virtual float GetDefaultCurveValue();               // slot 5, guess: returns 0.0f (client.dll:0x262400)
};
