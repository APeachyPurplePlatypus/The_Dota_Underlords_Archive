// src: str "-enable_2gb_morphs"
class CCommandLine {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual bool HasParm(const char *pszParm) const;
};
extern "C" __declspec(dllimport) bool Plat_NeedsLowFragmentation();
extern "C" __declspec(dllimport) CCommandLine *CommandLine();
bool g_bDisable2GBMorphs = Plat_NeedsLowFragmentation() && !CommandLine()->HasParm("-enable_2gb_morphs");
