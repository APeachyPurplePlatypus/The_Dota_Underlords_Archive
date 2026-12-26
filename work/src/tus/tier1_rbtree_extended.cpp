// src: str (`C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`,
//            "CUtlRBTree overflow with %u elements!\n", and embedded MSVC __FUNCTION__ signatures in .rdata);
//      verified against server.dll (0x7e5730) and client.dll (0x191ea0, 0x192380, 0x8b8bf0, 0xaf5320,
//      0xb13fc0, 0xb8b830, 0xb90e90, 0xb97ca0) on canonical MSVC 14.29.30037 --profile valve (0 extra flags).
// Reconstructed authentic Source 2 CUtlRBTree<T, I, L, M>::NewNode(const T* pCopyFrom) instantiations
// for HUD, Panorama, and Response-System container types using exact shipped __FUNCTION__ type lists.

#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlrbtree.h"

template <typename T>
class CDefLess {
public:
    CDefLess() {}
    CDefLess(int) {}
    bool operator()(const T& lhs, const T& rhs) const { return lhs < rhs; }
};

template <typename K, typename T, typename I = unsigned short, typename LessFunc_t = bool (*)(K const&, K const&)>
class CUtlMap {
public:
    struct Node_t {
        K key;
        T elem;
    };

    class CKeyLess {
    public:
        CKeyLess(const LessFunc_t& lessFunc) : m_LessFunc(lessFunc) {}
        bool operator()(const Node_t& left, const Node_t& right) const { return m_LessFunc(left.key, right.key); }
        LessFunc_t m_LessFunc;
    };
};

// src: str (`tier1/utlsymbol.h` — invalid symbol index 0xffff; client.dll:0xaf5577, 0xb14204)
class CUtlSymbol {
public:
    CUtlSymbol() : m_Id(0xffff) {}
    CUtlSymbol(const CUtlSymbol& sym) : m_Id(sym.m_Id) {}
    uint16_t m_Id;
};
static_assert(sizeof(CUtlSymbol) == 2, "CUtlSymbol size");

class CUtlBuffer;

namespace panorama {
class CPanel2D;
class IUIPanel;
class CLabel;

extern uint64_t g_InvalidPanelHandle; // src: client.dll:0x1052a50

// src: str (`CPanelPtr<CPanel2D>` / `CPanelPtr<IUIPanel>` in client.dll:0x192497, 0xb8b941; 4-byte aligned 8B handle)
#pragma pack(push, 4)
template <class T>
class CPanelPtr {
public:
    CPanelPtr() : m_hPanel(g_InvalidPanelHandle) {}
    CPanelPtr(const CPanelPtr& other) : m_hPanel(other.m_hPanel) {}
    uint64_t m_hPanel;
};
#pragma pack(pop)
static_assert(sizeof(CPanelPtr<CPanel2D>) == 8, "CPanelPtr size");
static_assert(alignof(CPanelPtr<CPanel2D>) == 4, "CPanelPtr alignment");

// src: str (`CStyleSymbol` in client.dll:0xb90f9d; invalid symbol byte 0xff)
class CStyleSymbol {
public:
    CStyleSymbol() : m_nId(0xff) {}
    CStyleSymbol(const CStyleSymbol& rhs) : m_nId(rhs.m_nId) {}
    uint8_t m_nId;
};
static_assert(sizeof(CStyleSymbol) == 1, "CStyleSymbol size");

// src: str (`CPanoramaSymbol` in client.dll:0xb97dad; invalid symbol word 0xffff)
class CPanoramaSymbol {
public:
    CPanoramaSymbol() : m_nId(0xffff) {}
    CPanoramaSymbol(const CPanoramaSymbol& rhs) : m_nId(rhs.m_nId) {}
    uint16_t m_nId;
};
static_assert(sizeof(CPanoramaSymbol) == 2, "CPanoramaSymbol size");
} // namespace panorama

// src: str (`LocalRegistration_t` in client.dll:0xaf542d; 0x40-byte trivial entry, node stride 0x58)
struct LocalRegistration_t {
    uint64_t m_RegistrationData[8];
};
static_assert(sizeof(LocalRegistration_t) == 0x40, "LocalRegistration_t size");

// src: str (`LocalPanelRegistration_t` in client.dll:0xb140d1; 0x10-byte trivial entry, node stride 0x28)
struct LocalPanelRegistration_t {
    uint64_t m_pFactory;
    uint64_t m_pContext;
};
static_assert(sizeof(LocalPanelRegistration_t) == 0x10, "LocalPanelRegistration_t size");

