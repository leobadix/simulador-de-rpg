#include <iostream>
#include <random>
#include <iomanip>

#include "Monstro.hpp"
#include "Tipos.hpp"

Monstro::Monstro(std::string nome, int iniciativa, int forca, int destreza, int constituicao,
                 int inteligencia, int sabedoria, int carisma, TipoMonstro tipo)

    :Personagem(nome, iniciativa, forca, destreza, constituicao, inteligencia,
                sabedoria, carisma), tipo(tipo) {

        if (tipo == TipoMonstro::TROLL) {
            loots.push_back(Loot::CORACAO_DE_TROLL);
            loots.push_back(Loot::PELE_DE_TROLL);
        }
        else if (tipo == TipoMonstro::GOBLIN) {
            loots.push_back(Loot::PRESA_DE_GOBLIN);
            loots.push_back(Loot::MOEDA_DE_OURO);
        }
        else if (tipo == TipoMonstro::GIGANTE) {
            loots.push_back(Loot::PEDRA_MAGICA);
            loots.push_back(Loot::ARMA_LENDARIA);
        }

        habilidades.push_back(Habilidade::RAIVA);
        habilidades.push_back(Habilidade::INVESTIDA_MORTAL);
    }

int Monstro::calcularDano(Habilidade habilidade) {

    int danoInicial = 0;
    danoInicial += (forca + constituicao + destreza + sabedoria + inteligencia + carisma) / 6;

    if (habilidade == Habilidade::RAIVA) danoInicial += 6;
    if (habilidade == Habilidade::INVESTIDA_MORTAL) danoInicial += 8;
    if (habilidade == Habilidade::MORDIDA_FAMINTA) danoInicial += 10;
    if (habilidade == Habilidade::ACIDO_CORROSIVO) danoInicial += 10;
    if (habilidade == Habilidade::PISADA_ESMAGADORA) danoInicial += 10;

    int danoAdicional = rolarDado(1, 10);      // adicional aleatorio para garantir resultados diferentes
    int danoFinal = danoInicial + danoAdicional;

    return danoFinal;
}

void Monstro::agir(Personagem& alvo) {

    if (!estaVivo()) return;

    int idx = rolarDado(0, habilidades.size() - 1);
    Habilidade habilidadeEscolhida = habilidades[idx];

    std::cout << "Monster: " << nome << " ataca " << alvo.getNome() << " usando " << habilidadeParaString(habilidadeEscolhida) << '.' << std::endl;

    int dano = calcularDano(habilidadeEscolhida);
    alvo.receberDano(dano);
}

Loot Monstro::soltarLoot() {

    if (!estaVivo()) {
        Loot loot;

        if (tipo == TipoMonstro::TROLL)
            loot = (rolarDado(0, 1) == 0) ? Loot::CORACAO_DE_TROLL : Loot::PELE_DE_TROLL;

        else if (tipo == TipoMonstro::GOBLIN)
            loot = (rolarDado(0, 1) == 0) ? Loot::PRESA_DE_GOBLIN : Loot::MOEDA_DE_OURO;

        else if (getTipoEntidade() != TipoEntidade::BOSS)   // Boss não solta loot
            loot = (rolarDado(0, 1) == 0) ? Loot::PEDRA_MAGICA : Loot::ARMA_LENDARIA;

        std::cout << nome << " deixou cair " << lootParaString(loot) << '.' << std::endl;
        loots.clear();

        return loot;
    }
    return Loot::NENHUM;
}

void Monstro::subirDeNivel() {
    if (nivel == 3)
        return;
        
    nivel++;
    subiuDeNivelRodadaMonstro = true;

    forca++; carisma++; inteligencia++; sabedoria++; destreza++; constituicao++;

    switch (nivel) {
        case 2:
            if (tipo == TipoMonstro::TROLL) habilidades.push_back(Habilidade::MORDIDA_FAMINTA);
            if (tipo == TipoMonstro::GOBLIN) habilidades.push_back(Habilidade::ACIDO_CORROSIVO);
            if (tipo == TipoMonstro::GIGANTE) habilidades.push_back(Habilidade::PISADA_ESMAGADORA);
            break;

        case 3:
            if (tipo == TipoMonstro::TROLL) { forca++; carisma++; }
            if (tipo == TipoMonstro::GOBLIN) { inteligencia++; sabedoria++; }
            if (tipo == TipoMonstro::GIGANTE) { destreza++; constituicao++;}
            break;
    }
}

void Monstro::exibirStatusInicial() const {

    const std::string extremo = "+--------------------------+\n";
    const std::string borda = "+..........................+\n";

    std::cout << extremo;
    std::cout << std::left;
    std::cout << "| " << std::setw(24) << nome << " |\n";
    std::cout << "| " << std::setw(24) << getTipo() << " |\n";
    std::cout << borda;

    std::cout << "| " << std::left << std::setw(22) << "Forca:"        << std::right << std::setw(2) << forca        << " |\n";
    std::cout << "| " << std::left << std::setw(22) << "Destreza:"     << std::right << std::setw(2) << destreza     << " |\n";
    std::cout << "| " << std::left << std::setw(22) << "Constituicao:" << std::right << std::setw(2) << constituicao << " |\n";
    std::cout << "| " << std::left << std::setw(22) << "Inteligencia:" << std::right << std::setw(2) << inteligencia << " |\n";
    std::cout << "| " << std::left << std::setw(22) << "Sabedoria:"    << std::right << std::setw(2) << sabedoria    << " |\n";
    std::cout << "| " << std::left << std::setw(22) << "Carisma:"      << std::right << std::setw(2) << carisma      << " |\n";
    std::cout << borda;

    std::cout << "| " << std::left << std::setw(22) << "Nivel:"        << std::right << std::setw(2) << nivel        << " |\n";
    std::cout << extremo << '\n';
}

TipoEntidade Monstro::getTipoEntidade() const {
    return TipoEntidade::MONSTRO;
}

Time Monstro::getTime() const {
    return Time::MONSTROS;
}

const std::vector<Loot>& Monstro::getLoots() const {
    return loots;
}    

std::string Monstro::getTipo() const {
    return tipoParaString(tipo);
}

bool Monstro::getSubiuDeNivel() const {
    return subiuDeNivelRodadaMonstro;
}

void Monstro::resetarSubiuDeNivel() {
    subiuDeNivelRodadaMonstro = false;
}