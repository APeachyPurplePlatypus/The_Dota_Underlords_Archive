// src: schema server.dll.json CDebugHistory (base CBaseEntity); public Source SDK game/server/debughistory.cpp (AddDebugHistoryLine, ClearHistories)
// CDebugHistory::AddDebugHistoryLine (0x81b930, 420 B): appends a line to the ring buffer of a category.
// CDebugHistory::ClearHistories (0x81bae0, 289 B): empties the seven text channels and deletes the recorded events.
#include <string.h>
#include "include/entity_update_on_remove.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

// guess: names; the first virtual function is the destructor
class IDebugHistoryEvent {
public:
    virtual ~IDebugHistoryEvent();
};

struct CDebugHistoryChannel {
    char m_szChannelText[0x3e800];
    char* m_pCursor;

    void Clear() {
        memset(m_szChannelText, 0, sizeof(m_szChannelText));
        m_pCursor = m_szChannelText;
    }
};

class CDebugHistory : public CBaseEntity {
public:
    enum { HISTORY_CATEGORY_COUNT = 7, EVENT_COUNT = 500, LINE_LENGTH = 256 };

    void AddDebugHistoryLine(int iCategory, const char* szLine);
    void ClearHistories();

    CDebugHistoryChannel m_Channels[HISTORY_CATEGORY_COUNT]; // +0x440
    int32_t m_nCurrentChannel;                              // +0x1b5c78
    IDebugHistoryEvent* m_apEvents[EVENT_COUNT];            // +0x1b5c80
};
static_assert(offsetof(CDebugHistory, m_Channels) == 0x440, "CDebugHistory::m_Channels");
static_assert(offsetof(CDebugHistory, m_apEvents) == 0x1b5c80, "CDebugHistory::m_apEvents");

// server.dll:0x81b930
void CDebugHistory::AddDebugHistoryLine(int iCategory, const char* szLine) {
    if (iCategory < 0 || iCategory >= HISTORY_CATEGORY_COUNT) {
        Warning("Attempted to add a debughistory line to category %d. Valid categories are %d to %d.\n", iCategory, 0, HISTORY_CATEGORY_COUNT - 1);
        return;
    }

    CDebugHistoryChannel& channel = m_Channels[iCategory];
    const char* pszRemaining = szLine;
    int iCharsToWrite = static_cast<int>(strlen(pszRemaining)) + 1; // Add 1 so that we copy the null terminator

    // Clip the line to the maximum length
    char szTmpBuffer[LINE_LENGTH];
    if (iCharsToWrite > LINE_LENGTH) {
        memcpy(szTmpBuffer, szLine, sizeof(szTmpBuffer));
        szTmpBuffer[LINE_LENGTH - 1] = '\0';
        pszRemaining = szTmpBuffer;
        iCharsToWrite = LINE_LENGTH;
    }

    while (iCharsToWrite) {
        int iCharsLeftBeforeLoop = static_cast<int>(sizeof(channel.m_szChannelText) - (channel.m_pCursor - channel.m_szChannelText));

        // Write into the buffer
        int iWrote = iCharsToWrite < iCharsLeftBeforeLoop ? iCharsToWrite : iCharsLeftBeforeLoop;
        memcpy(channel.m_pCursor, pszRemaining, iWrote);
        channel.m_pCursor += iWrote;
        pszRemaining += iWrote;

        // If we've hit the end of the buffer, start again at the front
        if (iWrote == iCharsLeftBeforeLoop)
            channel.m_pCursor = channel.m_szChannelText;

        iCharsToWrite -= iWrote;
    }
}

// server.dll:0x81bae0
void CDebugHistory::ClearHistories() {
    for (int i = 0; i < HISTORY_CATEGORY_COUNT; ++i)
        m_Channels[i].Clear();

    for (int i = 0; i < EVENT_COUNT; ++i) {
        delete m_apEvents[i];
        m_apEvents[i] = nullptr;
    }
}