// src: str (`LeaderBoardCombatInfo_t` in client.dll:0x191fae; default-init -1/-1/-1/-1/false/-1, node stride 0x2c)
struct LeaderBoardCombatInfo_t {
    LeaderBoardCombatInfo_t()
        : m_nPlayerA(-1), m_nPlayerB(-1), m_nRound(-1), m_nResult(-1), m_bFinished(false), m_nDamage(-1) {}
    int32_t m_nPlayerA;
    int32_t m_nPlayerB;
    int32_t m_nRound;
    int32_t m_nResult;
    bool m_bFinished;
    int32_t m_nDamage;
};
static_assert(sizeof(LeaderBoardCombatInfo_t) == 0x18, "LeaderBoardCombatInfo_t size");

// src: str (`CHudCloseCaption::CaptionRepeat` in client.dll:0x8b8d02; node stride 0x28)
struct CHudCloseCaption {
    struct CaptionRepeat {
        CaptionRepeat() : m_nToken(0), m_nIndex(-1), m_nTime(0), m_nCount(0), m_nFlags(0) {}
        uint64_t m_nToken;
        int32_t m_nIndex;
        int32_t m_nTime;
        int32_t m_nCount;
        int32_t m_nFlags;
    };
    static_assert(sizeof(CaptionRepeat) == 0x18, "CaptionRepeat size");
};

// src: str (`ConceptHistory_t` in server.dll:0x7e5730; default m_flTimeSpoken = -1.0f + CResponse ctor/assign, node stride 0x210)
struct CResponseData {
    CResponseData();                                   // src: server.dll:0xbd3ba0
    CResponseData& operator=(const CResponseData& rhs); // src: server.dll:0xbd3e60
    uint64_t m_ResponseFields[0x3e];
};
static_assert(sizeof(CResponseData) == 0x1f0, "CResponseData size");

struct ConceptHistory_t {
    ConceptHistory_t() : m_flTimeSpoken(-1.0f) {}
    ConceptHistory_t(const ConceptHistory_t& other) {
        m_flTimeSpoken = other.m_flTimeSpoken;
        m_Response = other.m_Response;
    }
    float m_flTimeSpoken;
    uint32_t m_nReserved;
    CResponseData m_Response;
};
static_assert(sizeof(ConceptHistory_t) == 0x1f8, "ConceptHistory_t size");

// ---- Explicit instantiations matching exact shipped .rdata __FUNCTION__ signatures ----

// 1. server.dll:0x7e5730 (604 B)
template int CUtlRBTree<struct CUtlMap<char const*, struct ConceptHistory_t, int, bool (*)(char const* const&, char const* const&)>::Node_t, int, class CUtlMap<char const*, struct ConceptHistory_t, int, bool (*)(char const* const&, char const* const&)>::CKeyLess, class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<char const*, struct ConceptHistory_t, int, bool (*)(char const* const&, char const* const&)>::Node_t, int>, int>>::NewNode(struct CUtlMap<char const*, struct ConceptHistory_t, int, bool (*)(char const* const&, char const* const&)>::Node_t const*);

// 2. client.dll:0x191ea0 (5 chunks, 635 B)
template int CUtlRBTree<struct CUtlMap<int, struct LeaderBoardCombatInfo_t, int, class CDefLess<int>>::Node_t, int, class CUtlMap<int, struct LeaderBoardCombatInfo_t, int, class CDefLess<int>>::CKeyLess, class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<int, struct LeaderBoardCombatInfo_t, int, class CDefLess<int>>::Node_t, int>, int>>::NewNode(struct CUtlMap<int, struct LeaderBoardCombatInfo_t, int, class CDefLess<int>>::Node_t const*);

// 3. client.dll:0x192380 (3 chunks, 622 B)
template unsigned short CUtlRBTree<struct CUtlMap<int, class panorama::CPanelPtr<class panorama::CPanel2D>, unsigned short, bool (*)(int const&, int const&)>::Node_t, unsigned short, class CUtlMap<int, class panorama::CPanelPtr<class panorama::CPanel2D>, unsigned short, bool (*)(int const&, int const&)>::CKeyLess, class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<int, class panorama::CPanelPtr<class panorama::CPanel2D>, unsigned short, bool (*)(int const&, int const&)>::Node_t, unsigned short>, unsigned short>>::NewNode(struct CUtlMap<int, class panorama::CPanelPtr<class panorama::CPanel2D>, unsigned short, bool (*)(int const&, int const&)>::Node_t const*);

