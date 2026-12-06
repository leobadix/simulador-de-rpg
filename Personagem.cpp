#include <iostream>
#include <random>
#include <iomanip>

#include "Tipos.hpp"
#include "Personagem.hpp"
#include "Guerreiro.hpp"
#include "Mago.hpp"
#include "Arqueiro.hpp"
#include "Boss.hpp"

Personagem::Personagem(std::string nome, int iniciativa, int forca, int destreza,
                        int constituicao, int inteligencia, int sabedoria, int carisma)

    :nome(nome), iniciativa(iniciativa), forca(forca), destreza(destreza), constituicao(constituicao),
    inteligencia(inteligencia), sabedoria(sabedoria), carisma(carisma) {}

// Função auxiliar para gerar números aleatórios
int Personagem::rolarDado(int min, int max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(min, max);
    return dis(gen);
}

std::unique_ptr<Personagem> Personagem::criarPersonagem(bool ehJogador) {

    std::string categoria;
    std::string nome;
    int iniciativa, forca, destreza, constituicao, inteligencia, sabedoria, carisma;

    if (ehJogador) {
        // contador para garantir diversidade nas primeiras chamadas de Jogador
        static int contadorJogadores = 0;
        std::vector<std::string> classesJogadores = {"Guerreiro", "Mago", "Arqueiro"};

        // força categorias diferentes nas duas primeiras chamadas
        if (contadorJogadores == 0) categoria = "Guerreiro";
        else if (contadorJogadores == 1) categoria = "Mago";
        else categoria = classesJogadores[rolarDado(0, classesJogadores.size() - 1)];
        
        contadorJogadores++;

        static std::vector<std::string> nomesJogadores = {"Eren", "Mikasa", "Armin", "Berthold", "Reiner", "Jean", "Ymir", "Sasha", "Connie", "Anne"};

        if (nomesJogadores.empty()) {
            nome = "Jogador " + std::to_string(contadorJogadores);      // evita esgotamento dos nomes
        } else {
            // retira o nome já usado do vetor
            int idx = rolarDado(0, nomesJogadores.size() - 1);
            nome = nomesJogadores[idx];
            nomesJogadores.erase(nomesJogadores.begin() + idx);
        }

        Raca raca;

        if (categoria == "Guerreiro") {
            iniciativa   = 10 + rolarDado(-3, 3);
            forca        = 9 + rolarDado(-3, 3);
            destreza     = 6 + rolarDado(-3, 3);
            constituicao = 7 + rolarDado(-3, 3);
            inteligencia = 5 + rolarDado(-3, 3);
            sabedoria    = 5 + rolarDado(-3, 3);
            carisma      = 8 + rolarDado(-3, 3);
            raca         = Raca::HUMANO;

            return std::make_unique<Guerreiro>(nome, iniciativa, forca, destreza, constituicao, inteligencia, sabedoria, carisma, raca);
        }
        else if (categoria == "Mago") {
            iniciativa   = 8  + rolarDado(-3, 3);
            forca        = 4  + rolarDado(-3, 3);
            destreza     = 6  + rolarDado(-3, 3);
            constituicao = 5  + rolarDado(-3, 3);
            inteligencia = 10 + rolarDado(-3, 3);
            sabedoria    = 10 + rolarDado(-3, 3);
            carisma      = 7  + rolarDado(-3, 3);
            raca         = Raca::ANAO;

            return std::make_unique<Mago>(nome, iniciativa, forca, destreza, constituicao, inteligencia, sabedoria, carisma, raca);
        }
        else if (categoria == "Arqueiro") {
            iniciativa   = 11 + rolarDado(-3, 3);
            forca        = 6  + rolarDado(-3, 3);
            destreza     = 10 + rolarDado(-3, 3);
            constituicao = 8  + rolarDado(-3, 3);
            inteligencia = 6  + rolarDado(-3, 3);
            sabedoria    = 7  + rolarDado(-3, 3);
            carisma      = 6  + rolarDado(-3, 3);
            raca         = Raca::ELFO;

            return std::make_unique<Arqueiro>(nome, iniciativa, forca, destreza, constituicao, inteligencia, sabedoria, carisma, raca);
        }
    }
    else { // !ehJogador
        static int contadorMonstros = 0;

        TipoMonstro tipo;

        // a primeira chamada com ehJogador = false gera obrigatoriamente um Boss
        if (contadorMonstros == 0) {
            nome         = "Fundador";
            iniciativa   = 12 + rolarDado(-3, 3);
            forca        = 11 + rolarDado(-3, 3);
            destreza     = 10 + rolarDado(-3, 3);
            constituicao = 11 + rolarDado(-3, 3);
            inteligencia = 8  + rolarDado(-3, 3);
            sabedoria    = 8  + rolarDado(-3, 3);
            carisma      = 9  + rolarDado(-3, 3);
            tipo         = TipoMonstro::GIGANTE;

            contadorMonstros++;

            return std::make_unique<Boss>(nome, iniciativa, forca, destreza, constituicao, inteligencia, sabedoria, carisma, tipo);
        }

        std::vector<std::string> tiposMonstros = {"Troll", "Goblin", "Gigante"};
        
        // força categorias diferentes nas duas primeiras chamadas
        if (contadorMonstros == 1) categoria = "Troll";
        else if (contadorMonstros == 2) categoria = "Goblin";
        else categoria = tiposMonstros[rolarDado(0, tiposMonstros.size() - 1)];

        contadorMonstros++;

        static std::vector<std::string> nomesMonstros = {"Bestial", "Blindado", "Colossal", "Mandibula", "Carroceiro", "Carrasco", "Artemis", "Vingador", "Anomalo", "Tita"};

        if (nomesMonstros.empty()) {
            nome = "Monstro " + std::to_string(contadorMonstros);
        } else {
            int idx = rolarDado(0, nomesMonstros.size() - 1);
            nome = nomesMonstros[idx];
            nomesMonstros.erase(nomesMonstros.begin() + idx);
        }

        if (categoria == "Goblin") {
            iniciativa   = 9  + rolarDado(-3, 3);
            forca        = 6  + rolarDado(-3, 3);
            destreza     = 8  + rolarDado(-3, 3);
            constituicao = 6  + rolarDado(-3, 3);
            inteligencia = 5  + rolarDado(-3, 3);
            sabedoria    = 5  + rolarDado(-3, 3);
            carisma      = 5  + rolarDado(-3, 3);
            tipo         = TipoMonstro::GOBLIN;
        }
        else if (categoria == "Troll") {
            iniciativa   = 5  + rolarDado(-3, 3);
            forca        = 7 + rolarDado(-3, 3);
            destreza     = 5  + rolarDado(-3, 3);
            constituicao = 7 + rolarDado(-3, 3);
            inteligencia = 6  + rolarDado(-3, 3);
            sabedoria    = 5  + rolarDado(-3, 3);
            carisma      = 5  + rolarDado(-3, 3);
            tipo         = TipoMonstro::TROLL;
        }
        else if (categoria == "Gigante") {
            iniciativa   = 5  + rolarDado(-3, 3);
            forca        = 8 + rolarDado(-3, 3);
            destreza     = 5  + rolarDado(-3, 3);
            constituicao = 8 + rolarDado(-3, 3);
            inteligencia = 5  + rolarDado(-3, 3);
            sabedoria    = 6  + rolarDado(-3, 3);
            carisma      = 5  + rolarDado(-3, 3);
            tipo         = TipoMonstro::GIGANTE;
        }

        return std::make_unique<Monstro>(nome, iniciativa, forca, destreza, constituicao, inteligencia, sabedoria, carisma, tipo);
    }
    return nullptr;
}

