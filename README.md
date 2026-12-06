# Simulador de RPG: A Queda das Muralhas

Simulador de batalha de RPG por turnos, executado no terminal, escrito em **C++** com foco em **Programação Orientada a Objetos**. Heróis (Guerreiro, Mago e Arqueiro) enfrentam hordas de monstros e, por fim, o Boss **Fundador**. A partida é totalmente automática: o código sorteia os personagens, decide as ações e narra o que acontece.

---

## Sumário

1. [Como compilar e executar](#como-compilar-e-executar)
2. [Estrutura de arquivos](#estrutura-de-arquivos)
3. [Visão geral da arquitetura](#visão-geral-da-arquitetura)
4. [Hierarquia de classes](#hierarquia-de-classes)
5. [Responsabilidades de cada módulo](#responsabilidades-de-cada-módulo)
6. [Fluxo da partida](#fluxo-da-partida)
7. [Regras e mecânicas](#regras-e-mecânicas)
8. [O Assistente](#o-assistente)
9. [O Boss em detalhe](#o-boss-em-detalhe)
10. [Controle de mortes](#controle-de-mortes)
11. [Narração e introdução](#narração-e-introdução)
12. [Decisões de projeto](#decisões-de-projeto)
13. [Licença](#licença)

---

## Como compilar e executar

Requisitos: compilador com suporte a **C++14 ou superior** (o código usa `std::make_unique`, lambdas e `auto` em parâmetros de lambda) e terminal com suporte a UTF-8 para exibir os acentos.

```bash
g++ -std=c++17 *.cpp -o programa
./programa          # Linux / macOS
programa.exe        # Windows
```

> No Windows, se os acentos aparecerem quebrados, execute `chcp 65001` antes de iniciar o programa.

---

## Estrutura de arquivos

```
.
├── main.cpp            # ponto de entrada: cria os personagens e inicia o Jogo
├── Tipos.hpp           # enums do projeto e funções ...ParaString
├── Personagem.hpp/cpp  # classe base abstrata, defesa, dado e fábrica criarPersonagem()
├── Jogador.hpp/cpp     # base dos heróis: XP, nível, loot e equipamentos
├── Guerreiro.hpp/cpp   # classe concreta de Jogador
├── Mago.hpp/cpp        # classe concreta de Jogador
├── Arqueiro.hpp/cpp    # classe concreta de Jogador
├── Monstro.hpp/cpp     # monstros comuns (Troll, Goblin, Gigante)
├── Boss.hpp/cpp        # Boss final, especialização de Monstro
├── Assistente.hpp/cpp  # aliado que surge a cada 3 rodadas
├── Jogo.hpp/cpp        # motor da partida (rodadas, iniciativa, alvos, mortes, vitória)
└── Narracao.hpp/cpp    # apresentação: banner, prólogo, regras e efeito de digitação
```

---

## Visão geral da arquitetura

O projeto é dividido em **três camadas**:

```
┌──────────────────────────────────────────────────────────────┐
│  APRESENTAÇÃO      Narracao                                  │
│  (texto, banner, efeito de digitação, fichas iniciais)       │
├──────────────────────────────────────────────────────────────┤
│  MOTOR DO JOGO     Jogo                                      │
│  (rodadas, iniciativa, escolha de alvo, mortes, vitória)     │
├──────────────────────────────────────────────────────────────┤
│  MODELO            Personagem → Jogador / Monstro → Boss     │
│  (atributos, ataque, defesa, habilidades)  + Assistente      │
└──────────────────────────────────────────────────────────────┘
```

- **Modelo:** cada personagem sabe *agir* (atacar um alvo) e *receber dano*. Não conhece o fluxo da partida.
- **Motor:** a classe `Jogo` é dona de todos os personagens e decide **quem age, contra quem e o que acontece depois** (morte, loot, nível, fim de jogo).
- **Apresentação:** `Narracao` cuida do que não é regra de jogo. Recebe os dados por parâmetro e não conhece a classe `Jogo`.

A comunicação é **polimórfica**: o `Jogo` guarda tudo em um único `std::vector<std::unique_ptr<Personagem>>` e chama `agir(alvo)` sem saber se está lidando com um Guerreiro, um Goblin ou o Boss.

---

## Hierarquia de classes

```mermaid
classDiagram
    class Personagem {
        <<abstract>>
        #string nome
        #int hp
        #int iniciativa
        #int forca, destreza, constituicao
        #int inteligencia, sabedoria, carisma
        #bool imunidadeAtiva
        +agir(Personagem alvo)*
        +receberDano(int)
        +receberDanoDireto(int) int
        +estaVivo() bool
        +getTipoEntidade() TipoEntidade*
        +getTime() Time*
        +rolarDado(int, int)$
        +criarPersonagem(bool ehJogador)$
    }
    class Jogador {
        -int xp
        -Raca raca
        +ganharXp(int)
        +pegarLoot(Monstro)
    }
    class Guerreiro
    class Mago
    class Arqueiro
    class Monstro {
        -TipoMonstro tipo
        +subirDeNivel()
        +soltarLoot() Loot
    }
    class Boss {
        -bool jaReviveuParceiro
        -bool usouInfeccao
        -bool protegidoNaRodada
        +agir(Personagem alvo)
        +provocar(Personagem alvo)
        +iniciarTurno()
        +reviverMonstro()$
    }
    class Assistente {
        +executarHabilidade(Personagem alvo)
    }
    class Jogo {
        -vector~unique_ptr~Personagem~~ personagens
        -unique_ptr~Assistente~ assistente
        +iniciarJogo()
        -executarAcoes()
        -buscarAlvoInimigo(Time)
        -escolherAlvoAssistente()
        -tratarMorte(Personagem, Personagem)
    }
    class Narracao {
        <<namespace>>
        +exibirIntroducao()
        +digitar()
        +secao()
        +revelar()
    }

    Personagem <|-- Jogador
    Personagem <|-- Monstro
    Jogador <|-- Guerreiro
    Jogador <|-- Mago
    Jogador <|-- Arqueiro
    Monstro <|-- Boss
    Jogo o-- Personagem : possui
    Jogo *-- Assistente
    Jogo ..> Narracao : usa
```

`Boss` herda de `Monstro`, mas se comporta como um tipo próprio: `getTipoEntidade()` devolve `TipoEntidade::BOSS` e ele tem regras próprias de alvo, de ação e de ciclo de vida.

---

## Responsabilidades de cada módulo

### `Tipos.hpp`
Concentra os `enum class` (`TipoEntidade`, `Time`, `Raca`, `TipoMonstro`, `Equipamento`, `Habilidade`, `Loot`) e as funções `...ParaString`, usadas para exibir os valores no terminal. Usar enums em vez de strings transforma comparações incorretas em erro de compilação.

### `Personagem`
Classe base abstrata com os atributos comuns, as flags de rodada e a lógica de defesa.

- `agir(Personagem&)`: método virtual puro; cada subclasse define o seu ataque.
- `receberDano(int)`: aplica a defesa do tipo do personagem (tabela em [Defesa](#defesa)) e depois o dano.
- `receberDanoDireto(int)`: ignora a defesa e **retorna o dano realmente aplicado**.
- `rolarDado(min, max)`: gerador de números aleatórios estático (`std::mt19937` semeado por `std::random_device`), usado por todo o projeto.
- `criarPersonagem(bool ehJogador)`: **fábrica** que sorteia classe, nome e atributos. A primeira chamada com `false` cria obrigatoriamente o Boss; as seguintes criam monstros comuns. Se a lista de nomes se esgotar, usa um nome genérico numerado.

### `Jogador` e subclasses
`Jogador` guarda XP, raça, equipamentos e o loot coletado na rodada. Cada ponto de dano efetivamente causado vira XP (`ganharXp`).

| Nível | XP necessário | Efeito |
|---|---|---|
| 2 | 40 | Desbloqueia a 2ª habilidade da classe |
| 3 | 80 | Desbloqueia o 2º equipamento da classe |
| 4 | 120 | Bônus de atributos da classe (+2) |
| 5 | 180 | Bônus de atributos da classe (+4) |

Toda subida de nível também concede **+1 em todos os atributos**.

| Classe | Habilidades | Equipamentos | Observações |
|---|---|---|---|
| **Guerreiro** | Golpe Poderoso, Dano Severo | Espada, Lança | Dano baseado em força e carisma |
| **Mago** | Bola de Fogo, Cura | Cajado, Amuleto Sagrado | A partir do nível 2 pode se curar (+50 HP). O limite é de 2 curas por partida, com contador compartilhado entre os Magos |
| **Arqueiro** | Tiro Preciso, Chuva de Flechas | Arco, Flechas Incendiárias | Dano baseado em destreza e constituição |

### `Monstro`
Três tipos (Troll, Goblin, Gigante), cada um com seu loot. Começam com *Raiva* e *Investida Mortal* e, ao subir para o nível 2, ganham uma habilidade do tipo (Mordida Faminta, Ácido Corrosivo ou Pisada Esmagadora). O nível máximo é 3. O monstro solta `Loot` ao morrer, consumido por `Jogador::pegarLoot`.

### `Boss`
Ver [O Boss em detalhe](#o-boss-em-detalhe).

### `Assistente`
Ver [O Assistente](#o-assistente).

### `Jogo`

| Método | Função |
|---|---|
| `iniciarJogo()` | Exibe a introdução (via `Narracao`) e inicia o laço de rodadas. |
| `executarAcoes()` | Laço principal da partida. |
| `inicializarRodada()` | Incrementa a rodada, zera a imunidade dos não-Boss e as flags de nível e loot. Encerra a partida em empate ao atingir o limite de rodadas. |
| `ordenarPorIniciativa()` | Ordena os personagens por iniciativa, maior primeiro. |
| `buscarAlvoInimigo()` | Escolhe o alvo de um ataque (regras em [Escolha de alvo](#escolha-de-alvo)). |
| `escolherAlvoAssistente()` | Sorteia o alvo do Assistente entre os personagens vivos, exceto o Boss. |
| `tratarMorte()` | Concentra toda a lógica de "alguém morreu". |
| `bossProvocar()` / `bossResponder()` | Comportamento do Boss nos modos bloqueado e desbloqueado. |
| `inicializarAssistente()` | Sorteia o nome e cria o Assistente da rodada. |
| `mostrarStatus()` | Resumo no fim de cada rodada. |
| `verificarEliminacoes()` | Remove os mortos do vetor e checa se restam jogadores. |
| `anunciarVitoriaJogadores()` / `anunciarVitoriaMonstros()` / `anunciarEmpate()` | Mensagens de encerramento da partida. |

---

## Fluxo da partida

```mermaid
flowchart TD
    A["main: cria personagens com criarPersonagem"] --> B["Jogo::iniciarJogo"]
    B --> C["Narracao::exibirIntroducao"]
    C --> D["Jogo::executarAcoes"]
    D --> E["inicializarRodada"]
    E --> F{"Limite de rodadas?"}
    F -- sim --> Z["Empate: fim da partida"]
    F -- não --> G["Boss: iniciarTurno"]
    G --> H["Assistente aparece se a rodada for múltipla de 3 e sorteia o alvo"]
    H --> I["ordenarPorIniciativa"]
    I --> J["Para cada personagem, em ordem de iniciativa"]
    J --> K{"É a vez do alvo do Assistente?"}
    K -- sim --> L["Assistente age sobre o alvo, ou sobre outro vivo se ele já morreu"]
    K -- não --> M
    L --> M{"O personagem está vivo?"}
    M -- não --> U
    M -- sim --> N{"É o Boss?"}
    N -- sim --> O{"Há monstros vivos?"}
    O -- sim --> P["Boss provoca"]
    O -- não --> P2["Nada: o Boss só responde aos jogadores"]
    N -- não --> Q["buscarAlvoInimigo + agir"]
    Q --> R["tratarMorte"]
    R --> S{"Quem agiu foi um jogador?"}
    S -- sim --> T["bossResponder"]
    P --> U
    P2 --> U
    S -- não --> U
    T --> U["Próximo personagem"]
    U --> J
    U --> V["Fim da rodada: mostrarStatus, revive zumbi, verificarEliminacoes"]
    V --> D
```

**Ordem de um turno:**

1. Se o personagem é o alvo sorteado do Assistente, o Assistente age primeiro. Isso acontece mesmo que o alvo já tenha morrido (nesse caso, a ação vai para outro personagem vivo).
2. Se o personagem morreu, o turno dele é pulado.
3. Se for o Boss, ele só provoca (e apenas se ainda houver monstros vivos). Nunca ataca por conta própria.
4. Caso contrário, o personagem escolhe um alvo e executa `agir(alvo)`.
5. `tratarMorte()` processa um eventual abate.
6. Se quem agiu foi um **jogador**, o Boss tenta responder atacando esse mesmo jogador.

---

## Regras e mecânicas

### Escolha de alvo
`buscarAlvoInimigo()` tenta três etapas, em ordem:

1. Primeiro inimigo vivo que **ainda não foi atacado na rodada** (`imunidadeAtiva == false`).
2. Qualquer inimigo vivo **exceto o Boss**, sorteado.
3. Qualquer inimigo vivo, incluindo o Boss, **exceto se ele estiver protegido pela Necromância**.

O Boss nasce com `imunidadeAtiva = true` e a flag nunca é zerada, então a 1ª etapa nunca o escolhe. A 2ª o exclui pelo tipo. Por isso ele só é alcançado pela 3ª etapa, quando não resta nenhum outro inimigo.

### Defesa
Ao receber dano comum, o personagem rola de 1 a 100:

| Tipo | Defesa total | Defesa parcial | Sem defesa | Bônus na defesa parcial |
|---|---|---|---|---|
| Jogador | 1–10 | 11–40 | 41–100 | +1 a +5 |
| Monstro | 1–5 | 6–20 | 21–100 | +1 a +5 |
| Boss | 1–30 | 31–60 | 61–100 | +5 a +10 |

Na defesa parcial, o dano é reduzido por `(constituição + destreza) / 2` mais o bônus. O HP nunca fica negativo.

### Progressão
- **Jogadores** ganham XP pelo dano causado e sobem até o nível 5.
- **Monstros** sobem de nível **todos juntos** sempre que um jogador morre (até o nível 3). O Boss não sobe de nível.
- **Loot:** o jogador que abate um monstro recebe um item que melhora um atributo.

### Fim da partida

| Condição | Resultado |
|---|---|
| O Boss morre | Os Jogadores vencem |
| Todos os jogadores morrem | Os Monstros vencem |
| Atinge o limite de rodadas (`maxRodadas`) | Empate. O limite funciona como rede de segurança contra partidas que nunca terminam |

Cada final tem uma frase de fechamento própria, que ecoa o prólogo.

---

## O Assistente

A cada 3 rodadas (3, 6, 9...), um novo Assistente com nome sorteado surge e escolhe, ao acaso, um personagem vivo como alvo. A ação ocorre **na vez de iniciativa do alvo**.

| Alvo | Ação (sorteada) | Efeito |
|---|---|---|
| Jogador | Benção Sagrada | +10 a +20 de HP (limite de 100) |
| Jogador | Lição de Mestre | +10 a +20 de XP |
| Jogador | Foco Total | +1 em um atributo aleatório |
| Monstro | Poção Venenosa | 10 a 20 de dano direto; pode matar |
| Monstro | Maldição da Fraqueza | -2 de força (mínimo 1) |

- **O Assistente nunca interage com o Boss.** Ele é excluído do sorteio (`escolherAlvoAssistente`) e, como segurança, `executarHabilidade` ignora qualquer alvo do tipo Boss. A luta com o Boss é só entre heróis e Boss.
- **O Assistente sempre age** nas rodadas em que aparece. Se o alvo sorteado morrer antes da vez dele, a ação é redirecionada para outro personagem vivo (também sorteado, exceto o Boss).
- Monstros mortos pelo Assistente contam como baixa, mas não geram loot para nenhum jogador.

---

## O Boss em detalhe

O Boss é a exceção da arquitetura: **não age na própria vez de iniciativa**. Seu comportamento depende de três estados.

### Estados

| Estado | Quando | Jogadores o atacam? | O que o Boss faz |
|---|---|---|---|
| **Bloqueado** | Há monstros vivos | Não | Na vez dele, `provocar()` (sem dano) |
| **Desbloqueado** | Sem monstros e sem proteção | Sim | Responde a cada jogador logo depois da ação desse jogador (`bossResponder`) |
| **Protegido** | Da Necromância até o fim da rodada | Não: o jogador fica sem alvo e o log avisa | Não responde mais a ninguém |

O duelo é **intercalado**: com o Boss desbloqueado, o log sai como `jogador ataca o Boss → Boss ataca o mesmo jogador`.

### Fases por HP (em `Boss::agir`)

| HP do Boss | Comportamento |
|---|---|
| **≥ 60** | Ataque físico: Cólera ou Investida Implacável (esta com +12 de dano). |
| **20 a 59** | Sorteia uma habilidade especial: Infecção, Roubo de Alma ou Aniquilação Celestial. |
| **< 20** | Usa **Necromância** uma única vez. Depois disso, ataca com **Apelação** (+30% de dano). |

### Habilidades especiais
- **Infecção:** 15 de dano direto em todos os jogadores vivos. Limitada a **uma vez por rodada**.
- **Roubo de Alma:** 20 de dano direto no alvo; o Boss cura **apenas o dano realmente causado**.
- **Aniquilação Celestial:** reduz o HP do alvo pela metade (um alvo com 1 de HP morre).
- **Necromância:** o Boss revive um monstro-zumbi no **fim da rodada**. Como o zumbi é um monstro vivo, o Boss volta ao estado bloqueado até ele morrer. Depois disso, o duelo recomeça com a Apelação.

### Flags e funções ligadas à possibilidade de ser atacado

| Elemento | Papel |
|---|---|
| `imunidadeAtiva` (Boss) | Sempre `true`. Impede que a 1ª etapa de `buscarAlvoInimigo` escolha o Boss. |
| `existemMonstrosVivos()` | Define bloqueado ou desbloqueado: usada na vez do Boss e em `bossResponder`. |
| `protegidoNaRodada` / `estaProtegido()` | Ligada por `setJaReviveuParceiro()` e zerada em `iniciarTurno()`. Exclui o Boss da 3ª etapa de busca de alvo e fecha a brecha da rodada da Necromância, em que o zumbi ainda não nasceu. |
| `jaReviveuParceiro` | Garante que a Necromância ocorra uma única vez e escolhe a ramificação do ataque com HP baixo. |
| `rodadaReviveuBoss` (local em `executarAcoes`) | Impede novas respostas do Boss na rodada da Necromância e avisa o fim da rodada para criar o zumbi. |
| `usouInfeccao` / `infeccaoUsadaNoTurno` | A primeira avisa o `Jogo` para aplicar o dano em todos os jogadores; a segunda limita a Infecção a uma vez por rodada. |

---

## Controle de mortes

Um personagem está morto quando `hp == 0`. Quem morre **permanece no vetor** até `verificarEliminacoes()`, no fim da rodada; apagar no meio do laço invalidaria os índices. Por isso todos os laços e buscas filtram por `estaVivo()`.

`tratarMorte(atacante, alvo)` é o ponto único de tratamento. Se o alvo ainda está vivo, não faz nada. Caso contrário:

| Tipo que morreu | Efeito |
|---|---|
| Boss | Anuncia a vitória dos Jogadores e define `terminou`. |
| Jogador | `jogadoresMortos++`, todos os monstros sobem de nível e, se não restar jogador vivo, anuncia a vitória dos Monstros. |
| Monstro | `monstrosMortos++` e, se o atacante for um `Jogador`, ele pega o loot. |

A função **não** protege contra contagem dupla: a segurança vem de cada ponto de dano chamá-la **uma única vez** logo depois do dano. Isso vale para a ação normal, para a ação do Assistente (com atacante `nullptr`) e para `bossResponder` (alvo do golpe e, no caso da Infecção, cada jogador atingido).

`terminou` é checada depois de cada morte, em todos os laços, para interromper a rodada imediatamente. O resumo e a limpeza do fim da rodada só rodam se `!terminou`.

---

## Narração e introdução

`Narracao` é um `namespace` com funções livres de apresentação:

| Função | Uso |
|---|---|
| `pausa(ms)` | Espera (multiplicada por `ESCALA_PAUSA`). |
| `digitar(texto, ms)` | Imprime letra por letra, respeitando UTF-8. |
| `secao(titulo)` | Imprime um título de seção (`// TÍTULO`). |
| `revelar(arte)` | Imprime um bloco de texto linha por linha (usado no banner). |
| `perguntarPularIntroducao()` | Pergunta se o usuário quer pular o prólogo e as regras. |
| `exibirIntroducao(personagens)` | Monta toda a abertura. |

**Ordem da abertura:** banner → pergunta de pular → prólogo e regras (se não pulado) → fichas dos heróis, das hordas e do Boss → "QUE A BATALHA COMECE!". O banner e as fichas aparecem sempre; só o prólogo e as regras podem ser pulados.

As configurações ficam no topo de `Narracao.cpp`:

```cpp
constexpr bool   EFEITO_DIGITACAO = true;   // false = imprime tudo de uma vez
constexpr int    MS_POR_LETRA     = 25;     // maior = mais lento
constexpr double ESCALA_PAUSA     = 1.5;    // multiplica todas as pausas
```

---

## Decisões de projeto

- **Polimorfismo no laço principal.** O `Jogo` trata todos como `Personagem` e só faz `dynamic_cast` quando precisa de algo específico (loot do `Jogador`, nível do `Monstro`, mecânicas do `Boss`).
- **Propriedade clara com `unique_ptr`.** O `Jogo` é dono dos personagens; a remoção dos mortos acontece só no fim da rodada.
- **Lógica de morte centralizada** em `tratarMorte()`, em vez de repetida em cada caminho de ataque.
- **Apresentação desacoplada.** `Narracao` não conhece `Jogo`; recebe o vetor de personagens por parâmetro.
- **Boss sem turno próprio.** Em vez de ser tratado como um monstro comum, ele reage aos jogadores, o que produz o duelo intercalado e permite bloqueá-lo enquanto houver monstros.
- **Assistente fora da luta contra o Boss.** O Boss só interage com heróis, o que evita que uma ação aleatória do Assistente antecipe ou decida o confronto final.
- **Aleatoriedade única.** Todo sorteio usa `Personagem::rolarDado()`, com um único gerador `std::mt19937`.
- **Fábrica de personagens.** `criarPersonagem()` garante diversidade: o primeiro jogador é Guerreiro, o segundo é Mago, e o primeiro monstro criado é sempre o Boss.
- **Enums em vez de strings** para tipo, time, raça, habilidades, equipamentos e loot.

---
