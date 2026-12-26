#pragma once
// Range-for over the children of a panel. Include it after the header that declares panorama::CPanel2D.
// Moved here unchanged from work/src/client.dll/include/p8_daily_challenge_events.h.
namespace panorama {
// src: guess - iterate a fixed snapshot of the container's child count.
template <class T>
struct PanelChildren {
    CPanel2D* parent;
    struct Iterator {
        CPanel2D* panel;
        int index;
        T* operator*() const { return static_cast<T*>(panel->GetChild(index)); }
        Iterator& operator++() { ++index; return *this; }
        bool operator!=(const Iterator& other) const { return panel != other.panel || index != other.index; }
    };
    Iterator begin() const { return {parent, 0}; }
    Iterator end() const { return {parent, parent->GetChildCount()}; }
};
} // namespace panorama