void Personagem::receberDano(int dano) {

    int chanceDeDefesa = rolarDado(1, 100); // porcentagem de defesa
    int defesaAdicional = rolarDado(1, 5);  // defesa adicional aleatória
    int defesaTotal = 0;
    int defesaParcial = 0;

    switch (getTipoEntidade()) {
        case TipoEntidade::JOGADOR:
            defesaTotal = 10;
            defesaParcial = 40;
            break;

        case TipoEntidade::MONSTRO:
            defesaTotal = 5;
            defesaParcial = 20;
            break;

        default: // Boss
            defesaTotal = 30;
            defesaParcial = 60;
            defesaAdicional = rolarDado(5, 10);
            break;
    }

    // crítico, defesa/esquiva total
    if (chanceDeDefesa <= defesaTotal) {
        std::string tipoDeDefesa = (rolarDado(0, 1) == 0) ? " defendeu o ataque. " : " desviou do ataque. "; // printar saídas mais criativas
        std::cout << nome << tipoDeDefesa << std::endl;

    // defesa parcial
    } else if (chanceDeDefesa <= defesaParcial) {
        int defesa = ((constituicao + destreza) / 2) + defesaAdicional;  // critérios que determinam a defesa
        dano = std::max(0, dano - defesa);

        if (dano == 0) {
            std::string tipoDeDefesa = (rolarDado(0, 1) == 0) ? " defendeu o ataque. " : " desviou do ataque. ";
            std::cout << nome << tipoDeDefesa << std::endl;
            
        } else {
            hp = std::max(0, hp - dano);

            if (!estaVivo()) {
                std::cout << nome << " tentou deter o ataque, mas recebeu -" << dano << " de Dano e morreu." << std::endl;
            } else {
                std::cout << nome << " deteve parcialmente o ataque e recebeu -" << dano << " de Dano. " << '(' << hp << "hp)" << std::endl;
            }
        }
    // sem defesa, dano normal
    } else {
        hp = std::max(0, hp - dano);

        if (!estaVivo()){
            std::cout << nome << " recebeu -" << dano << " de Dano e morreu." << std::endl; 
        } else {
            std::cout << nome << " recebeu -" << dano << " de Dano. " << '(' << hp << "hp)" << std::endl; 
        }
    }
    
}

