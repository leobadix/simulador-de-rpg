#include <iostream>
#include <random>
#include <iomanip>

#include "Jogador.hpp"
#include "Personagem.hpp"
#include "Tipos.hpp"
#include "Monstro.hpp"

Jogador::Jogador(std::string nome, int iniciativa, int forca, int destreza, int constituicao,
                 int inteligencia, int sabedoria, int carisma, Raca raca)

    :Personagem(nome, iniciativa, forca, destreza, constituicao, inteligencia,
                sabedoria, carisma), raca(raca) {}

void Jogador::ganharXp(int quantidade) {

    xp += quantidade;
    int novoNivel = nivel;

    if (xp >= 180) novoNivel = 5;
    else if (xp >= 120) novoNivel = 4;
    else if (xp >= 80) novoNivel = 3;
    else if (xp >= 40) novoNivel = 2;

    // impede que um ganho enorme de XP avance mais de um nível e os 
    // recursos dos níveis abaixo não sejam desbloqueados por desbloquearRecursos()
    if (novoNivel > nivel) {

        subiuDeNivelRodadaJogador = true;
        
        for (int i = nivel + 1; i <= novoNivel; i++) {
            nivel = i;
            std::cout << nome << " subiu para o nível " << nivel << "!" << std::endl;
            
            forca++; destreza++; constituicao++; inteligencia++; sabedoria++; carisma++;
            desbloquearRecursos(nivel);
        }
    }
}

void Jogador::pegarLoot(Monstro& alvo) {

    Loot loot = alvo.soltarLoot();
    
    switch (loot) {
        case Loot::CORACAO_DE_TROLL:
            forca++;
            break;
        case Loot::PELE_DE_TROLL:
            constituicao++;
            break;
        case Loot::PRESA_DE_GOBLIN:
            destreza++;
            break;
        case Loot::MOEDA_DE_OURO:
            carisma++;
            break;
        case Loot::PEDRA_MAGICA:
            sabedoria++;
            break;
        case Loot::ARMA_LENDARIA:
            inteligencia++;
            break;
    }

    pegouLoot = true;
    lootPego = lootParaString(loot);
}

bool Jogador::getPegouLoot() const {
    return pegouLoot;
}

void Jogador::resetarPegouLoot() {
    pegouLoot = false;
}

const std::string& Jogador::getLootPego() {
    return lootPego;
}

#include <iomanip>
#include <iostream>

void Jogador::exibirStatusInicial() const {

    const std::string extremo = "+--------------------------+\n";
    const std::string borda = "+..........................+\n";

    std::cout << extremo;
    std::cout << std::left;
    std::cout << "| " << std::setw(24) << nome + " (" + getRaca() + ')' << " |\n";
    std::cout << "| " << std::setw(24) << getClasse() << " |\n";
    std::cout << borda;

    std::cout << "| " << std::left << std::setw(22) << "Forca:"        << std::right << std::setw(2) << forca        << " |\n";
    std::cout << "| " << std::left << std::setw(22) << "Destreza:"     << std::right << std::setw(2) << destreza     << " |\n";
    std::cout << "| " << std::left << std::setw(22) << "Constituicao:" << std::right << std::setw(2) << constituicao << " |\n";
    std::cout << "| " << std::left << std::setw(22) << "Inteligencia:" << std::right << std::setw(2) << inteligencia << " |\n";
    std::cout << "| " << std::left << std::setw(22) << "Sabedoria:"    << std::right << std::setw(2) << sabedoria    << " |\n";
    std::cout << "| " << std::left << std::setw(22) << "Carisma:"      << std::right << std::setw(2) << carisma      << " |\n";
    std::cout << borda;

    std::cout << "| " << std::left << std::setw(22) << "Nivel:"        << std::right << std::setw(2) << nivel        << " |\n";
    std::cout << "| " << std::left << std::setw(22) << "Xp:"           << std::right << std::setw(2) << xp           << " |\n";
    std::cout << extremo << '\n';
}

TipoEntidade Jogador::getTipoEntidade() const {
    return TipoEntidade::JOGADOR;
}

Time Jogador::getTime() const {
    return Time::JOGADORES;
}
const std::vector<Equipamento>& Jogador::getEquipamentos() const {
    return equipamentos;
}

std::string Jogador::getRaca() const {
    return racaParaString(raca);
}

bool Jogador::getSubiuDeNivel() const {
    return subiuDeNivelRodadaJogador;
}

void Jogador::resetarSubiuDeNivel() {
    subiuDeNivelRodadaJogador = false;
}