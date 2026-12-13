#pragma once
#include "nova/nova.hpp"

struct Showcase
{
    Nova::Theme Theme;
    Nova::TitleBarConfig Title;
    Nova::TabOrientation Orientation = Nova::TabOrientation::Horizontal;
    float Volume = 65.0f;
    float Speed = 1.5f;
    float Opacity = .85f;
    bool Enabled = true;
    bool Automatic = false;
    bool Smooth = true;
    bool UseIcon = true;
    char Username[128] = "Guest";
    char Search[128] = "";
    char Description[512] = "";
    char Password[128] = "";
    int Selected = 0;
    int Saves = 0;
    bool RequestThemeApply = false;
    bool RequestStartupReplay = false;

    Showcase();
    Nova::TitleBarResult Draw(ImVec2 clientSize, bool maximized);
};
