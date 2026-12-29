#pragma once
// src: public SDK tier0/fasttimer.h, class CCycleCount
#include <intrin.h>
#include <stdint.h>

extern "C" __declspec(dllimport) uint64_t Plat_GetCPUFrequency(); // src: imp:tier0.dll!Plat_GetCPUFrequency

class CCycleCount {
public:
    CCycleCount() {}
    explicit CCycleCount(uint64_t cycles) : m_Int64(cycles) {}

    void Sample() { m_Int64 = __rdtsc(); }
    double GetSeconds() const { return (double)m_Int64 / (double)Plat_GetCPUFrequency(); }
    double GetMillisecondsF() const { return (double)m_Int64 * (1000.0 / (double)Plat_GetCPUFrequency()); }

    uint64_t m_Int64;
};
