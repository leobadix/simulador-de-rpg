#pragma once

#include <string>

#include "Jogador.hpp"
#include "Tipos.hpp"

class Arqueiro : public Jogador
{
public:
    Arqueiro(std::string nome, int iniciativa, int forca, int destreza, int constituicao,
              int inteligencia, int sabedoria, int carisma, Raca raca);

    virtual ~Arqueiro() override = default;

    void agir(Personagem& alvo) override;
    int calcularDano(Habilidade Habilidade, Equipamento equipamento) override;
    void desbloquearRecursos(int nivel) override;

    std::string getClasse() const override;
};