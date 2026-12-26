// src: RTTI (CAnimGraphNetworkedVariables), server.dll:0x3e6170 (130 B)
#include <cstdint>

struct NetworkFieldPathIndex_3e6170 {
    int16_t m_Value;
    NetworkFieldPathIndex_3e6170() : m_Value(-1) {}
};

class CAnimGraphNetworkedVariables_3e6170 {
public:
    virtual void Slot0();  virtual void Slot1();  virtual void Slot2();  virtual void Slot3();
    virtual void Slot4();  virtual void Slot5();  virtual void Slot6();  virtual void Slot7();
    virtual void Slot8();  virtual void Slot9();  virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, NetworkFieldPathIndex_3e6170 nChainIdx); // slot 45 (+0x168)

    void SetBoolVariable(int32_t nCategory, int32_t nIndex, uint8_t bValue);

    int32_t m_nCount08;        // +0x08
    uint32_t m_nReserved0c;    // +0x0c
    uint8_t* m_pData08;        // +0x10
    uint8_t m_aMid[0x98 - 0x18];
    int32_t m_nCount98;        // +0x98
    uint32_t m_nReserved9c;    // +0x9c
    uint8_t* m_pData98;        // +0xa0
};

void CAnimGraphNetworkedVariables_3e6170::SetBoolVariable(int32_t nCategory, int32_t nIndex, uint8_t bValue) {
    switch (nCategory) {
    case 0:
        if (m_pData08[nIndex] != bValue) {
            NetworkStateChanged(0x08, nIndex, NetworkFieldPathIndex_3e6170());
            m_pData08[nIndex] = bValue;
        }
        break;
    case 1:
        if (m_pData98[nIndex] != bValue) {
            NetworkStateChanged(0x98, nIndex, NetworkFieldPathIndex_3e6170());
            m_pData98[nIndex] = bValue;
        }
        break;
    }
}
