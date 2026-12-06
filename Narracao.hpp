#pragma once

#include <memory>
#include <string>
#include <vector>

class Personagem;

namespace Narracao {

    // -1 = usa a velocidade padrão definida em Narracao.cpp
    constexpr int VELOCIDADE_PADRAO = -1;

    // auxiliares para narrar outras coisas
    void pausa(int ms);
    void digitar(const std::string& texto, int msPorLetra = VELOCIDADE_PADRAO);
    void secao(const std::string& titulo, int msPorLetra = VELOCIDADE_PADRAO);
    void revelar(const std::string& arte, int msPorLinha = 70);

    // true se o usuário quiser pular
    bool perguntarPularIntroducao();

    // introdução completa: banner, prólogo, regras, personagens e abertura
    void exibirIntroducao(const std::vector<std::unique_ptr<Personagem>>& personagens);
}