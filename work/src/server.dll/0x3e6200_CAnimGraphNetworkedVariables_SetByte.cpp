// src: RTTI (CAnimGraphNetworkedVariables), server.dll:0x3e6200 (130 B)
#include <cstdint>

struct NetworkFieldPathIndex_3e6200 {
    int16_t m_Value;
    NetworkFieldPathIndex_3e6200() : m_Value(-1) {}
};

class CAnimGraphNetworkedVariables_3e6200 {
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
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, NetworkFieldPathIndex_3e6200 nChainIdx); // slot 45 (+0x168)

    void SetByteVariable(int32_t nCategory, int32_t nIndex, uint8_t nValue);

    uint8_t m_aHead[0x20 - 0x08];
    int32_t m_nCount20;        // +0x20
    uint32_t m_nReserved24;    // +0x24
    uint8_t* m_pData20;        // +0x28
    uint8_t m_aMid[0xb0 - 0x30];
    int32_t m_nCountb0;        // +0xb0
    uint32_t m_nReservedb4;    // +0xb4
    uint8_t* m_pDatab0;        // +0xb8
};

void CAnimGraphNetworkedVariables_3e6200::SetByteVariable(int32_t nCategory, int32_t nIndex, uint8_t nValue) {
    switch (nCategory) {
    case 0:
        if (m_pData20[nIndex] != nValue) {
            NetworkStateChanged(0x20, nIndex, NetworkFieldPathIndex_3e6200());
            m_pData20[nIndex] = nValue;
        }
        break;
    case 1:
        if (m_pDatab0[nIndex] != nValue) {
            NetworkStateChanged(0xb0, nIndex, NetworkFieldPathIndex_3e6200());
            m_pDatab0[nIndex] = nValue;
        }
        break;
    }
}
