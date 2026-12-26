#pragma once
// src: public/vstdlib/random.h (Source SDK 2013): the uniform random stream interface and the game DLL's `random`
//      pointer (game/server/util.cpp `IUniformRandomStream *random`; server.dll:0x11a6f38, read by
//      CBasePlayer::UpdateGeigerCounter 0x8e6991 and called through slot 2 = RandomInt(0, 3)).
//      server_env_spark.h reads the same pointer through its own earlier stand-in (IEnvSparkRandomStream).

class IUniformRandomStream {
public:
    // Sets the seed of the random number generator
    virtual void SetSeed(int iSeed) = 0;

    // Generates random numbers
    virtual float RandomFloat(float flMinVal = 0.0f, float flMaxVal = 1.0f) = 0;
    virtual int RandomInt(int iMinVal, int iMaxVal) = 0;
    virtual float RandomFloatExp(float flMinVal = 0.0f, float flMaxVal = 1.0f, float flExponent = 1.0f) = 0;
};

extern IUniformRandomStream* random; // src: server.dll:0x11a6f38
