#pragma once

#include <string>
#include <vector>
#include <memory>

#include "Personagem.hpp"
#include "Tipos.hpp"

class Monstro : public Personagem
{
protected:
    TipoMonstro tipo;
    
    std::vector<Loot> loots;

public:
    Monstro(std::string nome, int iniciativa, int forca, int destreza, int constituicao,
                    int inteligencia, int sabedoria, int carisma, TipoMonstro tipo);

    virtual ~Monstro() override = default;

    virtual int calcularDano(Habilidade habilidade);
    void agir(Personagem& alvo) override;
    Loot soltarLoot();

    void subirDeNivel();
    
    void exibirStatusInicial() const override;

    TipoEntidade getTipoEntidade() const override;
    Time getTime() const override;
    const std::vector<Loot>& getLoots() const;
    std::string getTipo() const;
    int getNivel() const;

    bool getSubiuDeNivel() const override;
    void resetarSubiuDeNivel() override;
};
