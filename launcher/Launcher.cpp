#include "Launcher.h"

namespace unity {
namespace launcher {

Launcher::Launcher() {
    // Definimos a geometria inicial: 
    // Colado à esquerda (x=0, y=0), com 64 pixels de largura e altura de ecrã inteiro.
    SetGeometry(nux::Geometry(0, 0, 64, 768));
    
    // O Nux antigo tinha aqui centenas de conexões de sinais para X11 e Animações.
    // Nós apagámos tudo. O GTK4 cuida da performance agora.
}

std::string Launcher::GetName() const {
    return "Launcher";
}

void Launcher::Draw(nux::GraphicsEngine&, bool) {
    // ESTE É O GRANDE SEGREDO: 
    // Apagámos as 500 linhas de código OpenGL que aqui estavam.
    // A nossa ponte Cairo no main.cpp vai pintar o fundo automaticamente
    // baseando-se apenas na geometria do objeto!
}

} // namespace launcher
} // namespace unity