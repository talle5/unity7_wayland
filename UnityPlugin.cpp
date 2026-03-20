#include "NuxGraphics/Renderer2D.h"
#include "launcher/Launcher.h"
#include <iostream>
#include <memory>
#include <wayfire/output.hpp>
#include <wayfire/per-output-plugin.hpp>
#include <wayfire/plugin.hpp>
#include <wayfire/render-manager.hpp>

// No Wayfire moderno, plugins que desenham no ecrã devem ter uma instância por "output" (monitor).
// Criamos primeiro a classe que representa o plugin num monitor específico.
class UnityShellPluginInstance : public wf::per_output_plugin_instance_t
{
    // O nosso motor de desenho e a barra lateral (Launcher) específicos para este monitor
    Renderer2D renderer;
    unity::launcher::Launcher launcher;

    // O "gancho" que nos permite desenhar no ecrã
    wf::effect_hook_t render_hook = [this]() {
        // Agora 'this->output' existe porque herdamos de per_output_plugin_instance_t
        auto size = output->get_screen_size();

        // 1. Garantir que o renderer sabe o tamanho atual do ecrã
        
            renderer.Resize((float)size.width, (float)size.height);
            // 2. Desenhar o Launcher!
            launcher.Draw(renderer, true);
        
    };

    public:
    // Esta função roda quando um novo monitor é detetado ou o plugin é ativado para este monitor
    void init() override
    {
        std::cout << "==========================================\n";
        std::cout << "[UNITY SHELL] Plugin iniciado no output: " << output->to_string() << "\n";
        std::cout << "==========================================\n";

        // Inicializar o Renderer (1x1 inicialmente, o render_hook ajusta-o)
        renderer.InitializeGL();

        // Configurar o Launcher inicial
        auto size = output->get_screen_size();
        launcher.SetGeometry(nux::Rect(0, 0, 64, size.height));

        // Pedir ao Wayfire para nos chamar sempre que for desenhar por cima das janelas
        output->render->add_effect(&render_hook, wf::OUTPUT_EFFECT_OVERLAY);
    }

    // Esta função roda quando o monitor é removido ou o plugin é desativado
    void fini() override
    {
        std::cout << "[UNITY SHELL] Removendo plugin do output: " << output->to_string() << "\n";
        output->render->rem_effect(&render_hook);
    }
};

// Finalmente, definimos o plugin principal como um rastreador que cria uma instância acima para
// cada monitor.
using UnityShellPlugin = wf::per_output_plugin_t<UnityShellPluginInstance>;

// A MACRO MÁGICA: É isto que diz ao Wayfire que esta classe é um plugin válido!
extern "C" {
wf::plugin_interface_t *newInstance() { return new UnityShellPlugin(); }
uint32_t getWayfireVersion() { return 2025'08'22; }
}