#pragma once

// Includes fundamentais para evitar erros de tipos não declarados
#include <functional>
#include <memory>

#include "AbstractLauncherIcon.h"

// Resolve o erro de "std::shared_ptr<BaseTexture>" e "nux::animation"
namespace nux {
    class BaseTexture;

    namespace animation {
        class Animation {
        public:
            enum class State { Running, Stopped };
        };
    }
}

// Resolve o conflito de declaração do GdkPixbuf e Dbusmenu
// Em vez de "struct _GdkPixbuf", usamos apenas a forward declaration simples
// typedef struct _GdkPixbuf GdkPixbuf;
typedef struct _DbusmenuMenuitem DbusmenuMenuitem;
typedef struct _DbusmenuClient DbusmenuClient;
class GtkIconTheme;


namespace unity::launcher {

class LauncherIcon : public AbstractLauncherIcon {
public:

    std::function<void(int)> on_needs_redraw;
    std::function<void()> on_remove;
    std::function<void()> on_position_saved;

    // Ajustado para o construtor da base que você tem aí
    LauncherIcon(IconType type) : AbstractLauncherIcon(), _sticky(false) {
        // Se a sua AbstractLauncherIcon não recebe o type no construtor,
        // definimos via variável protegida se necessário
    }

    ~LauncherIcon() override = default;

    void EmitNeedsRedraw(int monitor = -1) const {
        if (!on_needs_redraw) return;
        on_needs_redraw(monitor);
    }

    void EmitRemove() {
        if (on_remove) on_remove();
    }

    void Stick(bool save = true) {
        if (_sticky && !save) return;
        _sticky = true;
        if (save && on_position_saved) on_position_saved();
        SetQuirk(Quirk::VISIBLE, true);
    }

    void UnStick() { _sticky = false; }
    bool IsSticky() const { return _sticky; }
    virtual bool IsVisible() const { return true; }
    virtual uint64_t IconSortPriority() const { return 0; }

    // Corrigindo o erro de "Quirk has not been declared"
    void SetQuirk(Quirk quirk, bool active) {
        SetQuirk(quirk, active, 0);
    }

    // Override precisa bater exatamente com a assinatura da classe pai
    void SetQuirk(Quirk quirk, bool active, int monitor) override {
        // Implementação vazia por agora para focar na compilação
    }

    void ResetQuirk(Quirk quirk) {
        // Implementação vazia
    }

    void UpdateQuirkTimeMultiplier(double multiplier) {
        // Implementação vazia
    }

    // Stubs com tipos corrigidos
    virtual std::shared_ptr<nux::BaseTexture> TextureFromPixbuf(GdkPixbuf*, int, bool = true) { return nullptr; }
    virtual void ColorForIcon(GdkPixbuf*, nux::RGBA& bg, nux::RGBA& glow) {
        bg = nux::RGBA(1.0f, 1.0f, 1.0f, 1.0f);
        glow = nux::RGBA(0.8f, 0.8f, 0.8f, 0.5f);
    }

protected:
    bool _sticky;
};

} // namespace unity::launcher