int Personagem::receberDanoDireto(int dano) {
    if (hp == 0 || dano <= 0) {
        return 0;
    }
    
    int hpAntes = hp;
    hp = std::max(0, hp - dano);
    int real = hpAntes - hp;

    if (hp == 0) {
        std::cout << nome << " recebeu -" << real << " de Dano e morreu." << std::endl;
    } else {
        std::cout << nome << " recebeu -" << real << " de Dano. (" << hp << "hp)" << std::endl;
    }
    return real;
}

void Personagem::exibirStatusFinal() const {
    if (getTipoEntidade() == TipoEntidade::JOGADOR) {
        std::cout << std::left << std::setw(14) << (nome + ":") 
        << " (Hp): " << std::setw(4) << hp 
        << " | (Xp): " << std::setw(4) << xp 
        << " | (Nível): " << nivel << std::endl;

    } else if (getTipoEntidade() == TipoEntidade::MONSTRO) {
        std::cout << std::left << std::setw(14) << (nome + ":") 
        << " (Hp): " << std::setw(4) << hp
        << " | (Xp): " << std::setw(4) << '-' 
        << " | (Nível): " << nivel << std::endl;
        
    } else {
        std::cout << std::left << std::setw(14) << (nome + ":") 
        << " (Hp): " << std::setw(4) << hp
        << " | (Xp): " << std::setw(4) << '-' 
        << " | (Nível): " << '-' << std::endl;
    }
}

const std::vector<Habilidade>& Personagem::getHabilidades() const {
    return habilidades;
}

bool Personagem::estaVivo() const {
    return hp > 0;
}

std::string Personagem::getNome() const {
    return nome;
}

int Personagem::getHp() const {
    return hp;
}

int Personagem::getXp() const {
    return xp;
}

int Personagem::getIniciativa() const {
    return iniciativa;
}

int Personagem::getNivel() const {
    return nivel;
}

bool Personagem::getImunidadeAtiva() const {
    return imunidadeAtiva;
}

void Personagem::setImunidadeAtiva(bool imune) {
    imunidadeAtiva = imune;
}
