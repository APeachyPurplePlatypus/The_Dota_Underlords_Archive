#pragma once
// src: str "BlackBoxVersion001" (server.dll dependency list); public SDK iblackbox.h for the names.
//      Slots: client.dll:0x7bec60. guess: the split of the first slots (11 of IAppSystem)
#include "../appframework/iappsystem.h"

class IBlackBox : public IAppSystem {
public:
    virtual void Record(int nType, const char* pszMessage) = 0;   // slot 11 (+0x58)
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual const char* GetTypeName(int nType) = 0;               // slot 16 (+0x80)
    virtual int GetTypeCount() = 0;                               // slot 17 (+0x88)
};

extern IBlackBox* blackboxrecorder; // src: client.dll:0x118e7a8 (public SDK name)
