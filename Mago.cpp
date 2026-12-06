#include <iostream>

#include "Mago.hpp"
#include "Tipos.hpp"

Mago::Mago(std::string nome, int iniciativa, int forca, int destreza, int constituicao,
                 int inteligencia, int sabedoria, int carisma, Raca raca)

    :Jogador(nome, iniciativa, forca, destreza, constituicao, inteligencia,
                sabedoria, carisma, raca) {

                habilidades.push_back(Habilidade::BOLA_DE_FOGO);
                equipamentos.push_back(Equipamento::CAJADO);
    }

void Mago::agir(Personagem& alvo) {

    if (!alvo.estaVivo())
        return;

    static int limiteDeCurasMago = 2;
    static int curasUsadasMago = 0;

    Habilidade habilidadeUsada = habilidades.front();
    Equipamento equipamentoUsado = equipamentos.front();

    std::cout << "Player: ";

    if (nivel == 1) {
        std::cout << nome << " ataca " << alvo.getNome() << " com Cajado usando Bola de Fogo." << std::endl;

    } else if (nivel == 2) {
        if (hp <= 50) {
            if (curasUsadasMago < limiteDeCurasMago) {
                std::cout << nome << " usa Cura para carregar +50 de HP." << std::endl;
                hp = std::min(hp + 50, 100);
                curasUsadasMago++;
                return;

            } else {
                std::cout << nome << " ataca " << alvo.getNome() << " com Cajado usando Bola de Fogo." << std::endl;
            }
        } else {
            std::cout << nome << " ataca " << alvo.getNome() << " com Cajado usando Bola de Fogo." << std::endl;
        }  

    } else if (nivel >= 3) {
        if (hp <= 50) {
            if (curasUsadasMago < limiteDeCurasMago) {
                std::cout << nome << " usa Cura para carregar +50 de HP." << std::endl;
                hp = std::min(hp + 50, 100);
                curasUsadasMago++;
                return;

            } else {
                Equipamento item = (rolarDado(0, 1) == 0) ? Equipamento::CAJADO : Equipamento::AMULETO_SAGRADO;
                if (item == Equipamento::CAJADO) {
                    std::cout << nome << " ataca " << alvo.getNome() << " com Cajado usando Bola de Fogo." << std::endl;

                } else {
                    std::cout << nome << " usa Amuleto Sagrado para aumentar +8 de Sabedoria e ataca " << alvo.getNome() << ", aumentando +12 de Dano." << std::endl;
                    equipamentoUsado = equipamentos.back();
                }
            }
                
        } else {
            Equipamento item = (rolarDado(0, 1) == 0) ? Equipamento::CAJADO : Equipamento::AMULETO_SAGRADO;
            if (item == Equipamento::CAJADO) {
                std::cout << nome << " ataca " << alvo.getNome() << " com Cajado usando Bola de Fogo." << std::endl;

            } else {
                std::cout << nome << " usa Amuleto Sagrado para aumentar +8 de Sabedoria e ataca " << alvo.getNome() << ", aumentando +12 de Dano." << std::endl;
                equipamentoUsado = equipamentos.back();
            }
        }
    }

    int hpInicial = alvo.getHp();

    int danoFinal = calcularDano(habilidadeUsada, equipamentoUsado);
    alvo.receberDano(danoFinal);

    int hpFinal  = alvo.getHp();    // se o monstro morreu, hp == 0 aqui

    int danoCausado = std::min((hpInicial - hpFinal), danoFinal);           // jogador recebe de Xp apenas o dano que realmente causa,
    ganharXp(danoCausado);
}

int Mago::calcularDano(Habilidade habilidade, Equipamento equipamento) {  
    int danoInicial = 0;
    
    if (habilidade == Habilidade::BOLA_DE_FOGO) danoInicial += 6;
    if (equipamento == Equipamento::AMULETO_SAGRADO) {
        sabedoria += 8;     // eleva a sabedoria temporariamente apenas ao usar o amuleto
        danoInicial += 12;
    }

    danoInicial += ((inteligencia * 2 + sabedoria * 2) + forca + carisma + constituicao + destreza) / 8;

    if (equipamento == Equipamento::AMULETO_SAGRADO) {
        sabedoria -= 8;
    }

    int danoAdicional = rolarDado(1, 10);
    int danoFinal = danoInicial + danoAdicional;

    return danoFinal;
}

void Mago::desbloquearRecursos(int nivelAlcancado) {

    if (subiuDeNivelRodadaJogador) {
        switch (nivelAlcancado) {
            case 2:
                habilidades.push_back(Habilidade::CURA);
                break;
            case 3:
                equipamentos.push_back(Equipamento::AMULETO_SAGRADO);
                break;
            case 4:
                inteligencia += 2;
                sabedoria += 2;
                break;
            case 5:
                inteligencia += 4;
                sabedoria += 4;
                break;
        }
    }
}

std::string Mago::getClasse() const {
    return "Mago";
}