// 4. client.dll:0x8b8bf0 (4 chunks, 632 B)
template int CUtlRBTree<struct CHudCloseCaption::CaptionRepeat, int, bool (*)(struct CHudCloseCaption::CaptionRepeat const&, struct CHudCloseCaption::CaptionRepeat const&), class CUtlMemory<struct UtlRBTreeNode_t<struct CHudCloseCaption::CaptionRepeat, int>, int>>::NewNode(struct CHudCloseCaption::CaptionRepeat const*);

// 5. client.dll:0xaf5320 (5 chunks, 636 B)
template int CUtlRBTree<struct CUtlMap<class CUtlSymbol, struct LocalRegistration_t, int, class CDefLess<class CUtlSymbol>>::Node_t, int, class CUtlMap<class CUtlSymbol, struct LocalRegistration_t, int, class CDefLess<class CUtlSymbol>>::CKeyLess, class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class CUtlSymbol, struct LocalRegistration_t, int, class CDefLess<class CUtlSymbol>>::Node_t, int>, int>>::NewNode(struct CUtlMap<class CUtlSymbol, struct LocalRegistration_t, int, class CDefLess<class CUtlSymbol>>::Node_t const*);

// 6. client.dll:0xb13fc0 (4 chunks, 618 B)
template int CUtlRBTree<struct CUtlMap<class CUtlSymbol, struct LocalPanelRegistration_t, int, class CDefLess<class CUtlSymbol>>::Node_t, int, class CUtlMap<class CUtlSymbol, struct LocalPanelRegistration_t, int, class CDefLess<class CUtlSymbol>>::CKeyLess, class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class CUtlSymbol, struct LocalPanelRegistration_t, int, class CDefLess<class CUtlSymbol>>::Node_t, int>, int>>::NewNode(struct CUtlMap<class CUtlSymbol, struct LocalPanelRegistration_t, int, class CDefLess<class CUtlSymbol>>::Node_t const*);

// 7. client.dll:0xb8b830 (4 chunks, 610 B)
template int CUtlRBTree<class panorama::CPanelPtr<class panorama::IUIPanel>, int, class CDefLess<class panorama::CPanelPtr<class panorama::IUIPanel>>, class CUtlMemory<struct UtlRBTreeNode_t<class panorama::CPanelPtr<class panorama::IUIPanel>, int>, int>>::NewNode(class panorama::CPanelPtr<class panorama::IUIPanel> const*);

// 8. client.dll:0xb90e90 (5 chunks, 605 B)
template int CUtlRBTree<struct CUtlMap<class panorama::CStyleSymbol, class panorama::CLabel*, int, class CDefLess<class panorama::CStyleSymbol>>::Node_t, int, class CUtlMap<class panorama::CStyleSymbol, class panorama::CLabel*, int, class CDefLess<class panorama::CStyleSymbol>>::CKeyLess, class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class panorama::CStyleSymbol, class panorama::CLabel*, int, class CDefLess<class panorama::CStyleSymbol>>::Node_t, int>, int>>::NewNode(struct CUtlMap<class panorama::CStyleSymbol, class panorama::CLabel*, int, class CDefLess<class panorama::CStyleSymbol>>::Node_t const*);

// 9. client.dll:0xb97ca0 (5 chunks, 611 B)
template int CUtlRBTree<struct CUtlMap<class panorama::CPanoramaSymbol, class CUtlBuffer*, int, class CDefLess<class panorama::CPanoramaSymbol>>::Node_t, int, class CUtlMap<class panorama::CPanoramaSymbol, class CUtlBuffer*, int, class CDefLess<class panorama::CPanoramaSymbol>>::CKeyLess, class CUtlMemory<struct UtlRBTreeNode_t<struct CUtlMap<class panorama::CPanoramaSymbol, class CUtlBuffer*, int, class CDefLess<class panorama::CPanoramaSymbol>>::Node_t, int>, int>>::NewNode(struct CUtlMap<class panorama::CPanoramaSymbol, class CUtlBuffer*, int, class CDefLess<class panorama::CPanoramaSymbol>>::Node_t const*);
