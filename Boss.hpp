#pragma once

#include <vector>
#include <string>

#include "Monstro.hpp"
#include "Tipos.hpp"
#include "Jogo.hpp"

class Boss : public Monstro
{
private:
    bool jaReviveuParceiro = false;
    bool usouInfeccao = false;
    bool infeccaoUsadaNoTurno = false;
    bool protegidoNaRodada = false;

    void atacar(Personagem& alvo, bool apelando);

    std::vector<Habilidade> habilidadesEspeciais;

public:
    Boss(std::string nome, int iniciativa, int forca, int destreza, int constituicao,
         int inteligencia, int sabedoria, int carisma, TipoMonstro tipo);

    virtual ~Boss() override = default;

    void iniciarTurno();

    int calcularDano(Habilidade habilidade);

    void provocar(Personagem& alvo);
    void agir(Personagem& alvo) override;
    
    int apelar(int dano);
    static std::unique_ptr<Personagem> reviverMonstro();

    bool getJaReviveuParceiro() const;
    void setJaReviveuParceiro();

    TipoEntidade getTipoEntidade() const override;

    bool getUsouInfeccao() const;
    void setUsouInfeccao();

    bool estaProtegido() const;
};