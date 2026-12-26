// src: RTTI CDAC_UI_Randomized_Children, client.dll 0x1e1660.
// The panel factory at 0x1e1350 constructs a CUniformRandomStream at +0x20.
#include "source2/panorama_panel2d.h"
#include "source2/vstdlib_random.h"

using namespace panorama;

// src: imp vstdlib.dll CUniformRandomStream (only the virtual interface is used here).
class __declspec(dllimport) CUniformRandomStream : public IUniformRandomStream {
public:
    void SetSeed(int seed) override;
    float RandomFloat(float low, float high) override;
    int RandomInt(int low, int high) override;
    float RandomFloatExp(float low, float high, float exponent) override;
};

class CDAC_UI_Randomized_Children : public CPanel2D {
public:
    void ShowRandomChild();
    bool OnRandomizeChildren(int nOffset); // src: client.dll:0x1e1730 event "DACRandomizeChildren"

    CUniformRandomStream m_RandomStream;
};

// src: guess - select one child and hide all its siblings.
void CDAC_UI_Randomized_Children::ShowRandomChild() {
    const int count = GetChildCount();
    if (count <= 0)
        return;

    const int selected = m_RandomStream.RandomInt(0, GetChildCount() - 1) % count;
    for (int i = 0; i < count; ++i) {
        if (selected == i)
            GetChild(i)->m_pPanel->SetVisible(true);
        else
            GetChild(i)->m_pPanel->SetVisible(false);
    }
}

bool CDAC_UI_Randomized_Children::OnRandomizeChildren(int nOffset) {
    const int count = GetChildCount();
    if (count <= 0)
        return true;

    const int selected = (m_RandomStream.RandomInt(0, GetChildCount() - 1) + nOffset) % count;
    for (int i = 0; i < count; ++i) {
        if (selected == i)
            GetChild(i)->m_pPanel->SetVisible(true);
        else
            GetChild(i)->m_pPanel->SetVisible(false);
    }
    return true;
}
