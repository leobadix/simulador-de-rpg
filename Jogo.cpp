#include <algorithm>
#include <random>
#include <iostream>
#include <string>

#include "Jogo.hpp"
#include "Personagem.hpp"
#include "Jogador.hpp"
#include "Monstro.hpp"
#include "Assistente.hpp"
#include "Boss.hpp"
#include "Narracao.hpp"

void Jogo::iniciarJogo() {
    Narracao::exibirIntroducao(personagens);
    executarAcoes();
}

void Jogo::inicializarRodada() {
    if (rodada >= maxRodadas) {
        anunciarEmpate();
        return;
    }
    rodada++;
    std::cout << "\n---------------------- Iniciando Rodada " << rodada << " ----------------------\n" << std::endl;

    for (auto& personagem : personagens) {

        if (personagem->getTipoEntidade() != TipoEntidade::BOSS) {
            personagem->setImunidadeAtiva(false);    // só perde a imunidade quando todos os monstros morrem em getMonstrosVivos()
        }

        personagem->resetarSubiuDeNivel();    // reseta a flag de nível de todos os personagens para a nova rodada (mostrarStatus())

        if (personagem->getTipoEntidade() == TipoEntidade::JOGADOR) {
            auto* jogador = dynamic_cast<Jogador*>(personagem.get());
            if (jogador != nullptr) {
                jogador->resetarPegouLoot();    // reseta a flag de loot dos jogadores que pegaram loot na rodada (mostrarStatus())
            }
        }
    }
}  

void Jogo::inicializarAssistente() {

    static int contadorAssistentes = 0;
    static std::vector<std::string> nomesAssistentes = {"Levi", "Erwin", "Hange", "Floch", "Marco", "Pocco", "Zeke", "Gabi", "Falco", "Historia"};
    std::string nome;

    contadorAssistentes++;

    if (nomesAssistentes.empty()) {
        nome = "Assistente " + std::to_string(contadorAssistentes);      // evita esgotamento dos nomes
    } else {
        // retira o nome já usado do vetor
        int idx = Personagem::rolarDado(0, nomesAssistentes.size() - 1);
        nome = nomesAssistentes[idx];
        nomesAssistentes.erase(nomesAssistentes.begin() + idx);
    }
    assistente = std::make_unique<Assistente>(nome);
}

bool Jogo::assistentePodeAparecer() {
    return rodada > 0 && rodada % 3 == 0;
}

Personagem* Jogo::escolherAlvoAssistente() {
    std::vector<Personagem*> candidatos;

    for (auto& personagem : personagens) {
        if (personagem->estaVivo() && personagem->getTipoEntidade() != TipoEntidade::BOSS) {
            candidatos.push_back(personagem.get());
        }
    }

    if (candidatos.empty()) {
        return nullptr;
    }
    return candidatos[Personagem::rolarDado(0, candidatos.size() - 1)];
}

void Jogo::adicionarPersonagem(std::unique_ptr<Personagem> personagem) {
    personagens.push_back(std::move(personagem));
}

void Jogo::ordenarPorIniciativa() {
    std::stable_sort(personagens.begin(), personagens.end(), [](const std::unique_ptr<Personagem>& a, const std::unique_ptr<Personagem>& b) {
        return a->getIniciativa() > b->getIniciativa();
    });
}

void Jogo::anunciarVitoriaJogadores() {
    mostrarStatus();
    std::cout << "\n================================================================\n";
    std::cout << "      O Fundador jaz entre os escombros que ele mesmo trouxe.\n";
    std::cout << "                Os Jogadores venceram a partida!\n";
    std::cout << "================================================================\n" << std::endl;
    terminou = true;
}

void Jogo::anunciarVitoriaMonstros() {
    mostrarStatus();
    std::cout << "\n================================================================\n";
    std::cout << "             Os portões cedem. Os sinos já não tocam.\n";
    std::cout << "                 Os Monstros venceram a partida!\n";
    std::cout << "================================================================\n" << std::endl;
    terminou = true;
}

void Jogo::anunciarEmpate() {
    std::cout << "\n================================================================\n";
    std::cout << "         O amanhecer chega. As Muralhas resistem... por ora.\n";
    std::cout << "                  A partida terminou empatada.\n";
    std::cout << "================================================================\n" << std::endl;
    terminou = true;
}

