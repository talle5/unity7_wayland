#include <miral/runner.h>
#include <miral/minimal_window_manager.h>
#include <miral/set_window_management_policy.h>
#include <miral/add_init_callback.h>
#include <iostream>

int main(int argc, char const* argv[])
{
    miral::MirRunner runner(argc, argv);

    // Removemos a tentativa de adicionar a extensão manualmente.
    // O Mir já está a carregar o zwlr_layer_shell_v1 automaticamente.
    return runner.run_with({
        miral::WaylandExtensions{}.all_extensions(), // Tenta habilitar todas as disponíveis
        miral::set_window_management_policy<miral::MinimalWindowManager>(),
        miral::AddInitCallback([]
        {
            std::cout << "===============================================" << std::endl;
            std::cout << "[Unity-Server] Servidor Mir iniciado!" << std::endl;
            std::cout << "===============================================" << std::endl;
        })
    });
}
