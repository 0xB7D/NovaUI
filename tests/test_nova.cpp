#include "nova/nova.hpp"
#include "showcase.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>

static int checks=0;
#define CHECK(x) do { ++checks; if (!(x)) { std::fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); std::exit(1); } } while(0)

struct Harness
{
    Nova::Theme theme;
    Harness()
    {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io=ImGui::GetIO();
        io.DisplaySize=ImVec2(800,680);
        io.IniFilename=nullptr;
        io.ConfigFlags|=ImGuiConfigFlags_NavEnableKeyboard;
        unsigned char* pixels=nullptr; int w=0,h=0;
        io.Fonts->GetTexDataAsRGBA32(&pixels,&w,&h);
        io.Fonts->SetTexID((ImTextureID)1);
        Nova::ApplyTheme(theme);
    }
    ~Harness() { ImGui::DestroyContext(); }
    void Run(const std::function<void()>& draw, float x=-100, float y=-100, int mouse=-1, const char* input=nullptr)
    {
        auto& io=ImGui::GetIO();
        io.DeltaTime=1.f/60.f;
        io.AddMousePosEvent(x,y);
        if (mouse!=-1) io.AddMouseButtonEvent(0,mouse!=0);
        if (input) io.AddInputCharactersUTF8(input);
        ImGui::NewFrame();
        ImGui::SetNextWindowPos(ImVec2(0,0));
        ImGui::SetNextWindowSize(io.DisplaySize);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,ImVec2(0,0));
        ImGui::Begin("test",nullptr,ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_NoMove|ImGuiWindowFlags_NoSavedSettings);
        draw();
        ImGui::End();
        ImGui::PopStyleVar();
        ImGui::Render();
        CHECK(ImGui::GetDrawData()->Valid);
    }
    void Click(const std::function<void()>& draw,float x,float y)
    {
        Run(draw,x,y,0);
        Run(draw,x,y,1);
        Run(draw,x,y,0);
        Run(draw,x,y,0);
    }
};

