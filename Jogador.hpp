#pragma once

#include <string>
#include <vector>
#include <memory>

#include "Personagem.hpp"
#include "Tipos.hpp"
#include "Narracao.hpp"

class Monstro;

class Jogador : public Personagem
{
protected:
    Raca raca;
    bool pegouLoot = false;
    std::string lootPego = "";

    std::vector<Equipamento> equipamentos;

public:
    Jogador(std::string nome, int iniciativa, int forca, int destreza, int constituicao,
            int inteligencia, int sabedoria, int carisma, Raca raca);

    virtual ~Jogador() override = default;

    virtual int calcularDano(Habilidade Habilidade, Equipamento equipamento)=0;
    virtual void agir(Personagem& alvo)=0;

    void ganharXp(int quantidade);    
    virtual void desbloquearRecursos(int nivel)=0;

    void pegarLoot(Monstro& alvo);
    bool getPegouLoot() const;
    void resetarPegouLoot();
    const std::string& getLootPego();

    void exibirStatusInicial() const override;

    TipoEntidade getTipoEntidade() const override;
    Time getTime() const override;

    const std::vector<Equipamento>& getEquipamentos() const;
    virtual std::string getClasse() const=0;
    std::string getRaca() const;

    bool getSubiuDeNivel() const override;
    void resetarSubiuDeNivel() override;
};
