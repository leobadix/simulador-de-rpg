#pragma once

#include <vector>
#include <memory>

#include "Personagem.hpp"
#include "Assistente.hpp"

class Boss;

class Jogo
{
private:
    int rodada = 0;
    int maxRodadas = 100;
    int jogadoresMortos = 0;
    int monstrosMortos = 0;
    
    bool terminou = false;

    std::vector<std::unique_ptr<Personagem>> personagens;
    std::unique_ptr<Assistente> assistente;

public:
    Jogo() = default;           
    ~Jogo() = default;
    
    void iniciarJogo();
    void inicializarRodada();

    void inicializarAssistente();
    bool assistentePodeAparecer();
    Personagem* escolherAlvoAssistente();

    void adicionarPersonagem(std::unique_ptr<Personagem> personagem);
    void ordenarPorIniciativa();

    void tratarMorte(Personagem* atacante, Personagem& alvo);
    
    void anunciarVitoriaJogadores();
    void anunciarVitoriaMonstros();
    void anunciarEmpate();
    
    Boss* buscarBoss();
    void bossProvocar(Boss& boss);
    void bossResponder(Boss& boss, Personagem& alvo, bool& rodadaReviveuBoss);

    Personagem* buscarAlvoInimigo(const Time timeAtacante);
    void executarAcoes();
    void verificarEliminacoes();

    bool existemMonstrosVivos() const;
    bool existemJogadoresVivos() const;

    void mostrarStatus() const;
    int getRodada() const;
};