void Jogo::tratarMorte(Personagem* atacante, Personagem& alvo) {
    if (alvo.estaVivo())
        return;

    TipoEntidade tipo = alvo.getTipoEntidade();

    if (tipo == TipoEntidade::BOSS) {
        anunciarVitoriaJogadores();
    }
    else if (tipo == TipoEntidade::JOGADOR) {
        jogadoresMortos++;
        for (auto& personagem : personagens) {
            if (personagem->getTipoEntidade() == TipoEntidade::MONSTRO) {
                if (auto* monstro = dynamic_cast<Monstro*>(personagem.get())) {
                    monstro->subirDeNivel();
                }
            }
        }

        if (!existemJogadoresVivos()) {
            anunciarVitoriaMonstros();
        }
    }
    else if (tipo == TipoEntidade::MONSTRO) {
        monstrosMortos++;
        auto* jogador = dynamic_cast<Jogador*>(atacante);
        auto* monstro = dynamic_cast<Monstro*>(&alvo);
        if (jogador != nullptr && monstro != nullptr) {
            jogador->pegarLoot(*monstro);
        }
    }
}

Boss* Jogo::buscarBoss() {
    for (auto& personagem : personagens) {
        if (auto* boss = dynamic_cast<Boss*>(personagem.get())) {
            return boss;
        }
    }
    return nullptr;
}

// Boss bloqueado: na vez dele, só interage levemente com um jogador vivo
void Jogo::bossProvocar(Boss& boss) {
    std::vector<Personagem*> jogadoresVivos;
    for (auto& personagem : personagens) {
        if (personagem->getTime() == Time::JOGADORES && personagem->estaVivo()) {
            jogadoresVivos.push_back(personagem.get());
        }
    }

    if (!jogadoresVivos.empty()) {
        boss.provocar(*jogadoresVivos[Personagem::rolarDado(0, jogadoresVivos.size() - 1)]);
    }
}

// Boss desbloqueado: responde à ação de um jogador atacando esse mesmo jogador
void Jogo::bossResponder(Boss& boss, Personagem& alvo, bool& rodadaReviveuBoss) {

    if (terminou || !boss.estaVivo() || !alvo.estaVivo()) return;
    if (rodadaReviveuBoss) return;          // já usou Necromância: fica concentrado até o fim da rodada
    if (existemMonstrosVivos()) return;     // ainda bloqueado

    // a Necromância só imprime a mensagem no agir(); é detectada antes
    const bool vaiNecromancia = !boss.getJaReviveuParceiro() && boss.getHp() < 20;

    boss.agir(alvo);

    if (vaiNecromancia) {
        boss.setJaReviveuParceiro();
        rodadaReviveuBoss = true;
        return;
    }

    tratarMorte(&boss, alvo);

    if (boss.getUsouInfeccao()) {
        for (auto& personagem : personagens) {
            if (personagem->getTime() == Time::JOGADORES && personagem->estaVivo()) {
                personagem->receberDanoDireto(15);
                tratarMorte(&boss, *personagem);
            }
        }
        boss.setUsouInfeccao();
    }
}

void Jogo::verificarEliminacoes() {
    personagens.erase(
        std::remove_if(personagens.begin(), personagens.end(), [](const std::unique_ptr<Personagem>& p) {
            return !p->estaVivo();
        }),
        personagens.end()
    );

    if (!existemJogadoresVivos()) {
        anunciarVitoriaMonstros();
    }
}

bool Jogo::existemMonstrosVivos() const {
    return std::any_of(personagens.begin(), personagens.end(), [](const auto& personagem) {
        return personagem->getTipoEntidade() == TipoEntidade::MONSTRO && personagem->estaVivo();
    });
}

bool Jogo::existemJogadoresVivos() const {
    return std::any_of(personagens.begin(), personagens.end(), [](const auto& personagem) {
        return personagem->getTime() == Time::JOGADORES && personagem->estaVivo();
    });
}

