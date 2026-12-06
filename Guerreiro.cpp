#include <iostream>

#include "Guerreiro.hpp"
#include "Tipos.hpp"

Guerreiro::Guerreiro(std::string nome, int iniciativa, int forca, int destreza, int constituicao,
                 int inteligencia, int sabedoria, int carisma, Raca raca)

    :Jogador(nome, iniciativa, forca, destreza, constituicao, inteligencia,
                sabedoria, carisma, raca) {

                habilidades.push_back(Habilidade::GOLPE_PODEROSO);
                equipamentos.push_back(Equipamento::ESPADA);
    }

void Guerreiro::agir(Personagem& alvo) {

    if (!alvo.estaVivo())
        return;

    Habilidade habilidadeUsada = habilidades.front();
    Equipamento equipamentoUsado = equipamentos.front();

    std::cout << "Player: ";

    if (nivel == 1) {
        std::cout << nome << " ataca " << alvo.getNome() << " com Espada usando Golpe Poderoso." << std::endl;

    } else if (nivel == 2) {
                
        // as habilidades/equipamentos são escolhidos randomicamente, caso o jogador possua mais de 1 deles.
        Habilidade habilidade = (rolarDado(0, 1) == 0) ? Habilidade::GOLPE_PODEROSO : Habilidade::DANO_SEVERO;
        std::cout << nome << " ataca " << alvo.getNome() << " com Espada usando " << habilidadeParaString(habilidade) << '.' << std::endl;

        if (habilidade == Habilidade::DANO_SEVERO) habilidadeUsada = habilidades.back();

    } else if (nivel >= 3) {
        Equipamento item = (rolarDado(0, 1) == 0) ? Equipamento::ESPADA : Equipamento::LANCA;
        Habilidade habilidade = (rolarDado(0, 1) == 0) ? Habilidade::GOLPE_PODEROSO : Habilidade::DANO_SEVERO;
        std::cout << nome << " ataca " << alvo.getNome() << " com " << equipamentoParaString(item) << " usando " << habilidadeParaString(habilidade) << '.' << std::endl;

        if (item == Equipamento::LANCA) equipamentoUsado = equipamentos.back();
        if (habilidade == Habilidade::DANO_SEVERO) habilidadeUsada = habilidades.back();
    }

    int hpInicial = alvo.getHp();

    int danoFinal = calcularDano(habilidadeUsada, equipamentoUsado);
    alvo.receberDano(danoFinal);

    int hpFinal  = alvo.getHp();    // se o monstro morreu, hp == 0 aqui

    int danoCausado = std::min((hpInicial - hpFinal), danoFinal);           // jogador recebe de Xp apenas o dano que realmente causa,
    ganharXp(danoCausado);
}

int Guerreiro::calcularDano(Habilidade habilidade, Equipamento equipamento) {  
    int danoInicial = 0;
    danoInicial += ((forca * 2 + carisma * 2) + sabedoria + inteligencia + constituicao + destreza) / 8; // média ponderada

    if (habilidade == Habilidade::GOLPE_PODEROSO) danoInicial += 6;
    if (habilidade == Habilidade::DANO_SEVERO) danoInicial += 8;
    if (equipamento == Equipamento::LANCA) danoInicial += 4;

    int danoAdicional = rolarDado(1, 10);  // adicional aleatorio para garantir resultados diferentes
    int danoFinal = danoInicial + danoAdicional;

    return danoFinal;
}

void Guerreiro::desbloquearRecursos(int nivelAlcancado) {
    if (subiuDeNivelRodadaJogador) {
        switch (nivelAlcancado) {
            case 2:
                habilidades.push_back(Habilidade::DANO_SEVERO);
                break; 
            case 3:
                equipamentos.push_back(Equipamento::LANCA);
                break;
            case 4:
                forca += 2;
                carisma += 2;
                break;
            case 5:
                forca += 4;
                carisma += 4;
                break;
        }
    }
}

std::string Guerreiro::getClasse() const {
    return "Guerreiro";
}