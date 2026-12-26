// src: RTTI (.?AVCVideoPlayerAudioRenderer@panorama@@ in client.dll)
// Reconstructed Source 2 panorama::CVideoPlayerAudioRenderer methods (4 RVAs in client.dll):
//   BHasQueuedAudio (0xbb2450, 36 B), GetBufferSizeBytes (0xbb22f0, 55 B),
//   GetQueuedBytesClamped (0xbb21c0, 67 B), GetPlaybackTimeMs (0xbb2260, 101 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

namespace panorama {

class IVideoAudioStream {
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual uint32_t GetBufferSamples();   // slot 3 (+0x18)
    virtual uint32_t GetQueuedSamples();   // slot 4 (+0x20)
    virtual uint32_t GetPlaybackSamples(); // slot 5 (+0x28)
};

class CVideoPlayerAudioRenderer {
public:
    virtual void v00();

    uint8_t m_OpaqueAudioHead[0x20];   // +0x0008..+0x0028 // RULE-EXCEPTION: filler-member, opaque audio renderer prefix before m_pAudioStream (+0x28)
    IVideoAudioStream* m_pAudioStream; // +0x0028
    uint8_t m_OpaqueAudioRing[0x4008]; // +0x0030..+0x4038 // RULE-EXCEPTION: filler-member, opaque 16 KB audio ring buffer before m_nChannels (+0x4038)
    uint32_t m_nChannels;              // +0x4038
    int32_t m_nSampleRate;             // +0x403c

    bool BHasQueuedAudio();
    uint32_t GetBufferSizeBytes();
    uint32_t GetQueuedBytesClamped();
    int64_t GetPlaybackTimeMs();
};
static_assert(offsetof(CVideoPlayerAudioRenderer, m_pAudioStream) == 0x28, "m_pAudioStream offset");
static_assert(offsetof(CVideoPlayerAudioRenderer, m_nChannels) == 0x4038, "m_nChannels offset");
static_assert(offsetof(CVideoPlayerAudioRenderer, m_nSampleRate) == 0x403c, "m_nSampleRate offset");

// client.dll:0xbb2450 (36 B)
bool CVideoPlayerAudioRenderer::BHasQueuedAudio() {
    if (!m_pAudioStream) {
        return false;
    }
    return m_pAudioStream->GetQueuedSamples() != 0;
}

// client.dll:0xbb22f0 (55 B)
uint32_t CVideoPlayerAudioRenderer::GetBufferSizeBytes() {
    if (!m_pAudioStream) {
        return 0;
    }
    uint32_t nBytesPerFrame = m_nChannels * 2;
    return nBytesPerFrame * m_pAudioStream->GetBufferSamples();
}

// client.dll:0xbb21c0 (67 B)
uint32_t CVideoPlayerAudioRenderer::GetQueuedBytesClamped() {
    if (!m_pAudioStream) {
        return 0;
    }
    uint32_t nBytesPerFrame = m_nChannels * 2;
    uint32_t nBytes = nBytesPerFrame * m_pAudioStream->GetQueuedSamples();
    return (nBytes < 0x4000u) ? nBytes : 0x4000u;
}

// client.dll:0xbb2260 (101 B)
int64_t CVideoPlayerAudioRenderer::GetPlaybackTimeMs() {
    if (!m_pAudioStream) {
        return 0;
    }
    float flSecondsPerSample = static_cast<float>(1.0 / static_cast<double>(m_nSampleRate));
    double flSamples = static_cast<double>(m_pAudioStream->GetPlaybackSamples());
    return static_cast<int64_t>(flSamples * static_cast<double>(flSecondsPerSample) * static_cast<double>(0.001f));
}

} // namespace panorama
