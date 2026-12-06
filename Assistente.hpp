#pragma once

#include <string>

class Personagem;
class Boss;

class Assistente
{
private:
    std::string nome;

public:
    Assistente(std::string nome);
    ~Assistente() = default;

    void executarHabilidade(Personagem* alvo);

    void ajudarJogador(Personagem* alvo);
    void atrapalharMonstro(Personagem* alvo);

    std::string getNome() const;
};