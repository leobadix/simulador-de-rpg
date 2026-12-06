#pragma once

#include <string>

#include "Jogador.hpp"
#include "Tipos.hpp"

class Mago : public Jogador
{
public:
    Mago(std::string nome, int iniciativa, int forca, int destreza, int constituicao,
              int inteligencia, int sabedoria, int carisma, Raca raca);

    virtual ~Mago() override = default;

    void agir(Personagem& alvo) override;
    int calcularDano(Habilidade Habilidade, Equipamento equipamento) override;
    void desbloquearRecursos(int nivel) override;

    std::string getClasse() const override;
};