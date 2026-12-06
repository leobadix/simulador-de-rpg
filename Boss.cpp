#include <iostream>
#include <memory>

#include "Boss.hpp"
#include "Personagem.hpp"
#include "Tipos.hpp"

Boss::Boss(std::string nome, int iniciativa, int forca, int destreza, int constituicao,
           int inteligencia, int sabedoria, int carisma, TipoMonstro tipo)

    :Monstro(nome, iniciativa, forca, destreza, constituicao, inteligencia,
              sabedoria, carisma, tipo) {

                habilidadesEspeciais.push_back(Habilidade::INFECCAO);
                habilidadesEspeciais.push_back(Habilidade::ROUBO_DE_ALMA);
                habilidadesEspeciais.push_back(Habilidade::ANIQUILACAO_CELESTIAL);

                imunidadeAtiva = true;
    }

void Boss::iniciarTurno() {
    infeccaoUsadaNoTurno = false;
    protegidoNaRodada = false;
}

void Boss::atacar(Personagem& alvo, bool apelando) {

    Habilidade golpe = (rolarDado(0, 1) == 0) ? Habilidade::COLERA : Habilidade::INVESTIDA_IMPLACAVEL;
    std::cout << nome << " ataca " << alvo.getNome() << " usando " << habilidadeParaString(golpe) << '.' << std::endl;

    int dano = calcularDano(golpe);
    if (apelando) {
        dano = apelar(dano);
    }
    alvo.receberDano(dano);
}

int Boss::calcularDano(Habilidade habilidade) {

    int danoInicial = ((forca * 2 + destreza * 2 + constituicao * 2) + carisma + inteligencia + sabedoria) / 9;
    if (habilidade == Habilidade::INVESTIDA_IMPLACAVEL) danoInicial += 12;

    return danoInicial + rolarDado(1, 15);
}

void Boss::provocar(Personagem& alvo) {
    std::cout << "Boss: ";

    switch (rolarDado(0, 2)) {
        case 0:
            std::cout << nome << " observa " << alvo.getNome() << " de longe, sem se mover." << std::endl;
            break;
        case 1:
            std::cout << nome << " sorri para " << alvo.getNome() << " e deixa os monstros fazerem o trabalho." << std::endl;
            break;
        case 2:
            std::cout << nome << " debocha de " << alvo.getNome() << ": \"Venham até mim quando seus esforços acabarem.\"" << std::endl;
            break;
    }
}

void Boss::agir(Personagem& alvo) {

    std::cout << "Boss: ";

    if (hp >= 60) {
        atacar(alvo, false);
    }
    else if (hp >= 20) {
        // re-sorteia se a Infecção já foi usada neste turno
        Habilidade habilidade;
        do {
            habilidade = habilidadesEspeciais[rolarDado(0, habilidadesEspeciais.size() - 1)];
        } while (habilidade == Habilidade::INFECCAO && infeccaoUsadaNoTurno);

        if (habilidade == Habilidade::INFECCAO) {
            std::cout << nome << " infecta " << alvo.getNome() << " e o faz atacar os parceiros, reduzindo em -15 o Hp de todos os jogadores." << std::endl;
            usouInfeccao = true;
            infeccaoUsadaNoTurno = true;
        }
        else if (habilidade == Habilidade::ROUBO_DE_ALMA) {
            std::cout << nome << " rouba a alma de " << alvo.getNome() << " e drena 20 de seu Hp." << std::endl;
            hp += alvo.receberDanoDireto(20);
        }
        else if (habilidade == Habilidade::ANIQUILACAO_CELESTIAL) {
            std::cout << nome << " usa Aniquilação Celestial e reduz a vida de " << alvo.getNome() << " pela metade." << std::endl;
            if (alvo.getHp() == 1) {
                alvo.receberDanoDireto(1);
            }
            alvo.receberDanoDireto(alvo.getHp() / 2);
        }
    }
    else {  // hp < 20
        if (!jaReviveuParceiro) {
            std::cout << nome << " usa Necromância para reviver um Monstro-zumbi na partida." << std::endl;
        } else {
            atacar(alvo, true);
        }
    }
}

int Boss::apelar(int dano) {
    return dano + dano * 30 / 100;   // + 30%
}

std::unique_ptr<Personagem> Boss::reviverMonstro() {
    return criarPersonagem(false);
}

bool Boss::getJaReviveuParceiro() const {
    return jaReviveuParceiro;
}

void Boss::setJaReviveuParceiro() {
    jaReviveuParceiro = true;
    protegidoNaRodada = true;    // intocável até o zumbi nascer
}

TipoEntidade Boss::getTipoEntidade() const {
    return TipoEntidade::BOSS;
}

bool Boss::getUsouInfeccao() const {
    return usouInfeccao;
}

void Boss::setUsouInfeccao() {
    usouInfeccao = false;
}

bool Boss::estaProtegido() const {
    return protegidoNaRodada;
}