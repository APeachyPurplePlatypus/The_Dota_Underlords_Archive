// src: disasm (server.dll:0x404890, 71 B)
#include <cstdint>
#include <string>

struct CStringEventInput_404890 {
    uint64_t m_nField00;
    uint64_t m_nField08;
    uint64_t m_nField10;
    const std::string* m_pText;
    uint32_t m_nTag;
};

class CStringDispatcher_404890 {
public:
    void DispatchText(uint32_t nMode, uint32_t nTag, int32_t nChannel, uint64_t nFlags, uint16_t nSubFlags, const char* pszText, uint32_t nLen);
    bool HandleInput(const CStringEventInput_404890* pInput);
};

bool CStringDispatcher_404890::HandleInput(const CStringEventInput_404890* pInput) {
    const std::string* pText = pInput->m_pText;
    DispatchText(0, pInput->m_nTag, -1, 0, 0, pText->c_str(), static_cast<uint32_t>(pText->size()));
    return true;
}
