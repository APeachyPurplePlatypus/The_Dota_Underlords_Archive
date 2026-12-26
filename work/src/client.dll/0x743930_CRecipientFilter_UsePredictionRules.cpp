// src: public Source SDK game/client/c_recipientfilter.cpp
#include "source2/client_recipient_filter.h"

enum { MAX_SPLITSCREEN_PLAYERS = 1 };                             // the loop bound at client.dll:0x74396e
extern C_BasePlayer* s_pLocalPlayer[MAX_SPLITSCREEN_PLAYERS];     // src: Source SDK name; client.dll:0x11622d8
extern IPredictionSystem g_TempEntPredictionSystem;               // guess: name; client.dll:0x10b36c8
extern bool g_bInPrediction;                                      // guess: name; client.dll:0x10aeb04

// src: public Source SDK CSplitScreenSlot (a one-int class); only what the loop uses
class CSplitScreenSlot {
public:
    explicit CSplitScreenSlot(int nSlot) : m_Data(nSlot) {}
    int Get() const { return m_Data; }
    CSplitScreenSlot& operator++() { ++m_Data; return *this; }

    int m_Data;
};

inline C_BasePlayer* GetLocalPlayer(CSplitScreenSlot nSlot) { return s_pLocalPlayer[nSlot.Get()]; }

// src: public Source SDK C_BasePlayer::HasAnyLocalPlayer
inline bool HasAnyLocalPlayer() {
    for (CSplitScreenSlot nSlot(0); nSlot.Get() < MAX_SPLITSCREEN_PLAYERS; ++nSlot) {
        if (GetLocalPlayer(nSlot))
            return true;
    }
    return false;
}

// client.dll:0x743930
void CRecipientFilter::UsePredictionRules() {
    if (m_bUsingPredictionRules)
        return;
    if (!g_bInPrediction)
        return;
    if (!HasAnyLocalPlayer())
        return;
    m_bUsingPredictionRules = true;
    if (GetRecipientCount() == 0)
        return;
    if (!g_TempEntPredictionSystem.CanPredict()) {
        for (CSplitScreenSlot nSlot(0); nSlot.Get() < MAX_SPLITSCREEN_PLAYERS; ++nSlot)
            RemoveRecipient(GetLocalPlayer(nSlot));
    }
}
