#pragma once

#include <string>

enum class TipoEntidade {
    JOGADOR,
    MONSTRO,
    BOSS
};

enum class Time {
    JOGADORES,
    MONSTROS
};

enum class Raca {
    HUMANO,
    ELFO,
    ANAO
};

enum class TipoMonstro {
    TROLL,
    GOBLIN,
    GIGANTE
};

enum class Equipamento {
    ESPADA,                 // GUERREIRO
    LANCA,

    CAJADO,                 // MAGO
    AMULETO_SAGRADO,

    ARCO,                   // ARQUEIRO
    FLECHAS_INCENDIARIAS    
};

enum class Habilidade {
    GOLPE_PODEROSO,         // GUERREIRO
    DANO_SEVERO,

    BOLA_DE_FOGO,           // MAGO
    CURA,

    TIRO_PRECISO,           // ARQUEIRO
    CHUVA_DE_FLECHAS,

    RAIVA,                  // MONSTROS
    INVESTIDA_MORTAL,

    MORDIDA_FAMINTA,        // TROLL
    ACIDO_CORROSIVO,        // GOBLIN
    PISADA_ESMAGADORA,      // GIGANTE

    INFECCAO,               // BOSS
    ROUBO_DE_ALMA,
    ANIQUILACAO_CELESTIAL,
    COLERA,
    INVESTIDA_IMPLACAVEL
};

enum class Loot {
    CORACAO_DE_TROLL,       // TROLL
    PELE_DE_TROLL,

    PRESA_DE_GOBLIN,        // GOBLIN
    MOEDA_DE_OURO,

    PEDRA_MAGICA,           // GIGANTE
    ARMA_LENDARIA,
    
    NENHUM
};

// Funções inline para conventer os enums para texto:

inline std::string entidadeParaString(TipoEntidade e) {
    if (e == TipoEntidade::JOGADOR) return "Jogador";
    if (e == TipoEntidade::MONSTRO) return "Monstro";
    return "Boss";
}

inline std::string timeParaString(Time t) {
    if (t == Time::JOGADORES) return "Jogadores";
    return "Monstros";
}

inline std::string racaParaString(Raca r) {
    if (r == Raca::HUMANO) return "Humano";
    if (r == Raca::ELFO) return "Elfo";
    return "Anao";
}

inline std::string tipoParaString(TipoMonstro t) {
    if (t == TipoMonstro::TROLL) return "Troll";
    if (t == TipoMonstro::GOBLIN) return "Goblin";
    return "Gigante";
}

inline std::string equipamentoParaString(Equipamento e) {

    switch (e) {
        case Equipamento::ESPADA:
            return "Espada";
            
        case Equipamento::LANCA:
            return "Lança";
            
        case Equipamento::CAJADO:
            return "Cajado";
            
        case Equipamento::AMULETO_SAGRADO:
            return "Amuleto Sagrado";
            
        case Equipamento::ARCO:
            return "Arco";
            
        case Equipamento::FLECHAS_INCENDIARIAS:
            return "Flechas Incendiárias";
            
        default:
            return "Desconhecido";
    }
}

inline std::string habilidadeParaString(Habilidade h) {

    switch (h) {
        case Habilidade::GOLPE_PODEROSO:
            return "Golpe Poderoso";
    
        case Habilidade::DANO_SEVERO:
            return "Dano Severo";
    
        case Habilidade::BOLA_DE_FOGO:
            return "Bola de Fogo";
    
        case Habilidade::CURA:
            return "Cura";
    
        case Habilidade::TIRO_PRECISO:
            return "Tiro Preciso";
    
        case Habilidade::CHUVA_DE_FLECHAS:
            return "Chuva de Flechas";
    
        case Habilidade::RAIVA:
            return "Raiva";
    
        case Habilidade::INVESTIDA_MORTAL:
            return "Investida Mortal";
    
        case Habilidade::MORDIDA_FAMINTA:
            return "Mordida Faminta";
    
        case Habilidade::ACIDO_CORROSIVO:
            return "Ácido Corrosivo";
    
        case Habilidade::PISADA_ESMAGADORA:
            return "Pisada Esmagadora";
    
        case Habilidade::INFECCAO:
            return "Infecção";
    
        case Habilidade::ROUBO_DE_ALMA:
            return "Roubo de Alma";
    
        case Habilidade::ANIQUILACAO_CELESTIAL:
            return "Aniquilação Celestial";
    
        case::Habilidade::COLERA:
            return "Cólera";
    
        case::Habilidade::INVESTIDA_IMPLACAVEL:
            return "Investida Implacável";
    
        default:
            return "Desconhecido";
    }
}

inline std::string lootParaString(Loot l) {

    switch (l) {
        case Loot::CORACAO_DE_TROLL:
            return "Coração de Troll";

        case Loot::PELE_DE_TROLL:
            return "Pele de Troll";

        case Loot::PRESA_DE_GOBLIN:
            return "Presa de Goblin";

        case Loot::MOEDA_DE_OURO:
            return "Moeda de Ouro";

        case Loot::PEDRA_MAGICA:
            return "Pedra Mágica";

        case Loot::ARMA_LENDARIA:
            return "Arma Lendária";

        default:
            return "Desconhecido";
    }
}

