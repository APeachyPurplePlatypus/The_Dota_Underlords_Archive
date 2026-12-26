// src: imp:tier0.dll!Plat_gmtime, imp:tier0.dll!Plat_localtime, imp:tier0.dll!V_vsnprintfWarnTrunc,
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log.
// Reconstructed Source 2 GCSDK utility TU (CRTime, CGCSpewGroup, Steam-server callbacks,
// protobuf field lookup, format buffer, field cursor setter).

#include "source2/gcsdk_util_p20.h"

namespace GCSDK {

// 1. CRTime (6 exact-refs methods x 2 DLLs)
int CRTime::GetDayOfMonth() const {
    time_t t = static_cast<time_t>(m_nStartTime);
    struct tm tmBuf;
    if (m_bGMT) {
        return Plat_gmtime(&t, &tmBuf)->tm_mday;
    }
    return Plat_localtime(&t, &tmBuf)->tm_mday;
}

int CRTime::GetHour() const {
    time_t t = static_cast<time_t>(m_nStartTime);
    struct tm tmBuf;
    if (m_bGMT) {
        return Plat_gmtime(&t, &tmBuf)->tm_hour;
    }
    return Plat_localtime(&t, &tmBuf)->tm_hour;
}

int CRTime::GetMinute() const {
    time_t t = static_cast<time_t>(m_nStartTime);
    struct tm tmBuf;
    if (m_bGMT) {
        return Plat_gmtime(&t, &tmBuf)->tm_min;
    }
    return Plat_localtime(&t, &tmBuf)->tm_min;
}

int CRTime::GetMonth() const {
    time_t t = static_cast<time_t>(m_nStartTime);
    struct tm tmBuf;
    if (m_bGMT) {
        return Plat_gmtime(&t, &tmBuf)->tm_mon;
    }
    return Plat_localtime(&t, &tmBuf)->tm_mon;
}

int CRTime::GetSecond() const {
    time_t t = static_cast<time_t>(m_nStartTime);
    struct tm tmBuf;
    if (m_bGMT) {
        return Plat_gmtime(&t, &tmBuf)->tm_sec;
    }
    return Plat_localtime(&t, &tmBuf)->tm_sec;
}

int CRTime::GetYear() const {
    time_t t = static_cast<time_t>(m_nStartTime);
    struct tm tmBuf;
    if (m_bGMT) {
        return Plat_gmtime(&t, &tmBuf)->tm_year + 1900;
    }
    return Plat_localtime(&t, &tmBuf)->tm_year + 1900;
}

// 2. CGCSpewGroup (4 varargs wrappers x 2 DLLs)
void CGCSpewGroup::EmitInfo(int nLevel, int nLogLevel, const char* pszFmt, ...) {
    va_list args;
    va_start(args, pszFmt);
    EmitSpewV(0, nLevel, nLogLevel, pszFmt, args);
    va_end(args);
}

void CGCSpewGroup::EmitError(const char* pszFmt, ...) {
    va_list args;
    va_start(args, pszFmt);
    EmitSpewV(3, 1, 1, pszFmt, args);
    va_end(args);
}

void CGCSpewGroup::EmitWarning(int nLevel, const char* pszFmt, ...) {
    va_list args;
    va_start(args, pszFmt);
    EmitSpewV(1, nLevel, nLevel, pszFmt, args);
    va_end(args);
}

void CGCSpewGroup::EmitWarning(const char* pszFmt, ...) {
    va_list args;
    va_start(args, pszFmt);
    EmitSpewV(1, 2, 2, pszFmt, args);
    va_end(args);
}

// The Steam connection callbacks are CGCClient members: gcsdk_client_steam_callbacks.cpp

// 4. Format buffer
void CGCFormatBuffer1024::AppendFormat(const char* pszFormat, ...) {
    if (m_nLength < 1023 || !m_bQuietTruncation) {
        va_list args;
        va_start(args, pszFormat);
        m_nLength += V_vsnprintfWarnTrunc(m_szFormattedText + m_nLength, 1024 - m_nLength, m_bQuietTruncation, pszFormat, args);
        va_end(args);
    }
}

} // namespace GCSDK