Personagem* Jogo::buscarAlvoInimigo(Time timeAtacante) {

    Boss* boss = buscarBoss();
    const bool bossProtegido = (boss != nullptr && boss->estaProtegido());

    // 3 etapas de verificação de um alvo inimigo válido:
    for (const auto& potencialAlvo : personagens) {

    // 1ª tentativa: procura um alvo ideal (vivo, de tipo diferente e ainda não atacado na rodada)
        if (potencialAlvo->getTime() != timeAtacante &&     
            potencialAlvo->estaVivo() &&                            
            potencialAlvo->getImunidadeAtiva() == false) {        
            return potencialAlvo.get();
        }
    }
    
    /* 2ª tentativa: se nenhum alvo ideal foi encontrado, coletamos todos os que atendem às
    condições básicas (vivo e tipo diferente), mesmo que já tenham sido atacados na rodada (exceto o Boss)*/
    std::vector<Personagem*> alvosAlternativos;

    for (const auto& potencialAlvo : personagens) {
        if (potencialAlvo->getTime() != timeAtacante &&     
            potencialAlvo->estaVivo() &&
            potencialAlvo->getTipoEntidade() != TipoEntidade::BOSS) {                            
            alvosAlternativos.push_back(potencialAlvo.get());
        }
    }

    // se encontrou alternativas válidas, escolhemos uma aleatoriamente
    if (!alvosAlternativos.empty()) {
        int idx = Personagem::rolarDado(0, alvosAlternativos.size() - 1);
        return alvosAlternativos[idx];

    } else {
    // 3ª tentativa: ataca qualquer inimigo vivo, incluindo o Boss
        for (const auto& potencialAlvo : personagens) {
            if (potencialAlvo->getTime() != timeAtacante &&     
                potencialAlvo->estaVivo() &&
                !(bossProtegido && potencialAlvo.get() == boss)) {                            
                alvosAlternativos.push_back(potencialAlvo.get());
            }
        }
        if (!alvosAlternativos.empty()) {
            int idx = Personagem::rolarDado(0, alvosAlternativos.size() - 1);
            return alvosAlternativos[idx];
        }
    }
    // se não encontrou nenhum alvo válido:
    return nullptr;
}

void Jogo::executarAcoes() {

    while (!terminou) {

        inicializarRodada();

        if (terminou)
            break;

        bool rodadaReviveuBoss = false;

        Boss* boss = buscarBoss();
        if (boss != nullptr) {
            boss->iniciarTurno();   // libera a Infecção: no máximo 1 por rodada
        }

        Personagem* alvoAssistente = nullptr;

        if (assistentePodeAparecer()) {
            inicializarAssistente();
            alvoAssistente = escolherAlvoAssistente();
        }

        ordenarPorIniciativa();

        // Variável de controle para assegurar que o Assistente executou a ação na rodada
        bool assistenteAgiu = (alvoAssistente == nullptr); 

        for (size_t i = 0; i < personagens.size(); i++) {

            // AÇÃO DO ASSISTENTE: na vez do alvo sorteado, mesmo que ele já tenha morrido
            if (!assistenteAgiu && assistente != nullptr && personagens[i].get() == alvoAssistente) {

                // se o alvo morreu antes da vez dele, sorteia outro
                Personagem* alvoFinal = alvoAssistente->estaVivo() ? alvoAssistente : escolherAlvoAssistente();

                if (alvoFinal != nullptr) {
                    assistente->executarHabilidade(alvoFinal);
                    assistenteAgiu = true;

                    // a Poção Venenosa pode ter matado o alvo
                    if (!alvoFinal->estaVivo()) {
                        tratarMorte(nullptr, *alvoFinal);
                        if (terminou) {
                            break;
                        }
                    }
                }
            }

            if (!personagens[i]->estaVivo())
                continue;

            // vez do Boss na iniciativa: bloqueado só provoca;
            // desbloqueado ele age respondendo aos jogadores (mais abaixo)
            if (personagens[i].get() == boss) {
                if (existemMonstrosVivos()) {
                    bossProvocar(*boss);
                }
                continue;
            }

            // turno normal (Jogadores e Monstros): uma ação
            Personagem* alvo = buscarAlvoInimigo(personagens[i]->getTime());

            if (alvo != nullptr) {
                personagens[i]->agir(*alvo);

                if (alvo->estaVivo() && alvo->getTipoEntidade() != TipoEntidade::BOSS) {
                    alvo->setImunidadeAtiva(true);
                }

                tratarMorte(personagens[i].get(), *alvo);
                if (terminou)
                    break;

                // duelo intercalado: o Boss responde ao jogador que acabou de agir
                if (boss != nullptr && 
                    personagens[i]->getTipoEntidade() == TipoEntidade::JOGADOR && 
                    personagens[i]->estaVivo()) {
                    bossResponder(*boss, *personagens[i], rodadaReviveuBoss);
                    if (terminou) 
                        break;
                }
            }
            else if (personagens[i]->getTipoEntidade() == TipoEntidade::JOGADOR &&
                    boss != nullptr && boss->estaProtegido()) {
                std::cout << personagens[i]->getNome() << " não encontra brechas: " << boss->getNome() << " está protegido pela energia da Necromância." << std::endl;
            }
        }

        if (!terminou) {
            mostrarStatus();

            if (rodadaReviveuBoss) {
                auto novoMonstro = Boss::reviverMonstro();
                if (novoMonstro != nullptr) {
                    adicionarPersonagem(std::move(novoMonstro));
                }
            }

            verificarEliminacoes();
        }
    }
}


