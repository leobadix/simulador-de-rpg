#include "Narracao.hpp"

#include <chrono>
#include <iostream>
#include <sstream>
#include <thread>
#include <cctype>

#include "Personagem.hpp"

namespace {
    constexpr bool   EFEITO_DIGITACAO = true;   // false = imprime tudo de uma vez
    constexpr int    MS_POR_LETRA     = 25;
    constexpr double ESCALA_PAUSA     = 1.5;
}

namespace Narracao {

    void pausa(int ms) {
        if (EFEITO_DIGITACAO) {
            std::this_thread::sleep_for(std::chrono::milliseconds(static_cast<int>(ms * ESCALA_PAUSA)));
        }
    }

    void digitar(const std::string& texto, int msPorLetra) {

        if (msPorLetra < 0) msPorLetra = MS_POR_LETRA;   // padrão (VELOCIDADE_PADRAO)

        for (char c : texto) {
            if ((c & 0xC0) != 0x80) {
                pausa(msPorLetra);
            }
            std::cout << c << std::flush;
        }
        std::cout << '\n';
    }

    void secao(const std::string& titulo, int msPorLetra) {

        if (msPorLetra < 0) msPorLetra = MS_POR_LETRA;

        std::cout << '\n';
        digitar("// " + titulo, msPorLetra);
        std::cout << '\n';
        pausa(300);         // respiro antes do conteúdo da seção
    }

    void revelar(const std::string& arte, int msPorLinha) {

        std::istringstream in(arte);
        std::string linha;

        while (std::getline(in, linha)) {
            std::cout << linha << '\n';
            pausa(msPorLinha);
        }
    }

    bool perguntarPularIntroducao() {
        std::cout << "Pressione [ENTER] para ver a introdução, ou [S + ENTER] para pular: ";
        std::string resposta;

        if (!std::getline(std::cin, resposta)) {
            std::cin.clear();   // entrada fechada ou inválida: mostra a introdução normalmente
            return false;
        }
        std::cout << '\n';

        return !resposta.empty() && std::tolower(static_cast<unsigned char>(resposta[0])) == 's';
    }

    void exibirIntroducao(const std::vector<std::unique_ptr<Personagem>>& personagens) {

        // coleta de dados para a narrativa
        int qtdJogadores = 0, qtdMonstros = 0;
        std::string nomeBoss = "Fundador";

        for (const auto& personagem : personagens) {
            const TipoEntidade tipo = personagem->getTipoEntidade();

            if (tipo == TipoEntidade::JOGADOR) qtdJogadores++;
            else if (tipo == TipoEntidade::BOSS) nomeBoss = personagem->getNome();
            else qtdMonstros++;
        }
        
        revelar(R"banner(

 ___     ___     ___     ___     ___     ___     ___
|   |___|   |___|   |___|   |___|   |___|   |___|   |
|                                                   |
|                                                   |
|                                                   |
|               A QUEDA DAS MURALHAS                |
|                                                   |
|               - simulador de rpg -                |
|                                                   |
|___________________________________________________|

)banner");
        pausa(400);

        const bool pular = perguntarPularIntroducao();
        if (!pular) {

            // Lore:
            secao("PRÓLOGO");
            digitar("Há cem anos, as Muralhas foram erguidas para conter o que nasce além delas.");
            pausa(400);
            digitar("Esta noite, elas irão tremer.", 50);
            pausa(600);
            std::cout << '\n';
            digitar("Hordas de monstros avançam sobre o último reduto da humanidade.");
            pausa(300);
            digitar("Acima de todas elas, " + nomeBoss + " observa, imóvel, esperando o momento certo.");
            pausa(600);
            std::cout << '\n';
            digitar("Contra a escuridão restam apenas " + std::to_string(qtdJogadores) + " heróis.");
            pausa(300);
            digitar("Contra eles, " + std::to_string(qtdMonstros) + " monstros... e um Boss.");
            pausa(600);

            // Regras:
            secao("REGRAS DO CAMPO DE BATALHA");
            digitar(" * A batalha acaba quando um dos lados elimina completamente o outro.", 20);
            pausa(200);
            digitar(" * Cada herói que cai deixa os monstros mais fortes.", 20);
            pausa(200);
            digitar(" * Monstros derrotados podem render Loot a quem os abateu.", 20);
            pausa(200);
            digitar(" * " + nomeBoss + " só entra na luta quando o último monstro cair.", 20);
            pausa(200);
            digitar(" * A cada 3 rodadas, um aliado inesperado surge e age sobre alguém.", 20);
            pausa(200);
            digitar(" * Se " + nomeBoss + " ficar encurralado, a morte não será o fim...", 20);
            pausa(800);
        }

        // Apresentação dos personagens:
        auto apresentar = [&](const std::string& titulo, const std::string& tipoDesejado) {
            
            secao(titulo);

            for (const auto& personagem : personagens) {
                
                if (entidadeParaString(personagem->getTipoEntidade()) != tipoDesejado) {
                    continue;
                }
                personagem->exibirStatusInicial();
                pausa(500);
            }
        };

        apresentar("OS HERÓIS:", "Jogador");
        pausa(300);
        apresentar("AS HORDAS:", "Monstro");
        pausa(300);
        apresentar("O SENHOR DAS MURALHAS:", "Boss");
        pausa(300);
        std::cout << '\n';
        digitar("Os portões se abrem. Não há retorno...");
        pausa(500);

        // Abertura:
        std::cout << R"(
================================================================
                     QUE A BATALHA COMECE!
================================================================
)" << std::endl;
        pausa(700);
    }
}