#include "showcase.hpp"

Showcase::Showcase()
{
    Title.Title = "Nova UI";
    Title.CenterTitle = true;
    Title.ShowIcon = true;
}

Nova::TitleBarResult Showcase::Draw(ImVec2 clientSize, bool maximized)
{
    auto& t = Theme;
    auto px = [&](float n) { return n * t.Scale; };
    Title.Maximized = maximized;
    ImGui::SetNextWindowPos(ImVec2(0,0));
    ImGui::SetNextWindowSize(clientSize);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,ImVec2(0,0));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding,0);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize,0);
    ImGui::Begin("##NovaHost",nullptr,ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_NoMove|
                 ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoScrollbar|ImGuiWindowFlags_NoScrollWithMouse);
    // Keep the caption and dock in the non-scrolling area.
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing,ImVec2(ImGui::GetStyle().ItemSpacing.x,0));
    Nova::TitleBarResult result = Nova::TitleBar("caption",Title,t);
    const Nova::TabItem tabs[] = {{"General"},{"Inputs"},{"Appearance"},{"Title bar"}};
    Nova::TabOptions options;
    options.Orientation = Orientation;
    if (options.Orientation==Nova::TabOrientation::Horizontal)
    {
        options.Dock = true;
        options.CenterDock = true;
        options.StretchDock = true;
        options.Width = (result.Max.x-result.Min.x)/t.Scale-40.0f;
        if (options.Width < 1.0f) options.Width = 1.0f;
        options.EqualWidth = false;
        options.Height = 26.0f;
        options.Spacing = 4.0f;
        ImGui::SetCursorScreenPos(ImVec2(result.Min.x,result.Max.y+px(10)));
        Nova::Tabs("navigation",tabs,4,&Selected,options,t);
    }
    ImGui::PopStyleVar(4);
    // Only page content scrolls. Horizontal navigation remains pinned at the top.
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,ImVec2(px(20),px(16)));
    ImGui::BeginChild("##workspace",ImVec2(0,0),ImGuiChildFlags_AlwaysUseWindowPadding);
    ImGui::PopStyleVar();
    if (options.Orientation==Nova::TabOrientation::Vertical)
    {
        Nova::Tabs("navigation",tabs,4,&Selected,options,t);
        ImGui::SameLine();
        ImGui::BeginChild("##page",ImVec2(0,0));
    }

    Nova::BeginTabContent("page-fade",Selected,t);
    Nova::ToggleOptions toggle;
    toggle.AlignRight = true;
    if (Selected==0)
    {
        Nova::Toggle("Enable feature",&Enabled,toggle,t);
        Nova::Toggle("Automatic updates",&Automatic,toggle,t);
        if (Nova::Toggle("Smooth animations",&Smooth,toggle,t))
            t.Animations.Enabled = Smooth;
        Nova::ToggleOptions unavailable = toggle;
        unavailable.Enabled = false;
        bool off = false;
        Nova::Toggle("Unavailable option",&off,unavailable,t);
        ImGui::Spacing();
        ImGui::Separator();
        Nova::SliderOptions classic;
        classic.Format = "%.1f%%";
        Nova::SliderFloat("Volume",&Volume,0,100,classic,t);
        Nova::SliderOptions integrated;
        integrated.Style = Nova::SliderStyle::Integrated;
        integrated.Format = "%.2fx";
        integrated.Step = .05f;
        Nova::SliderFloat("Speed",&Speed,.25f,5.f,integrated,t);
        ImGui::Spacing();
        Nova::ButtonOptions primary;
        primary.Accent = true;
        primary.Size = ImVec2(120,36);
        if (Nova::Button("Apply",primary,t)) ++Saves;
        ImGui::SameLine();
        if (Nova::Button("Reset",{},t))
        {
            Volume=65; Speed=1.5f; Enabled=true; Automatic=false; Smooth=true;
            t.Animations.Enabled=true; t.AnimationSeconds=-1.0f; Saves=0;
        }
        ImGui::SameLine();
        Nova::ButtonOptions disabled; disabled.Enabled=false;
        Nova::Button("Disabled",disabled,t);
    }
    else if (Selected==1)
    {
        Nova::TextBox("Username",Username,sizeof(Username),{},t);
        Nova::TextBoxOptions search;
        search.Placeholder = "Search...";
        search.ClearButton = true;
        Nova::TextBox("Search",Search,sizeof(Search),search,t);
        Nova::TextBoxOptions description;
        description.Mode = Nova::TextMode::MultiLine;
        description.Placeholder = "Description...";
        description.Height = 100;
        Nova::TextBox("Description",Description,sizeof(Description),description,t);
        Nova::TextBoxOptions password;
        password.Mode = Nova::TextMode::Password;
        password.Placeholder = "Password...";
        Nova::TextBox("Password",Password,sizeof(Password),password,t);
    }
    else if (Selected==2)
    {
        bool vertical = Orientation==Nova::TabOrientation::Vertical;
        if (Nova::Toggle("Vertical navigation",&vertical,toggle,t))
            Orientation = vertical ? Nova::TabOrientation::Vertical : Nova::TabOrientation::Horizontal;
        Nova::Toggle("Startup animation",&t.Animations.Startup.Enabled,toggle,t);
        Nova::Toggle("Animate close",&t.Animations.Startup.ReverseOnClose,toggle,t);
        if (Nova::Button("Replay startup",{},t))
            RequestStartupReplay=true;
        Nova::SliderOptions slider; slider.Step=1; slider.Format="%.0f px";
        if (Nova::SliderFloat("Corner radius",&t.Rounding,0,16,slider,t))
            RequestThemeApply = true;
        if (ImGui::ColorEdit3("Accent color",&t.Accent.x,ImGuiColorEditFlags_NoInputs))
            RequestThemeApply=true;
        if (Nova::Button("Restore default theme",{},t))
        {
            const float scale=t.Scale;
            t=Nova::DefaultTheme(); t.Scale=scale;
            Smooth=true; RequestThemeApply=true;
        }
    }
    else if (Selected==3)
    {
        Nova::Toggle("Show minimize",&Title.ShowMinimize,toggle,t);
        Nova::Toggle("Show maximize",&Title.ShowMaximize,toggle,t);
        Nova::Toggle("Show close",&Title.ShowClose,toggle,t);
        Nova::Toggle("Centered title",&Title.CenterTitle,toggle,t);
        Nova::Toggle("Application icon",&Title.ShowIcon,toggle,t);
        if (Nova::Button("Reset title bar",{},t))
        {
            Title = Nova::TitleBarConfig{};
            Title.Title = "Nova UI"; Title.ShowIcon = true; Title.CenterTitle = true;
        }
    }
    Nova::EndTabContent();
    // Orientation can change during this frame. End the child using the layout we began.
    if (options.Orientation==Nova::TabOrientation::Vertical)
        ImGui::EndChild();
    ImGui::EndChild();
    ImGui::End();
    return result;
}
