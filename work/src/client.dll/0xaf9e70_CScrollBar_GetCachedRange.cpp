// src: RTTI CScrollBar@panorama
#include <stdint.h>

class CScrollBarBase {
public:
    virtual ~CScrollBarBase();
    uint64_t m_BaseFields[3];
    void UpdateThumbRange();
};

class CScrollBarMixin {
public:
    virtual double GetCachedRange() = 0;
    uint64_t m_MixinFields[7];
    double m_flCachedRange;
};

class CScrollBar : public CScrollBarBase, public CScrollBarMixin {
public:
    double GetCachedRange() override;
};

double CScrollBar::GetCachedRange() {
    if (m_flCachedRange == 0.0) {
        UpdateThumbRange();
        return m_flCachedRange;
    }
    return m_flCachedRange;
}