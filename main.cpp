#include <windows.h>

#include "Jogo.hpp"
#include "Personagem.hpp"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    Jogo simulador;

    for (int i = 0; i < Personagem::rolarDado(3, 6); i++) {
        simulador.adicionarPersonagem(Personagem::criarPersonagem(true));
    }

    for (int i = 0; i < Personagem::rolarDado(3, 6); i++) {
        simulador.adicionarPersonagem(Personagem::criarPersonagem(false));
    }

    simulador.iniciarJogo();
    return 0;
}
