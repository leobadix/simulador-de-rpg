#include <iostream>

#include "Arqueiro.hpp"
#include "Tipos.hpp"

Arqueiro::Arqueiro(std::string nome, int iniciativa, int forca, int destreza, int constituicao,
                 int inteligencia, int sabedoria, int carisma, Raca raca)

    :Jogador(nome, iniciativa, forca, destreza, constituicao, inteligencia,
                sabedoria, carisma, raca) {

                habilidades.push_back(Habilidade::TIRO_PRECISO);
                equipamentos.push_back(Equipamento::ARCO);
    }

void Arqueiro::agir(Personagem& alvo) {

    if (!alvo.estaVivo())
        return;

    Habilidade habilidadeUsada = habilidades.front();
    Equipamento equipamentoUsado = equipamentos.front();

    std::cout << "Player: ";

    if (nivel == 1) {
        std::cout << nome << " ataca " << alvo.getNome() << " com Arco usando Tiro Preciso." << std::endl;
    }

    else if (nivel == 2) {
        Habilidade habilidade = (rolarDado(0, 1) == 0) ? Habilidade::TIRO_PRECISO : Habilidade::CHUVA_DE_FLECHAS;
        std::cout << nome << " ataca " << alvo.getNome() << " com Arco usando " << habilidadeParaString(habilidade) << '.' << std::endl;

        if (habilidade == Habilidade::CHUVA_DE_FLECHAS) habilidadeUsada = habilidades.back();
    }

    else if (nivel >= 3) {
        Equipamento item = (rolarDado(0, 1) == 0) ? Equipamento::ARCO : Equipamento::FLECHAS_INCENDIARIAS;
        Habilidade habilidade = (rolarDado(0, 1) == 0) ? Habilidade::TIRO_PRECISO : Habilidade::CHUVA_DE_FLECHAS;
        std::cout << nome << " ataca " << alvo.getNome() << " com " << equipamentoParaString(item) << " usando " << habilidadeParaString(habilidade) << '.' << std::endl;

        if (item == Equipamento::FLECHAS_INCENDIARIAS) equipamentoUsado = equipamentos.back();
        if (habilidade == Habilidade::CHUVA_DE_FLECHAS) habilidadeUsada = habilidades.back();
    }

    int hpInicial = alvo.getHp();

    int danoFinal = calcularDano(habilidadeUsada, equipamentoUsado);
    alvo.receberDano(danoFinal);

    int hpFinal  = alvo.getHp();    // se o monstro morreu, hp == 0 aqui

    int danoCausado = std::min((hpInicial - hpFinal), danoFinal);   // jogador recebe de Xp apenas o dano que realmente causa
    ganharXp(danoCausado);
}

int Arqueiro::calcularDano(Habilidade habilidade, Equipamento equipamento) {  
    int danoInicial = 0;
    danoInicial += ((destreza * 2 + constituicao * 2) + forca + carisma + inteligencia + sabedoria) / 8;

    if (habilidade == Habilidade::TIRO_PRECISO) danoInicial += 6;
    if (habilidade == Habilidade::CHUVA_DE_FLECHAS) danoInicial += 8;
    if (equipamento == Equipamento::FLECHAS_INCENDIARIAS) danoInicial += 4;

    int danoAdicional = rolarDado(1, 10);
    int danoFinal = danoInicial + danoAdicional;

    return danoFinal;
}

void Arqueiro::desbloquearRecursos(int nivelAlcancado) {

    if (subiuDeNivelRodadaJogador) {
        switch (nivelAlcancado) {
            case 2:
                habilidades.push_back(Habilidade::CHUVA_DE_FLECHAS);
                break;
            case 3:
                equipamentos.push_back(Equipamento::FLECHAS_INCENDIARIAS);
                break;
            case 4:
                destreza += 2;
                constituicao += 2;
                break;
            case 5:
                destreza += 4;
                constituicao += 4;
                break;
        }
    }
}

std::string Arqueiro::getClasse() const {
    return "Arqueiro";
}