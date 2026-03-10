// Exemplo conceitual da fusão
#include <meta/meta-backend.h>
#include <meta/display.h>
#include <meta/util.h>
// O teu Unity
#include "launcher/LauncherModel.h"

void on_mutter_start(MetaContext *context) {
    // 1. O Mutter já subiu o Wayland e o Display
    MetaDisplay *display = meta_context_get_display(context);

    // 2. Criar o "Corpo" do Launcher (usando GSK/GTK nodes)
    // Aqui injetamos o Unity 7
    auto unity_launcher = create_unity_launcher_actor();

    // 3. Adicionar ao Stage principal do Mutter
    ClutterActor *stage = meta_backend_get_stage(meta_context_get_backend(context));
    clutter_actor_add_child(stage, unity_launcher);

    std::cout << "Unity Shell integrado com sucesso no Mutter!" << std::endl;
}

int main(int argc, char **argv) {
    // Inicializa o Mutter como o coração do sistema
    g_autoptr(MetaContext) context = meta_create_context("Unity-Wayland");

    // Configura o sinal para quando o compositor estiver pronto
    g_signal_connect(context, "started", G_CALLBACK(on_mutter_start), NULL);

    meta_context_run_main_loop(context);
    return 0;
}