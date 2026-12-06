#include <algorithm>
#include <iostream>
#include <memory>

#include "Assistente.hpp"
#include "Personagem.hpp"
#include "Jogador.hpp"
#include "Monstro.hpp"
#include "Boss.hpp"

Assistente::Assistente(std::string nome) : nome(nome) {}

void Assistente::executarHabilidade(Personagem* alvo) {

    if (alvo == nullptr || !alvo->estaVivo()) {
        return;
    }

    // o Assistente nunca interage com o Boss
    if (alvo->getTipoEntidade() == TipoEntidade::BOSS) {
        return;
    }

    std::cout << "Assistent: ";

    if (alvo->getTipoEntidade() == TipoEntidade::JOGADOR) {
        ajudarJogador(alvo);
    } else {
        atrapalharMonstro(alvo);
    }
}

void Assistente::ajudarJogador(Personagem* alvo) {

    switch (Personagem::rolarDado(0, 2)) {

        case 0: {   // Benção Sagrada: HP
            int cura = Personagem::rolarDado(10, 20);
            alvo->hp = std::min(100, alvo->hp + cura);
            std::cout << nome << " usa Benção Sagrada: carrega +" << cura << " de Hp para " << alvo->nome << '.' << std::endl;
            break;
        }
        
        case 1: {   // Lição de Mestre: XP
            int xp = Personagem::rolarDado(10, 20);
            std::cout << nome << " usa Lição de Mestre: " << alvo->nome << " ganha +" << xp << " de Xp." << std::endl;
            if (auto* jogador = dynamic_cast<Jogador*>(alvo)) {
                jogador->ganharXp(xp);
            }
            break;
        }

        default: {  // Foco Total: +1 em um atributo aleatório
            std::vector<int*> atributos = { &alvo->forca, &alvo->destreza, &alvo->constituicao, &alvo->inteligencia, &alvo->sabedoria, &alvo->carisma };
            std::vector<std::string> nomes = { "Força", "Destreza", "Constituição", "Inteligência", "Sabedoria", "Carisma" };

            int i = Personagem::rolarDado(0, 5);

            (*atributos[i])++;
            std::cout << nome << " usa Foco Total: " << alvo->nome << " ganha +1 de " << nomes[i] << '.' << std::endl;
            break;
        }
    }
}

void Assistente::atrapalharMonstro(Personagem* alvo) {

    if (Personagem::rolarDado(0, 1) == 0) {   // Poção Venenosa

        int dano = Personagem::rolarDado(10, 20);
        alvo->hp = std::max(0, alvo->hp - dano);

        if (!alvo->estaVivo()) {
            std::cout << nome << " usa Poção Venenosa: causa -" << dano << " de Dano em " << alvo->nome << " e o mata." << std::endl;
            if (auto* monstro = dynamic_cast<Monstro*>(alvo)) {
                monstro->soltarLoot();
            }
            
        } else {
            std::cout << nome << " usa Poção Venenosa: causa -" << dano << " de Dano em " << alvo->nome << ". (" << alvo->hp << "hp)" << std::endl;
        }

    } else {  // Maldição da Fraqueza
        alvo->forca = std::max(1, alvo->forca - 2);
        std::cout << nome << " lança Maldição da Fraqueza: " << alvo->nome << " perde força (agora " << alvo->forca << ")." << std::endl;
    }
}

std::string Assistente::getNome() const {
    return nome;
}