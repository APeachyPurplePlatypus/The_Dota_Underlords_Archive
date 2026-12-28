#pragma once
// What a panel tells the input engine at the start of a drag, the second argument of the event "DragStart".
// src: type name mac552 argument lists (client.dll:0xb2c070 names it); the four setters are called by client.dll:0x239270 and
//      0x16ae10. guess: the names of the methods (the script side of the event has displayPanel, offsetX, offsetY and
//      removePositionBeforeDrop), and that each setter follows its getter.

namespace panorama {

class IUIPanel;

class IDragStartCallbacks {
public:
    virtual IUIPanel* GetDisplayPanel() = 0;               // slot 0
    virtual void SetDisplayPanel(IUIPanel* pPanel) = 0;    // slot 1
    virtual int GetOffsetX() = 0;                          // slot 2
    virtual void SetOffsetX(int nOffset) = 0;              // slot 3
    virtual int GetOffsetY() = 0;                          // slot 4
    virtual void SetOffsetY(int nOffset) = 0;              // slot 5
    virtual bool GetRemovePositionBeforeDrop() = 0;        // slot 6
    virtual void SetRemovePositionBeforeDrop(bool b) = 0;  // slot 7
};

} // namespace panorama
