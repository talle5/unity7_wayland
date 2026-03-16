#pragma once
#include "AbstractLauncherIcon.h"
#include <functional>
#include <memory>

namespace nux
{
class BaseTexture;

namespace animation
{
class Animation
{
    public:
    enum class State { Running, Stopped };
};
}
}

// Resolve o conflito de declaração do GdkPixbuf e Dbusmenu
// Em vez de "struct _GdkPixbuf", usamos apenas a forward declaration simples
// typedef struct _GdkPixbuf GdkPixbuf;
using DbusmenuMenuitem = struct _DbusmenuMenuitem;
using DbusmenuClient   = struct _DbusmenuClient;
class GtkIconTheme;

namespace unity::launcher
{

class LauncherIcon : public AbstractLauncherIcon
{
    public:
    std::function<void(int)> on_needs_redraw;
    std::function<void()> on_remove;
    std::function<void()> on_position_saved;

    // Ajustado para o construtor da base que você tem aí
    LauncherIcon(IconType type) : AbstractLauncherIcon()
    {
        // Se a sua AbstractLauncherIcon não recebe o type no construtor,
        // definimos via variável protegida se necessário
    }

    ~LauncherIcon() override = default;

    void EmitNeedsRedraw(int monitor = -1) const
    {
        if (!on_needs_redraw)
            return;
        on_needs_redraw(monitor);
    }

    void EmitRemove()
    {
        if (on_remove)
            on_remove();
    }

    void Stick(bool save = true) override
    {
        if (_sticky && !save)
            return;
        _sticky = true;
        if (save && on_position_saved)
            on_position_saved();
        SetQuirk(Quirk::VISIBLE, true);
    }

    void UnStick() override { _sticky = false; }
    [[nodiscard]] bool IsSticky() const override { return _sticky; }
    [[nodiscard]] bool IsVisible() const override { return true; }
    [[nodiscard]] virtual unsigned long IconSortPriority() const { return 0; }

    // Implementações que faltavam da AbstractLauncherIcon
    void ShowTooltip() override {}
    void HideTooltip() override {}
    void PromptHideTooltip() override {}
    void SetShortcut(unsigned long shortcut) override {}
    unsigned long GetShortcut() override { return 0; }
    void SetSortPriority(int priority) override {}
    bool OpenQuicklist(bool select_first_item = false, int monitor = -1,
                       bool restore_input_focus = false) override
    { return false; }
    void CloseQuicklist() override {}
    void SetCenter(nux::Point3D<float> const &center, int monitor) override {}
    void ResetCenters(int monitor = -1) override {}
    nux::Point3D<float> GetCenter(int monitor) override { return nux::Point3D<float>(); }
    nux::Point3D<float> GetSavedCenter(int monitor) override { return nux::Point3D<float>(); }
    void SaveCenter() override {}
    void Activate(ActionArg arg) override {}
    void OpenInstance(ActionArg arg) override {}
    int SortPriority() override { return 0; }
    void SetOrder(int order) override {}
    WindowList Windows() override { return WindowList(); }
    WindowList WindowsForMonitor(int monitor) override { return WindowList(); }
    WindowList WindowsOnViewport() override { return WindowList(); }
    [[nodiscard]] bool WindowVisibleOnMonitor(int monitor) const override { return false; }
    [[nodiscard]] bool WindowVisibleOnViewport() const override { return false; }
    [[nodiscard]] size_t WindowsVisibleOnMonitor(int monitor) const override { return 0; }
    [[nodiscard]] size_t WindowsVisibleOnViewport() const override { return 0; }
    float PresentUrgency() override { return 0.0f; }
    float GetProgress() override { return 0.0f; }
    bool ShowInSwitcher(bool current) override { return false; }
    [[nodiscard]] bool AllowDetailViewInSwitcher() const override { return false; }
    unsigned long SwitcherPriority() override { return 0; }
    [[nodiscard]] bool GetQuirk(Quirk quirk, int monitor = -1) const override { return false; }
    void SetQuirk(Quirk quirk, bool active, int monitor) override {}
    [[nodiscard]] float GetQuirkProgress(Quirk quirk, int monitor) const override { return 0.0f; }
    void SetQuirkDuration(Quirk quirk, unsigned duration, int monitor = -1) override {}
    void SkipQuirkAnimation(Quirk quirk, int monitor = -1) override {}
    [[nodiscard]] IconType GetIconType() const override { return IconType::NONE; }
    [[nodiscard]] std::string RemoteUri() const override { return ""; }
    void SendDndEnter() override {}
    void SendDndLeave() override {}
    void InsertEntryRemote(LauncherEntryRemote::Ptr const &remote) override {}
    void RemoveEntryRemote(LauncherEntryRemote::Ptr const &remote) override {}
    [[nodiscard]] std::string DesktopFile() const override { return ""; }
    [[nodiscard]] bool IsVisibleOnMonitor(int monitor) const override { return true; }
    void SetVisibleOnMonitor(int monitor, bool visible) override {}
    void AboutToRemove() override {}
    void PerformScroll(ScrollDirection direction, unsigned long timestamp) override {}

    // Implementações da IconTextureSource
    [[nodiscard]] nux::RGBA BackgroundColor() const override
    { return nux::RGBA(1.0f, 1.0f, 1.0f, 1.0f); }
    nux::RGBA GlowColor() override { return nux::RGBA(1.0f, 1.0f, 1.0f, 1.0f); }
    nux::IOpenGLBaseTexture *TextureForSize(int size) override { return nullptr; }

    // Corrigindo o erro de "Quirk has not been declared"
    void SetQuirk(Quirk quirk, bool active) { SetQuirk(quirk, active, 0); }

    void ResetQuirk(Quirk quirk)
    {
        // Implementação vazia
    }

    void UpdateQuirkTimeMultiplier(double multiplier)
    {
        // Implementação vazia
    }

    // Stubs com tipos corrigidos
    virtual std::shared_ptr<nux::BaseTexture> TextureFromPixbuf(GdkPixbuf *, int, bool = true)
    { return nullptr; }
    virtual void ColorForIcon(GdkPixbuf *, nux::RGBA &bg, nux::RGBA &glow)
    {
        bg   = nux::RGBA(1.0f, 1.0f, 1.0f, 1.0f);
        glow = nux::RGBA(0.8f, 0.8f, 0.8f, 0.5f);
    }

    protected:
    bool _sticky{false};
};

} // namespace unity::launcher