int main()
{
    Harness test;
    auto near=[](float a,float b) { return std::fabs(a-b)<.001f; };

    // Deterministic easing, duration, retargeting, zero-duration and finite-value behavior.
    CHECK(near(Nova::Ease(0,Nova::Easing::EaseOutCubic),0));
    CHECK(near(Nova::Ease(1,Nova::Easing::EaseInOutCubic),1));
    CHECK(near(Nova::Ease(.5f,Nova::Easing::EaseOutCubic),.875f));
    CHECK(near(Nova::Ease(.25f,Nova::Easing::EaseInOutCubic),.0625f));
    Nova::Tween tween;
    tween.Reset(0);
    CHECK(near(tween.Advance(1,.05f,.20f,Nova::Easing::Linear),.25f));
    CHECK(near(tween.Advance(1,.07f,.20f,Nova::Easing::Linear),.60f));
    CHECK(near(tween.Advance(0,0,.20f,Nova::Easing::Linear),.60f));
    CHECK(near(tween.Advance(0,.10f,.20f,Nova::Easing::Linear),.30f));
    CHECK(near(tween.Advance(0,.10f,.20f,Nova::Easing::Linear),0));
    CHECK(near(tween.Advance(7,0,0),7));
    CHECK(near(tween.Advance(9,-1,.20f),7));
    CHECK(near(tween.Advance(9,.20f,.20f),9));

    Nova::Theme motionTheme;
    Nova::PresentationAnimation presentation;
    presentation.Start(motionTheme);
    auto frame=presentation.Sample();
    CHECK(!frame.Finished && near(frame.Opacity,0) && near(frame.Scale,.96f));
    frame=presentation.Tick(.15f);
    CHECK(!frame.Finished && near(frame.Opacity,.875f) && near(frame.Scale,.995f));
    frame=presentation.Tick(.15f);
    CHECK(frame.Finished && near(frame.Opacity,1) && near(frame.Scale,1));
    CHECK(!presentation.BeginClose(motionTheme));
    motionTheme.Animations.Startup.ReverseOnClose=true;
    CHECK(presentation.BeginClose(motionTheme));
    frame=presentation.Tick(.075f);
    CHECK(!frame.Finished && near(frame.Opacity,.125f) && near(frame.Scale,.965f));
    frame=presentation.Tick(.075f);
    CHECK(frame.Finished && near(frame.Opacity,0) && near(frame.Scale,.96f));
    presentation.Start(motionTheme);
    presentation.Finish();
    CHECK(presentation.Sample().Finished && near(presentation.Sample().Opacity,1));
    motionTheme.Animations.Enabled=false;
    presentation.Start(motionTheme);
    CHECK(presentation.Sample().Finished && near(presentation.Sample().Opacity,1));
    CHECK(!presentation.BeginClose(motionTheme));
    motionTheme.Animations.Enabled=true;
    motionTheme.Animations.Startup.Fade=false;
    motionTheme.Animations.Startup.InitialScale=1;
    presentation.Start(motionTheme);
    CHECK(presentation.Sample().Finished && near(presentation.Sample().Opacity,1) && near(presentation.Sample().Scale,1));

    Nova::PanelAnimation panel;
    Nova::PanelFrame original{ImVec2(10,20),ImVec2(300,200),1,true};
    Nova::PanelFrame maximum{ImVec2(0,0),ImVec2(800,680),1,true};
    panel.Reset(original);
    panel.TransitionTo(maximum,Nova::PanelTransitionKind::Maximize);
    auto panelMid=panel.Tick(.11f);
    CHECK(!panelMid.Finished && panelMid.Size.x>original.Size.x && panelMid.Size.x<maximum.Size.x);
    panel.Tick(.11f);
    CHECK(panel.Sample().Finished && near(panel.Sample().Size.x,800));
    panel.TransitionTo(original,Nova::PanelTransitionKind::Restore);
    auto halfway=panel.Tick(.05f);
    panel.TransitionTo(maximum,Nova::PanelTransitionKind::Maximize);
    CHECK(near(panel.Sample().Size.x,halfway.Size.x));
    panel.Finish();
    CHECK(near(panel.Sample().Size.x,800));
    Nova::PanelFrame closed=maximum; closed.Opacity=0;
    panel.TransitionTo(closed,Nova::PanelTransitionKind::Close);
    CHECK(panel.Tick(.075f).Opacity<1);
    CHECK(panel.Tick(.075f).Finished && near(panel.Sample().Opacity,0));
    motionTheme.Animations.Enabled=false;
    panel.TransitionTo(original,Nova::PanelTransitionKind::Minimize,motionTheme);
    CHECK(panel.Sample().Finished && near(panel.Sample().Size.x,300));

    Nova::TitleBarConfig title;
    Nova::TitleBarResult result;
    Nova::WindowAction last=Nova::WindowAction::None;
    auto renderTitle=[&]()
    {
        result=Nova::TitleBar("title",title);
        if (result.Action!=Nova::WindowAction::None) last=result.Action;
    };
    for (int mask=0;mask<8;++mask)
    {
        title.ShowMinimize=(mask&1)!=0;
        title.ShowMaximize=(mask&2)!=0;
        title.ShowClose=(mask&4)!=0;
        for (int center=0;center<2;++center)
        for (int icon=0;icon<2;++icon)
        {
            title.CenterTitle=center!=0; title.ShowIcon=icon!=0;
            test.Run(renderTitle);
            CHECK(result.VisibleControls==int(title.ShowMinimize)+int(title.ShowMaximize)+int(title.ShowClose));
            CHECK(result.ContainsDragPoint(ImVec2(100,18)));
            CHECK(result.DragMax.x<=result.Max.x);
            CHECK(result.VisibleControls ? !result.ContainsDragPoint(ImVec2(790,18)) : result.ContainsDragPoint(ImVec2(790,18)));
        }
        const Nova::WindowAction actions[]={Nova::WindowAction::Minimize,Nova::WindowAction::MaximizeRestore,Nova::WindowAction::Close};
        int index=0;
        for (int bit=0;bit<3;++bit)
            if (mask&(1<<bit))
            {
                last=Nova::WindowAction::None;
                test.Click(renderTitle,result.DragMax.x+11+22*index,19);
                CHECK(last==actions[bit]);
                ++index;
            }
    }
    // A formerly enabled symbol option cannot introduce glyphs anymore.
    title.ShowMinimize=false; title.ShowMaximize=false; title.ShowClose=true;
    title.ShowSymbolsOnHover=true;
    float redWidth=0; bool foundSymbol=false;
    auto controlVisual=[&]()
    {
        auto* d=ImGui::GetWindowDrawList();
        const int start=d->VtxBuffer.Size;
        result=Nova::TitleBar("symbol-free",title);
        float left=10000,right=-10000;
        const ImU32 oldInk=ImGui::GetColorU32(ImVec4(.15f,.15f,.16f,.85f));
        for (int i=start;i<d->VtxBuffer.Size;++i)
        {
            auto& v=d->VtxBuffer[i];
            if (v.col==oldInk) foundSymbol=true;
            int r=int((v.col>>IM_COL32_R_SHIFT)&255),g=int((v.col>>IM_COL32_G_SHIFT)&255);
            if (r>140 && r>g+45)
            {
                if(v.pos.x<left) left=v.pos.x;
                if(v.pos.x>right) right=v.pos.x;
            }
        }
        redWidth=right-left;
    };
    test.Run(controlVisual);
    const float buttonX=result.DragMax.x+11;
    test.Run(controlVisual,buttonX,19,0);
    float defaultWidth=redWidth;
    for(int i=0;i<7;++i) test.Run(controlVisual,buttonX,19,1);
    CHECK(redWidth>0 && redWidth<defaultWidth);
    CHECK(!foundSymbol);
    for(int i=0;i<7;++i) test.Run(controlVisual,buttonX,19,0);
    CHECK(near(redWidth,defaultWidth));

    bool value=false;
    bool disabled=false;
    auto renderToggle=[&]()
    {
        Nova::ToggleOptions o; o.ShowLabel=false;
        Nova::Toggle("Toggle",&value,o);
        o.Enabled=false;
        Nova::Toggle("Disabled",&disabled,o);
    };
    test.Click(renderToggle,20,11);
    CHECK(value);
    test.Click(renderToggle,20,46);
    CHECK(!disabled);
    test.Click(renderToggle,20,11);
    CHECK(!value);

    int clicks=0;
    auto renderButton=[&]()
    {
        if (Nova::Button("Click")) ++clicks;
        Nova::ButtonOptions o; o.Enabled=false;
        if (Nova::Button("Disabled",o)) ++clicks;
    };
    test.Click(renderButton,20,15);
    CHECK(clicks==1);
    test.Click(renderButton,20,60);
    CHECK(clicks==1);

    for (auto style:{Nova::SliderStyle::Classic,Nova::SliderStyle::Integrated})
    {
        float slider=0.5f;
        auto draw=[&]()
        {
            Nova::SliderOptions o; o.ShowLabel=false; o.ShowValue=false; o.Width=300; o.Style=style; o.Step=.1f;
            Nova::SliderFloat("Value",&slider,0,1,o);
        };
        test.Click(draw,285,13);
        CHECK(slider>=.9f && slider<=1.f);
        test.Click(draw,12,13);
        CHECK(slider<=.1f && slider>=0);
        test.Click(draw,148,13);
        CHECK(std::fabs(slider-.5f)<.001f);
        slider=10;
        test.Run(draw);
        CHECK(slider==1);
    }

    float manual=.5f;
    auto manualSlider=[&]()
    {
        Nova::SliderOptions o; o.Width=300; o.ShowLabel=false; o.ShowValue=false; o.Step=.1f;
        Nova::SliderFloat("Manual",&manual,0,1,o);
    };
    test.Run(manualSlider,150,13,0);
    ImGui::GetIO().AddKeyEvent(ImGuiMod_Ctrl,true);
    test.Run(manualSlider,150,13,1);
    ImGui::GetIO().AddKeyEvent(ImGuiMod_Ctrl,false);
    test.Run(manualSlider,150,13,0);
    test.Run(manualSlider,150,13,0,"0.77");
    ImGui::GetIO().AddKeyEvent(ImGuiKey_Enter,true);
    test.Run(manualSlider,150,13,0);
    ImGui::GetIO().AddKeyEvent(ImGuiKey_Enter,false);
    test.Run(manualSlider,150,13,0);
    CHECK(std::fabs(manual-.8f)<.001f);
    auto inactiveSlider=[&]()
    {
        Nova::SliderOptions o; o.Enabled=false; o.Width=300; o.ShowLabel=false;
        Nova::SliderFloat("Disabled",&manual,0,1,o);
    };
    test.Click(inactiveSlider,20,13);
    CHECK(std::fabs(manual-.8f)<.001f);

    int selected=0;
    Nova::TabItem items[]={{"First"},{"Second"},{"Disabled",{},false}};
    auto renderTabs=[&]()
    {
        Nova::TabOptions o; o.Width=300;
        Nova::Tabs("tabs",items,3,&selected,o);
    };
    test.Click(renderTabs,150,20);
    CHECK(selected==1);
    test.Click(renderTabs,250,20);
    CHECK(selected==1);
    auto vertical=[&]()
    {
        Nova::TabOptions o; o.Orientation=Nova::TabOrientation::Vertical;
        Nova::Tabs("tabs2",items,3,&selected,o);
    };
    test.Click(vertical,50,20);
    CHECK(selected==0);
    test.Click(vertical,50,60);
    CHECK(selected==1);

    // Compact menu bar uses natural widths and leaves the remaining width empty.
    float firstX=0,secondX=0,disabledX=0;
    auto renderMenu=[&]()
    {
        Nova::TabOptions o;
        o.MenuBar=true; o.Height=26; o.Width=500;
        float left=10;
        float firstWidth=20+ImGui::CalcTextSize(items[0].Label).x;
        float secondWidth=20+ImGui::CalcTextSize(items[1].Label).x;
        float thirdWidth=20+ImGui::CalcTextSize(items[2].Label).x;
        firstX=left+firstWidth/2;
        secondX=left+firstWidth+4+secondWidth/2;
        disabledX=left+firstWidth+secondWidth+8+thirdWidth/2;
        Nova::Tabs("menubar",items,3,&selected,o);
    };
    test.Run(renderMenu);
    test.Click(renderMenu,firstX,17);
    CHECK(selected==0);
    test.Click(renderMenu,secondX,17);
    CHECK(selected==1);
    test.Click(renderMenu,disabledX,17);
    CHECK(selected==1);
    test.Click(renderMenu,470,17);
    CHECK(selected==1);

    // Dock fits its natural tab widths, even when Width is larger.
    auto renderDock=[&]()
    {
        Nova::TabOptions o;
        o.Dock=true; o.MenuBar=true; o.CenterDock=false; o.Height=26; o.Width=500;
        float left=4;
        float firstWidth=20+ImGui::CalcTextSize(items[0].Label).x;
        float secondWidth=20+ImGui::CalcTextSize(items[1].Label).x;
        float thirdWidth=20+ImGui::CalcTextSize(items[2].Label).x;
        firstX=left+firstWidth/2;
        secondX=left+firstWidth+4+secondWidth/2;
        disabledX=left+firstWidth+secondWidth+8+thirdWidth/2;
        Nova::Tabs("dock",items,3,&selected,o);
    };
    test.Run(renderDock);
    test.Click(renderDock,firstX,17);
    CHECK(selected==0);
    test.Click(renderDock,secondX,17);
    CHECK(selected==1);
    test.Click(renderDock,disabledX,17);
    CHECK(selected==1);
    test.Click(renderDock,470,17);
    CHECK(selected==1);

    // Centered dock retains left-to-right hit targets, independent of width cap.
    float dockLeft=0,dockRight=0;
    auto centeredDock=[&]()
    {
        Nova::TabOptions o;
        o.Dock=true; o.Height=26; o.Width=500;
        float firstWidth=20+ImGui::CalcTextSize(items[0].Label).x;
        float secondWidth=20+ImGui::CalcTextSize(items[1].Label).x;
        float thirdWidth=20+ImGui::CalcTextSize(items[2].Label).x;
        float width=firstWidth+secondWidth+thirdWidth+16;
        dockLeft=ImGui::GetCursorScreenPos().x+(ImGui::GetContentRegionAvail().x-width)/2;
        dockRight=dockLeft+width;
        firstX=dockLeft+4+firstWidth/2;
        secondX=dockLeft+8+firstWidth+secondWidth/2;
        disabledX=dockLeft+12+firstWidth+secondWidth+thirdWidth/2;
        Nova::Tabs("centeredDock",items,3,&selected,o);
    };
    test.Run(centeredDock);
    CHECK(std::fabs((dockLeft+dockRight)/2-400.0f)<1.0f);
    test.Click(centeredDock,firstX,17);
    CHECK(selected==0);
    test.Click(centeredDock,secondX,17);
    CHECK(selected==1);
    test.Click(centeredDock,disabledX,17);
    CHECK(selected==1);
    test.Click(centeredDock,dockLeft-10,17);
    CHECK(selected==1);
    test.Click(centeredDock,dockRight+10,17);
    CHECK(selected==1);

    // Stretched dock background spans its requested width, tabs stay centered.
    float drawnLeft=0,drawnRight=0;
    auto stretchedDock=[&]()
    {
        Nova::TabOptions o;
        o.Dock=true; o.StretchDock=true; o.Height=26; o.Width=500;
        auto* draw=ImGui::GetWindowDrawList();
        int before=draw->VtxBuffer.Size;
        Nova::Tabs("stretchedDock",items,3,&selected,o);
        drawnLeft=10000; drawnRight=-10000;
        for (int i=before;i<draw->VtxBuffer.Size;++i)
        {
            float x=draw->VtxBuffer[i].pos.x;
            if (x<drawnLeft) drawnLeft=x;
            if (x>drawnRight) drawnRight=x;
        }
    };
    test.Run(stretchedDock);
    CHECK(std::fabs(drawnLeft-150.0f)<2.0f);
    CHECK(std::fabs(drawnRight-650.0f)<2.0f);
    test.Click(stretchedDock,firstX,17);
    CHECK(selected==0);
    test.Click(stretchedDock,secondX,17);
    CHECK(selected==1);
    test.Click(stretchedDock,disabledX,17);
    CHECK(selected==1);
    test.Click(stretchedDock,170,17);
    CHECK(selected==1);
    test.Click(stretchedDock,630,17);
    CHECK(selected==1);

    // Check real selected-highlight vertices as the dock animates between tabs.
    Nova::Theme dockTheme;
    dockTheme.TabSelected=ImVec4(.1f,.8f,.2f,1);
    int animatedSelected=0;
    float indicatorX=0;
    auto animatedDock=[&]()
    {
        Nova::TabOptions o; o.Dock=true; o.StretchDock=true; o.Width=500; o.Height=26;
        auto* d=ImGui::GetWindowDrawList();
        int start=d->VtxBuffer.Size;
        Nova::Tabs("animatedDock",items,3,&animatedSelected,o,dockTheme);
        const ImU32 color=ImGui::GetColorU32(dockTheme.TabSelected);
        indicatorX=10000;
        for(int i=start;i<d->VtxBuffer.Size;++i)
            if(d->VtxBuffer[i].col==color && d->VtxBuffer[i].pos.x<indicatorX)
                indicatorX=d->VtxBuffer[i].pos.x;
    };
    test.Run(animatedDock);
    float startX=indicatorX;
    animatedSelected=1;
    test.Run(animatedDock);
    float intermediateX=indicatorX;
    CHECK(intermediateX>startX);
    for(int i=0;i<16;++i) test.Run(animatedDock);
    float endX=indicatorX;
    CHECK(endX>intermediateX && endX<10000);
    animatedSelected=0;
    test.Run(animatedDock);
    CHECK(indicatorX<endX && indicatorX>startX);
    dockTheme.Animations.DockSelection=0;
    test.Run(animatedDock);
    CHECK(near(indicatorX,startX));

    int contentPage=0;
    float pageAlpha=0;
    auto renderFade=[&]()
    {
        pageAlpha=Nova::TabContentAlpha("fade",contentPage);
    };
    test.Run(renderFade);
    CHECK(near(pageAlpha,1));
    contentPage=1;
    test.Run(renderFade);
    CHECK(pageAlpha>0 && pageAlpha<1);
    for(int i=0;i<10;++i) test.Run(renderFade);
    CHECK(near(pageAlpha,1));
    test.Run([&]()
    {
        const float before=ImGui::GetStyle().Alpha;
        Nova::BeginTabContent("scope",0);
        Nova::EndTabContent();
        CHECK(near(ImGui::GetStyle().Alpha,before));
    });

    char buffer[32]="hello";
    auto renderText=[&]()
    {
        Nova::TextBoxOptions o; o.ShowLabel=false; o.Width=300; o.ClearButton=true;
        Nova::TextBox("text",buffer,sizeof(buffer),o);
    };
    test.Click(renderText,285,16);
    CHECK(buffer[0]=='\0');
    test.Click(renderText,15,16);
    test.Run(renderText,15,16,0,"Nova");
    CHECK(std::strcmp(buffer,"Nova")==0);
    test.Click(renderText,285,16);
    CHECK(buffer[0]=='\0');
    char text[64]="";
    for(auto mode:{Nova::TextMode::SingleLine,Nova::TextMode::MultiLine,Nova::TextMode::Password,Nova::TextMode::Numeric})
        test.Run([&]()
        {
            Nova::TextBoxOptions o; o.Mode=mode; o.Placeholder="Placeholder";
            Nova::TextBox("mode",text,sizeof(text),o);
        });

    test.theme.Scale=1.5f;
    Nova::ApplyTheme(test.theme);
    const auto size=ImGui::GetStyle().ScrollbarSize;
    Nova::ApplyTheme(test.theme);
    CHECK(ImGui::GetStyle().ScrollbarSize==size);
    CHECK(ImGui::GetStyle().FrameRounding==12);

    Showcase showcase;
    for (auto orientation:{Nova::TabOrientation::Horizontal,Nova::TabOrientation::Vertical})
    for (int page=0;page<4;++page)
    {
        showcase.Orientation=orientation;
        showcase.Selected=page;
        ImGui::NewFrame();
        showcase.Draw(ImGui::GetIO().DisplaySize,false);
        ImGui::Render();
        CHECK(ImGui::GetDrawData()->TotalVtxCount>0);
    }

    // The renderer-facing transform changes both vertices and clipping coordinates.
    test.Run([](){ Nova::Button("Presentation sample"); });
    auto* data=ImGui::GetDrawData();
    CHECK(data->CmdListsCount>0);
    auto* list=data->CmdLists[0];
    CHECK(list->VtxBuffer.Size>0 && list->CmdBuffer.Size>0);
    const auto vertex=list->VtxBuffer[0];
    const auto clip=list->CmdBuffer[0].ClipRect;
    const float centerX=data->DisplayPos.x+data->DisplaySize.x*.5f;
    Nova::ApplyPresentation(data,Nova::PresentationFrame{.5f,.96f,false});
    CHECK(near(list->VtxBuffer[0].pos.x,centerX+(vertex.pos.x-centerX)*.96f));
    CHECK(near(list->CmdBuffer[0].ClipRect.x,centerX+(clip.x-centerX)*.96f));
    const int alpha=(vertex.col>>IM_COL32_A_SHIFT)&255;
    const int newAlpha=(list->VtxBuffer[0].col>>IM_COL32_A_SHIFT)&255;
    CHECK(std::abs(newAlpha-int(alpha*.5f+.5f))<=1);

    std::printf("Nova UI: %d checks passed.\n",checks);
}
