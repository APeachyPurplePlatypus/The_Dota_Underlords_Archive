// src: str "\n\nTotal Frames : %3i\n\n", "Frame Rate, Number of Frames, Percent of Frames\n"; the only caller (client.dll:0x820e32, strings
//      "%3i fps on %s", "prof_%s.csv") is the frame-rate display of public Source SDK 2013 game/client/cl_showfps.cpp (CFPSPanel).
#include "../../include/source2/filesystem.h"

#define FPS_LOG_RATES 60 // the bound at client.dll:0x823453

class CFPSPanel {
public:
    void EndFrameRateLog(); // src: client.dll:0x823380 guess: name

    // RULE-EXCEPTION: filler-member, 0x180 bytes this function does not read
    uint8_t m_Unknown000[0x180];
    FileHandle_t m_hFrameRateLog;            // +0x180 guess: name
    // RULE-EXCEPTION: filler-member, 0x20 bytes this function does not read
    uint8_t m_Unknown188[0x20];
    int m_nLoggedFrames;                     // +0x1a8 guess: name
    int m_nFramesAtRate[FPS_LOG_RATES];      // +0x1ac guess: name
};
static_assert(offsetof(CFPSPanel, m_hFrameRateLog) == 0x180, "CFPSPanel::m_hFrameRateLog");
static_assert(offsetof(CFPSPanel, m_nFramesAtRate) == 0x1ac, "CFPSPanel::m_nFramesAtRate");

// client.dll:0x823380 (279 B)
void CFPSPanel::EndFrameRateLog()
{
    if (m_nLoggedFrames > 0) {
        filesystem->FPrintf(m_hFrameRateLog, "\n\nTotal Frames : %3i\n\n", m_nLoggedFrames);
        filesystem->FPrintf(m_hFrameRateLog, "Frame Rate, Number of Frames, Percent of Frames\n");

        for (int i = 0; i < FPS_LOG_RATES; i++) {
            filesystem->FPrintf(m_hFrameRateLog, "%3i, %3i, %5.1f\n", i, m_nFramesAtRate[i],
                                (float)m_nFramesAtRate[i] / (float)m_nLoggedFrames * 100.0f);
            m_nFramesAtRate[i] = 0;
        }
    }

    filesystem->Close(m_hFrameRateLog);
    m_hFrameRateLog = FILESYSTEM_INVALID_HANDLE;
    m_nLoggedFrames = 0;
}
