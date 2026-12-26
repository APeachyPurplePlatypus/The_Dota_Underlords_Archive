// src: RTTI (.?AVCAnimGraphNetworkedVariables@@ in server.dll);
//      schema (work/schemas/server.dll.json: CAnimGraphNetworkedVariables::m_flLastTeleportTime +0x128).
//      disasm server.dll:0x3e6590 (71 B standalone).
// Canonical recipe: area=engine (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include <stddef.h>
#include <stdint.h>

struct NetworkFieldPathIndex_t {
    uint16_t m_Value;
    NetworkFieldPathIndex_t() : m_Value(0xFFFF) {}
};

class CAnimGraphNetworkedVariables {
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
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, NetworkFieldPathIndex_t nChainIdx); // slot 45 (+0x168)

    void SetLastTeleportTime(float flTime);

    uint64_t m_vars[0x24];          // +0x008..+0x128
    float m_flLastTeleportTime;     // +0x128
};
static_assert(offsetof(CAnimGraphNetworkedVariables, m_flLastTeleportTime) == 0x128, "m_flLastTeleportTime");

void CAnimGraphNetworkedVariables::SetLastTeleportTime(float flTime) {
    if (m_flLastTeleportTime != flTime) {
        NetworkStateChanged(offsetof(CAnimGraphNetworkedVariables, m_flLastTeleportTime), -1, NetworkFieldPathIndex_t());
        m_flLastTeleportTime = flTime;
    }
}
