#pragma once

#include <vector>
#include <string>
#include <memory>

#include "Tipos.hpp"

class Personagem
{
protected:
    std::string nome;
    int hp = 100;
    int xp = 0;
    int nivel = 1;

    int iniciativa;

    int forca;
    int destreza;
    int constituicao;
    int inteligencia;
    int sabedoria;
    int carisma;

    bool subiuDeNivelRodadaJogador = false;
    bool subiuDeNivelRodadaMonstro = false;
    
    bool imunidadeAtiva = false;

    std::vector<Habilidade> habilidades;

    friend class Assistente;

public:
    Personagem(std::string nome, int iniciativa, int forca, int destreza,
               int constituicao, int inteligencia, int sabedoria, int carisma);

    virtual ~Personagem() = default;

    static int rolarDado(int min, int max);
    static std::unique_ptr<Personagem> criarPersonagem(bool ehJogador);

    virtual void agir(Personagem& alvo)=0;
    void receberDano(int dano);
    int receberDanoDireto(int dano);

    virtual void exibirStatusInicial() const=0;
    void exibirStatusFinal() const;

    const std::vector<Habilidade>& getHabilidades() const;

    virtual TipoEntidade getTipoEntidade() const=0;
    virtual Time getTime() const=0;

    bool estaVivo() const;
    std::string getNome() const;
    int getHp() const;
    int getXp() const;
    int getIniciativa() const;
    int getNivel() const;

    virtual bool getSubiuDeNivel() const=0;
    virtual void resetarSubiuDeNivel()=0;

    bool getImunidadeAtiva() const;
    void setImunidadeAtiva(bool imune);
};