// src: RTTI (CAnimGraphNetworkedVariables), server.dll:0x3e6330 (142 B)
#include <cstdint>
#include <cstring>

struct NetworkFieldPathIndex_3e6330 {
    int16_t m_Value;
    NetworkFieldPathIndex_3e6330() : m_Value(-1) {}
};

class CAnimGraphNetworkedVariables_3e6330 {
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
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, NetworkFieldPathIndex_3e6330 nChainIdx); // slot 45 (+0x168)

    void SetFloatVariable(int32_t nCategory, int32_t nIndex, float flValue);

    uint8_t m_aHead[0x50 - 0x08];
    int32_t m_nCount50;        // +0x50
    uint32_t m_nReserved54;    // +0x54
    float* m_pData50;          // +0x58
    uint8_t m_aMid[0xe0 - 0x60];
    int32_t m_nCounte0;        // +0xe0
    uint32_t m_nReservede4;    // +0xe4
    float* m_pDatae0;          // +0xe8
};

void CAnimGraphNetworkedVariables_3e6330::SetFloatVariable(int32_t nCategory, int32_t nIndex, float flValue) {
    switch (nCategory) {
    case 0:
        if (std::memcmp(&m_pData50[nIndex], &flValue, sizeof(float)) != 0) {
            NetworkStateChanged(0x50, nIndex, NetworkFieldPathIndex_3e6330());
            m_pData50[nIndex] = flValue;
        }
        break;
    case 1:
        if (std::memcmp(&m_pDatae0[nIndex], &flValue, sizeof(float)) != 0) {
            NetworkStateChanged(0xe0, nIndex, NetworkFieldPathIndex_3e6330());
            m_pDatae0[nIndex] = flValue;
        }
        break;
    }
}
