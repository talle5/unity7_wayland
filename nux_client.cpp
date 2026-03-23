#include "shell/UnityShell.h"
#include <iostream>

int main()
{
    if (UnityShell shell; shell.Initialize())
    {
        std::cout << "🌟 Inicialização concluída! A arrancar o motor gráfico..." << std::endl;
        shell.Run();
    }
    else
    {
        std::cerr << "❌ Falha crítica ao iniciar o UnityShell." << std::endl;
    }
    return 0;
}