void Jogo::mostrarStatus() const {

    std::cout << '\n';
    std::cout << "// Resumo da rodada\n" << std::endl;

    std::cout << "- Status:" << std::endl;
    for (auto& personagem : personagens) {
        if (personagem->estaVivo())
            personagem->exibirStatusFinal();
    }

    std::cout << '\n';
    std::cout << "- Atualizações:" << std::endl;

    bool subiuDeNivelJogador = false;
    bool pegouLootRodada = false;

    bool subiuDeNivelMonstros = false;
    int nivelAlcancadoMonstros = 0;

    for (auto& personagem : personagens) {

        if (personagem->getSubiuDeNivel() == true && personagem->estaVivo()) {
            
            if (personagem->getNivel() == 2) {
                const auto& habilidades = personagem->getHabilidades();
                if (!habilidades.empty()) {
                    std::cout << personagem->getNome() << " desbloqueou " << habilidadeParaString(habilidades.back()) << '.' << std::endl;
                }
                
            } else if (personagem->getNivel() == 3) {
                if (personagem->getTime() == Time::JOGADORES) {
                    auto* jogador = dynamic_cast<Jogador*>(personagem.get());

                    if (jogador != nullptr) {
                        const auto& equipamentos = jogador->getEquipamentos();
                        if (!equipamentos.empty()) {
                            std::cout << personagem->getNome() << " desbloqueou " << equipamentoParaString(equipamentos.back()) << '.' << std::endl;
                        }
                    }
                }
            } else if (personagem->getNivel() > 3){
               std::cout << personagem->getNome() << " subiu para o nível " << personagem->getNivel() << '.' << std::endl;
            }

            subiuDeNivelJogador = true;
        }

        auto* jogador = dynamic_cast<Jogador*>(personagem.get());

        if (jogador != nullptr && jogador->getPegouLoot() == true) {
            std::cout << jogador->getNome() << " pegou " << jogador->getLootPego() << '.' << std::endl;
            pegouLootRodada = true;
        }
        else if (personagem->getTipoEntidade() == TipoEntidade::MONSTRO) {
            if (personagem->getSubiuDeNivel() == true) {
                subiuDeNivelMonstros = true;
                nivelAlcancadoMonstros = personagem->getNivel();
            }
        }
    }

    if (subiuDeNivelMonstros && nivelAlcancadoMonstros >= 3) {
        std::cout << "Todos os monstros subiram para o nível " << nivelAlcancadoMonstros << '.' << std::endl;
    }

    if (!subiuDeNivelJogador && !subiuDeNivelMonstros) {
        std::cout << "Nenhum jogador ou monstro subiu de nível." << std::endl;
    }

    if (!pegouLootRodada) {
        std::cout << "Nenhum jogador pegou Loot." << std::endl;
    }

    std::cout << '\n';
    std::cout << "- Baixas até agora:" << std::endl;
    std::cout << jogadoresMortos << " Jogador(es) morto(s)." << std::endl;
    std::cout << monstrosMortos << " Monstro(s) morto(s)." << std::endl;
    std::cout << '\n';
}

int Jogo::getRodada() const {
    return rodada;
}