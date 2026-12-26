// src: RTTI CCheapFriendsAndFamilyDiscountTalent / str "discount_amount"
#include <cstdint>
class KeyValues {
public:
    int GetInt(const char* pKeyName, int nDefault);
};
class CDAC_Talent {
public:
    virtual ~CDAC_Talent();
    void Init();
    char unk8[0x50];
    KeyValues* m_pKeyValues; // 0x58
    char unk60[0x8];
};
static_assert(__builtin_offsetof(CDAC_Talent, m_pKeyValues) == 0x58, "layout");
class CCheapFriendsAndFamilyDiscountTalent : public CDAC_Talent {
public:
    void Init();
    int m_nDiscountAmount; // 0x68
};
void CCheapFriendsAndFamilyDiscountTalent::Init()
{
    CDAC_Talent::Init();
    m_nDiscountAmount = m_pKeyValues->GetInt("discount_amount", 0);
}
