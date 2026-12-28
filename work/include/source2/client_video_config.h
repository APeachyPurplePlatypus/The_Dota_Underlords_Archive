#pragma once
// The convars that are kept in the video config ("setting.<name>"). src: client.dll:0x820470, 0x8205c0
class KeyValues;

class CVideoConfigConVars { // guess: name
public:
    void Read(KeyValues* pConfig);  // src: client.dll:0x820470
    void Write(KeyValues* pConfig); // src: client.dll:0x8205c0
};

// guess: name; derives the 3D render scale from the recommended height.
void ApplyRecommendedViewportScale(KeyValues* pSettings); // src: client.dll:0x820700
