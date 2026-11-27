#ifndef MUSICAS_H
#define MUSICAS_H

#include <stddef.h>
#include <stdint.h>
#include "hardware_v7.h"

// ============================================================
// FREQUÊNCIAS DAS NOTAS MUSICAIS (Final da 3ª, 4ª e 5ª Oitavas em Hz)
// Calibradas para resposta limpa no Buzzer A (GPIO21 - BitDogLab V7)
// ============================================================
#ifndef NOTA_LA3
#define NOTA_LA3            220
#endif
#ifndef NOTA_SI3
#define NOTA_SI3            247
#endif
#ifndef NOTA_DO4
#define NOTA_DO4            262
#endif
#ifndef NOTA_DOS4
#define NOTA_DOS4           277 // Dó#4 / Réb4
#endif
#ifndef NOTA_RE4
#define NOTA_RE4            294
#endif
#ifndef NOTA_RES4
#define NOTA_RES4           311 // Ré#4 / Mib4
#endif
#ifndef NOTA_MI4
#define NOTA_MI4            330
#endif
#ifndef NOTA_FA4
#define NOTA_FA4            349
#endif
#ifndef NOTA_FAS4
#define NOTA_FAS4           370 // Fá#4 / Solb4
#endif
#ifndef NOTA_SOL4
#define NOTA_SOL4           392
#endif
#ifndef NOTA_SOLS4
#define NOTA_SOLS4          415 // Sol#4 / Láb4
#endif
#ifndef NOTA_LA4
#define NOTA_LA4            440
#endif
#ifndef NOTA_LAS4
#define NOTA_LAS4           466 // Lá#4 / Sib4
#endif
#ifndef NOTA_SI4
#define NOTA_SI4            494
#endif
#ifndef NOTA_DO5
#define NOTA_DO5            523
#endif
#ifndef NOTA_DOS5
#define NOTA_DOS5           554 // Dó#5 / Réb5
#endif
#ifndef NOTA_RE5
#define NOTA_RE5            587
#endif
#ifndef NOTA_RES5
#define NOTA_RES5           622 // Ré#5 / Mib5
#endif
#ifndef NOTA_MI5
#define NOTA_MI5            659
#endif
#ifndef NOTA_FA5
#define NOTA_FA5            698
#endif
#ifndef NOTA_FAS5
#define NOTA_FAS5           740
#endif
#ifndef NOTA_SOL5
#define NOTA_SOL5           784
#endif

// ============================================================
// ESTRUTURAS DE NOTA E DE FASE MUSICAL
// ============================================================
typedef struct {
    uint8_t corda;
    uint16_t freq;
    uint16_t tick_disparo;
    uint8_t duracao_ticks;
} NotaMusical;

typedef struct {
    const char *nome;
    const NotaMusical *partitura;
    size_t total_notas;
    uint32_t velocidade_tick_us;
} FaseMusical;

// ============================================================
// FASE 1: BRILHA BRILHA ESTRELINHA (Forma Completa A - B - A)
// Semínima = 4 ticks | Mínima = 8 ticks
// ============================================================
static const NotaMusical partitura_fase1[] = {
    // Parte A1: "Brilha, brilha, estrelinha / Quero ver você brilhar"
    {0, NOTA_DO4,    0, 3}, {0, NOTA_DO4,    4, 3},
    {2, NOTA_SOL4,   8, 3}, {2, NOTA_SOL4,  12, 3},
    {3, NOTA_LA4,   16, 3}, {3, NOTA_LA4,   20, 3},
    {2, NOTA_SOL4,  24, 6}, {2, NOTA_FA4,   32, 3},
    {2, NOTA_FA4,   36, 3}, {1, NOTA_MI4,   40, 3},
    {1, NOTA_MI4,   44, 3}, {1, NOTA_RE4,   48, 3},
    {1, NOTA_RE4,   52, 3}, {0, NOTA_DO4,   56, 6},

    // Parte B: "Lá no alto, lá no céu / Num desenho de cordel"
    {2, NOTA_SOL4,  64, 3}, {2, NOTA_SOL4,  68, 3},
    {2, NOTA_FA4,   72, 3}, {2, NOTA_FA4,   76, 3},
    {1, NOTA_MI4,   80, 3}, {1, NOTA_MI4,   84, 3},
    {1, NOTA_RE4,   88, 6}, {2, NOTA_SOL4,  96, 3},
    {2, NOTA_SOL4, 100, 3}, {2, NOTA_FA4,  104, 3},
    {2, NOTA_FA4,  108, 3}, {1, NOTA_MI4,  112, 3},
    {1, NOTA_MI4,  116, 3}, {1, NOTA_RE4,  120, 6},

    // Parte A2: "Brilha, brilha, estrelinha / Quero ver você brilhar"
    {0, NOTA_DO4,  128, 3}, {0, NOTA_DO4,  132, 3},
    {2, NOTA_SOL4, 136, 3}, {2, NOTA_SOL4, 140, 3},
    {3, NOTA_LA4,  144, 3}, {3, NOTA_LA4,  148, 3},
    {2, NOTA_SOL4, 152, 6}, {2, NOTA_FA4,  160, 3},
    {2, NOTA_FA4,  164, 3}, {1, NOTA_MI4,  168, 3},
    {1, NOTA_MI4,  172, 3}, {1, NOTA_RE4,  176, 3},
    {1, NOTA_RE4,  180, 3}, {0, NOTA_DO4,  184, 7}
};

// ============================================================
// FASE 2: BLITZKRIEG BOP (Ramones) - Versão Estendida
// Grade 4/4 (24 ticks/compasso): Colcheia = 3 | Semínima = 6 | Mínima = 12
// ============================================================
static const NotaMusical partitura_fase2[] = {
    // Compassos 1-2 (0..47): Grito "HEY! HO! LET'S GO!"
    {3, NOTA_MI5,     0,  5}, {2, NOTA_RE5,    12,  5},
    {3, NOTA_MI5,    24,  4}, {0, NOTA_LA4,    30, 10},

    // Compassos 3-4 (48..95): "They're form-ing in a straight line"
    {1, NOTA_DOS5,   48,  2}, {1, NOTA_DOS5,   51,  2},
    {1, NOTA_DOS5,   54,  5}, {1, NOTA_DOS5,   60,  5},
    {1, NOTA_DOS5,   66,  5}, {2, NOTA_RE5,    72, 10},
    {0, NOTA_SI4,    84, 10},

    // Compassos 5-6 (96..143): "They're go-ing through a tight wind"
    {1, NOTA_DOS5,   96,  2}, {1, NOTA_DOS5,   99,  2},
    {1, NOTA_DOS5,  102,  5}, {1, NOTA_DOS5,  108,  5},
    {1, NOTA_DOS5,  114,  5}, {2, NOTA_RE5,   120, 10},
    {0, NOTA_SI4,   132, 10},

    // Compassos 7-8 (144..191): "The kids are los-ing their minds"
    {1, NOTA_DOS5,  144,  5}, {1, NOTA_DOS5,  150,  5},
    {1, NOTA_DOS5,  156,  5}, {1, NOTA_DOS5,  162,  2},
    {1, NOTA_DOS5,  165,  2}, {2, NOTA_RE5,   168, 10},
    {0, NOTA_SI4,   180, 10},

    // Compasso 9 (192..215): "The Blitz-krieg Bop!"
    {0, NOTA_LA4,   192,  5}, {2, NOTA_RE5,   198,  5},
    {1, NOTA_DOS5,  204,  5}, {0, NOTA_LA4,   210,  5},

    // Compassos 10-11 (216..263): "They're pil-ing in the back seat"
    {1, NOTA_DOS5,  216,  2}, {1, NOTA_DOS5,  219,  2},
    {1, NOTA_DOS5,  222,  5}, {1, NOTA_DOS5,  228,  5},
    {1, NOTA_DOS5,  234,  5}, {2, NOTA_RE5,   240, 10},
    {0, NOTA_SI4,   252, 10},

    // Compassos 12-13 (264..311): "They're gen-er-at-ing steam heat"
    {1, NOTA_DOS5,  264,  2}, {1, NOTA_DOS5,  267,  2},
    {1, NOTA_DOS5,  270,  2}, {1, NOTA_DOS5,  273,  2},
    {1, NOTA_DOS5,  276,  5}, {1, NOTA_DOS5,  282,  5},
    {2, NOTA_RE5,   288, 10}, {0, NOTA_SI4,   300, 10},

    // Compassos 14-15 (312..359): Ponte "Hey, ho, let's go! Shoot 'em in the back now"
    {2, NOTA_RE5,   312,  5}, {2, NOTA_RE5,   318,  5},
    {2, NOTA_RE5,   324,  5}, {1, NOTA_DOS5,  330,  5},
    {0, NOTA_LA4,   336,  2}, {0, NOTA_LA4,   339,  2},
    {0, NOTA_LA4,   342,  2}, {0, NOTA_LA4,   345,  2},
    {2, NOTA_RE5,   348,  5}, {0, NOTA_SI4,   354,  5},

    // Compasso 16 (360..383): Final "The Blitz-krieg Bop!"
    {0, NOTA_LA4,   360,  5}, {2, NOTA_RE5,   366,  5},
    {3, NOTA_MI5,   372,  5}, {0, NOTA_LA4,   378, 12}
};

// ============================================================
// FASE 3: CHICLETEIRO EU, CHICLETEIRA ELA (Chiclete com Banana)
// Baseada no MIDI (chicleteiro.txt): Lá menor (E7 / Am / Dm) | ~142 BPM
// Grade 4/4 (24 ticks/compasso): Colcheia = 3 | Semínima = 6 | Mínima = 12
// ============================================================
static const NotaMusical partitura_fase3[] = {
    // Compassos 1-2 (0..47 - E7): Intro Guitarra Baiana
    {0, NOTA_RE4,     0,  2}, {1, NOTA_MI4,     3,  2},
    {1, NOTA_MI4,     6,  2}, {1, NOTA_MI4,     9,  2},
    {3, NOTA_MI5,    12,  2}, {2, NOTA_FA4,    15,  2},
    {1, NOTA_MI4,    18,  2}, {2, NOTA_SOLS4,  21,  2},
    {1, NOTA_MI4,    24,  2}, {1, NOTA_MI4,    27,  2},
    {1, NOTA_MI4,    30,  2}, {3, NOTA_MI5,    33,  2},
    {3, NOTA_FA5,    36,  5}, {3, NOTA_MI5,    42,  5},

    // Compassos 3-4 (48..95 - Am): Intro Guitarra Baiana
    {2, NOTA_DO5,    48,  2}, {2, NOTA_DO5,    51,  2},
    {1, NOTA_LA4,    54,  2}, {2, NOTA_DO5,    57,  2},
    {3, NOTA_MI5,    60,  5}, {2, NOTA_DO5,    66,  5},
    {1, NOTA_LA4,    72,  2}, {0, NOTA_MI4,    75,  2},
    {1, NOTA_LA4,    78,  2}, {0, NOTA_MI4,    81,  2},
    {0, NOTA_MI4,    84,  5}, {0, NOTA_RE4,    90,  2},
    {1, NOTA_MI4,    93,  2},

    // Compassos 5-6 (96..143 - Am -> Dm -> Am): Estrofe Parte 1
    {0, NOTA_LA4,    96,  2}, {1, NOTA_SI4,    99,  2},
    {2, NOTA_DO5,   102,  5}, {3, NOTA_FA5,   108,  5},
    {3, NOTA_SOL5,  114,  5}, {0, NOTA_LA4,   120,  2},
    {1, NOTA_SI4,   123,  2}, {2, NOTA_DO5,   126,  5},
    {3, NOTA_MI5,   132,  5}, {2, NOTA_DO5,   138,  5},

    // Compassos 7-8 (144..191 - Dm -> E7 -> Am): Estrofe Parte 2
    {2, NOTA_RE5,   144,  2}, {3, NOTA_MI5,   147,  2},
    {3, NOTA_FA5,   150,  5}, {3, NOTA_MI5,   156,  2},
    {2, NOTA_RE5,   159,  2}, {1, NOTA_DO5,   162,  5},
    {2, NOTA_RE5,   168,  2}, {2, NOTA_RE5,   171,  2},
    {1, NOTA_SI4,   174,  2}, {0, NOTA_SOLS4, 177,  2},
    {1, NOTA_SI4,   180,  5}, {0, NOTA_LA4,   186,  5},

    // Compassos 9-10 (192..239 - E7 -> Am): Refrão 1
    {2, NOTA_DO5,   192,  2}, {2, NOTA_DO5,   195,  2},
    {3, NOTA_MI5,   198,  2}, {3, NOTA_MI5,   201,  2},
    {2, NOTA_RE5,   204,  5}, {2, NOTA_RE5,   210,  5},
    {2, NOTA_DO5,   216,  2}, {2, NOTA_DO5,   219,  2},
    {1, NOTA_SI4,   222,  2}, {2, NOTA_DO5,   225,  2},
    {1, NOTA_SI4,   228,  5}, {0, NOTA_LA4,   234,  5},

    // Compassos 11-12 (240..287 - E7 -> Am): Refrão 2
    {2, NOTA_DO5,   240,  2}, {2, NOTA_DO5,   243,  2},
    {3, NOTA_MI5,   246,  2}, {3, NOTA_MI5,   249,  2},
    {2, NOTA_RE5,   252,  5}, {1, NOTA_SI4,   258,  5},
    {2, NOTA_DO5,   264,  2}, {2, NOTA_DO5,   267,  2},
    {1, NOTA_SI4,   270,  2}, {1, NOTA_SI4,   273,  2},
    {0, NOTA_LA4,   276,  5}, {0, NOTA_LA4,   282,  5},

    // Compassos 13-14 (288..335): Descida Axé / "Libera!"
    {3, NOTA_MI5,   288,  2}, {3, NOTA_MI5,   291,  2},
    {2, NOTA_RE5,   294,  2}, {1, NOTA_DO5,   297,  2},
    {0, NOTA_SI4,   300,  5}, {2, NOTA_RE5,   306,  2},
    {1, NOTA_DO5,   309,  2}, {0, NOTA_SI4,   312,  2},
    {3, NOTA_MI5,   315,  2}, {3, NOTA_MI5,   318,  5},
    {1, NOTA_SI4,   324,  5}, {0, NOTA_LA4,   330,  5},

    // Compassos 15-16 (336..383): Solo Final Guitarra Baiana + Fecho Am
    {0, NOTA_MI4,   336,  2}, {1, NOTA_FA4,   339,  2},
    {0, NOTA_MI4,   342,  2}, {2, NOTA_SOLS4, 345,  2},
    {3, NOTA_MI5,   348,  2}, {0, NOTA_MI4,   351,  2},
    {2, NOTA_SOLS4, 354,  5}, {2, NOTA_DO5,   360,  2},
    {3, NOTA_MI5,   363,  2}, {2, NOTA_DO5,   366,  2},
    {1, NOTA_LA4,   369,  2}, {3, NOTA_MI5,   372,  5},
    {1, NOTA_LA4,   378, 12}
};

// ============================================================
// FASE 4: DANCING WITH MYSELF (Billy Idol) - ATUALIZADA PELO MIDI
// Baseada em dancing_with_myself_2.txt: Mi Maior (E - A - B - A) | 176 BPM
// Intro Lead (E-D#-F#-E) + Verso + Refrão + Ponte (B-E) + Break (A-G-E) + Outro (F#5-E5)
// Grade 4/4 (24 ticks/compasso): Colcheia = 3 | Semínima = 6 | Mínima = 12
// ============================================================
static const NotaMusical partitura_fase4[] = {
    // Compassos 1-2 (0..47): Intro Guitarra Lead (ticks 1472..2735: E4 - E4 - E4 - D#4 - F#4 - F#4 - E4)
    {1, NOTA_MI4,     0,  5}, {1, NOTA_MI4,     6,  5},
    {1, NOTA_MI4,    12,  2}, {0, NOTA_RES4,   15,  5},
    {2, NOTA_FAS4,   24,  2}, {2, NOTA_FAS4,   27,  2},
    {1, NOTA_MI4,    30,  5}, {1, NOTA_MI4,    39,  2},
    {1, NOTA_MI4,    42,  5},

    // Compassos 3-4 (48..95): Entrada Banda / Riff Base (ticks 3281..9600: E -> A -> B -> A)
    {1, NOTA_MI4,    48,  2}, {1, NOTA_MI4,    51,  2},
    {2, NOTA_FAS4,   54,  2}, {1, NOTA_MI4,    57,  2},
    {1, NOTA_MI4,    60,  2}, {0, NOTA_RES4,   63,  2},
    {1, NOTA_MI4,    66,  5},
    {2, NOTA_LA4,    72,  2}, {2, NOTA_LA4,    75,  2},
    {3, NOTA_SI4,    78,  5}, {2, NOTA_SOLS4,  84,  2},
    {1, NOTA_FAS4,   87,  2}, {0, NOTA_MI4,    90,  5},

    // Compassos 5-6 (96..143): Verso "On the floors of To-ky-o / Down in Lon-don town to go"
    {0, NOTA_MI4,    96,  2}, {1, NOTA_SOLS4,  99,  2},
    {2, NOTA_SI4,   102,  5}, {2, NOTA_SI4,   108,  2},
    {1, NOTA_LA4,   111,  2}, {1, NOTA_SOLS4, 114,  5},
    {0, NOTA_MI4,   120,  2}, {1, NOTA_SOLS4, 123,  2},
    {2, NOTA_SI4,   126,  5}, {3, NOTA_DOS5,  132,  5},
    {2, NOTA_SI4,   138,  5},

    // Compassos 7-8 (144..191): Refrão "Oh, oh, danc-ing with my-self" + Lick Descendente
    {2, NOTA_SI4,   144,  5}, {1, NOTA_SOLS4, 150,  5},
    {2, NOTA_LA4,   156,  2}, {2, NOTA_LA4,   159,  2},
    {1, NOTA_SOLS4, 162,  2}, {0, NOTA_FAS4,  165,  2},
    {0, NOTA_MI4,   168,  8}, {3, NOTA_SI4,   180,  2},
    {2, NOTA_LA4,   183,  2}, {1, NOTA_SOLS4, 186,  2},
    {0, NOTA_FAS4,  189,  2},

    // Compassos 9-10 (192..239): Ponte B - E (ticks 39886..50600)
    {2, NOTA_SI4,   192,  2}, {2, NOTA_SI4,   195,  2},
    {0, NOTA_FAS4,  198,  2}, {2, NOTA_SI4,   201,  2},
    {3, NOTA_DOS5,  204,  5}, {2, NOTA_SI4,   210,  5},
    {0, NOTA_MI4,   216,  2}, {1, NOTA_SOLS4, 219,  2},
    {2, NOTA_SI4,   222,  2}, {3, NOTA_MI5,   225,  5},
    {3, NOTA_DOS5,  231,  2}, {2, NOTA_SI4,   234,  5},

    // Compassos 11-12 (240..287): Break Rock Riff A - G - E (ticks 73357..76500 & 80509..84000)
    {3, NOTA_LA4,   240,  2}, {3, NOTA_LA4,   243,  2},
    {2, NOTA_SOL4,  246,  2}, {0, NOTA_MI4,   249,  2},
    {3, NOTA_LA4,   252,  5}, {2, NOTA_SOL4,  258,  2},
    {0, NOTA_MI4,   261,  2},
    {3, NOTA_LA4,   264,  2}, {2, NOTA_SOL4,  267,  2},
    {0, NOTA_MI4,   270,  2}, {3, NOTA_LA4,   273,  2},
    {3, NOTA_LA4,   276,  5}, {0, NOTA_MI4,   282,  5},

    // Compassos 13-14 (288..335): Riff E - D - E + Refrão Final
    {1, NOTA_MI4,   288,  2}, {1, NOTA_MI4,   291,  2},
    {0, NOTA_RE4,   294,  2}, {1, NOTA_MI4,   297,  5},
    {3, NOTA_SI4,   303,  2}, {2, NOTA_SOLS4, 306,  5},
    {2, NOTA_LA4,   312,  2}, {2, NOTA_LA4,   315,  2},
    {1, NOTA_SOLS4, 318,  2}, {0, NOTA_FAS4,  321,  2},
    {0, NOTA_MI4,   324,  8},

    // Compassos 15-16 (336..383): Outro Lead Agudo F#5 -> E5 (ticks 97623..98921)
    {3, NOTA_FAS5,  336,  5}, {3, NOTA_FAS5,  342,  2},
    {3, NOTA_FAS5,  345,  2}, {3, NOTA_FAS5,  348,  5},
    {2, NOTA_MI5,   354,  5}, {2, NOTA_MI5,   360,  2},
    {2, NOTA_MI5,   363,  2}, {2, NOTA_MI5,   366,  5},
    {2, NOTA_MI5,   372,  5}, {0, NOTA_MI4,   378, 12}
};

// ============================================================
// FASE 5: AMERICAN IDIOT (Green Day) - ATUALIZADA PELO MIDI
// Baseada em american_idiot_2.txt: Láb Maior (Ab5 - Db5 - Gb5 - Eb5) | 186 BPM
// Riff Sincopado + Verso 1/2 (Eb-F-Eb-C / C-Db-C-Ab) + Refrão (Db-Ab-Eb-Ab) + Riff Final
// Grade 4/4 (24 ticks/compasso): Colcheia = 3 | Semínima = 6 | Mínima = 12
// ============================================================
static const NotaMusical partitura_fase5[] = {
    // Compassos 1-2 (0..47): Riff Principal Sincopado (ticks 1410..2622)
    {1, NOTA_SOLS4,   0,  2}, {1, NOTA_SOLS4,   3,  2},
    {1, NOTA_SOLS4,   6,  2}, {2, NOTA_DOS5,    9,  2},
    {1, NOTA_SOLS4,  12,  2}, {0, NOTA_FAS4,   15,  2},
    {0, NOTA_FAS4,   18,  2}, {2, NOTA_DOS5,   21,  2},
    {1, NOTA_SOLS4,  24,  2}, {1, NOTA_SOLS4,  27,  2},
    {0, NOTA_FAS4,   30,  2}, {3, NOTA_RES5,   33,  2},
    {1, NOTA_SOLS4,  36,  8},

    // Compassos 3-4 (48..95): Verso 1 "Don't wan-na be an A-mer-i-can id-i-ot" (ticks 4876..5766)
    {2, NOTA_RES5,   48,  5}, {2, NOTA_RES5,   54,  5},
    {3, NOTA_FA5,    60,  5}, {2, NOTA_RES5,   66,  5},
    {1, NOTA_DO5,    72,  8},
    {0, NOTA_SOLS4,  84,  2}, {2, NOTA_DOS5,   87,  2},
    {0, NOTA_SOLS4,  90,  5},

    // Compassos 5-6 (96..143): Verso 2 "Don't want a na-tion un-der the new me-di-a" (ticks 7161..8163)
    {1, NOTA_DO5,    96,  5}, {1, NOTA_DO5,   102,  5},
    {1, NOTA_DO5,   108,  5}, {2, NOTA_DOS5,  114,  5},
    {1, NOTA_DO5,   120,  2}, {1, NOTA_DO5,   123,  2},
    {0, NOTA_SOLS4, 126,  5}, {0, NOTA_SOLS4, 132,  5},
    {0, NOTA_SOLS4, 138,  5},

    // Compassos 7-8 (144..191): Riff Interlúdio Sincopado (ticks 8214..9191)
    {1, NOTA_SOLS4, 144,  2}, {1, NOTA_SOLS4, 147,  2},
    {1, NOTA_SOLS4, 150,  2}, {2, NOTA_DOS5,  153,  2},
    {1, NOTA_SOLS4, 156,  2}, {0, NOTA_FAS4,  159,  2},
    {0, NOTA_FAS4,  162,  2}, {2, NOTA_DOS5,  165,  2},
    {1, NOTA_SOLS4, 168,  2}, {1, NOTA_SOLS4, 171,  2},
    {0, NOTA_FAS4,  174,  2}, {3, NOTA_RES5,  177,  2},
    {1, NOTA_SOLS4, 180,  8},

    // Compassos 9-10 (192..239): Refrão Parte 1 (ticks 13862..16122: Db -> Ab)
    {2, NOTA_DOS5,  192,  2}, {3, NOTA_FA5,   195,  5},
    {2, NOTA_DOS5,  201,  2}, {3, NOTA_FA5,   204,  5},
    {2, NOTA_DOS5,  210,  5},
    {0, NOTA_SOLS4, 216,  2}, {3, NOTA_RES5,  219,  5},
    {0, NOTA_SOLS4, 225,  2}, {3, NOTA_RES5,  228,  5},
    {0, NOTA_SOLS4, 234,  5},

    // Compassos 11-12 (240..287): Refrão Parte 2 (ticks 16163..18443: Eb -> Ab)
    {3, NOTA_RES5,  240,  2}, {1, NOTA_LAS4,  243,  2},
    {1, NOTA_LAS4,  246,  5}, {2, NOTA_DOS5,  252,  5},
    {1, NOTA_LAS4,  258,  5},
    {3, NOTA_RES5,  264,  5}, {2, NOTA_DO5,   270,  5},
    {0, NOTA_SOLS4, 276,  5}, {0, NOTA_SOLS4, 282,  5},

    // Compassos 13-14 (288..335): Refrão Clímax (ticks 18443..21847: Db -> Ab -> Eb)
    {3, NOTA_FA5,   288,  2}, {2, NOTA_DOS5,  291,  2},
    {3, NOTA_FA5,   294,  5}, {2, NOTA_DOS5,  300,  5},
    {1, NOTA_DO5,   306,  5},
    {1, NOTA_LAS4,  312,  2}, {3, NOTA_RES5,  315,  2},
    {1, NOTA_LAS4,  318,  5}, {3, NOTA_RES5,  324,  5},
    {3, NOTA_RES5,  330,  5},

    // Compassos 15-16 (336..383): Riff Final Sincopado + Fecho Explosivo (ticks 74140..76251)
    {1, NOTA_SOLS4, 336,  2}, {1, NOTA_SOLS4, 339,  2},
    {1, NOTA_SOLS4, 342,  2}, {2, NOTA_DOS5,  345,  2},
    {1, NOTA_SOLS4, 348,  2}, {0, NOTA_FAS4,  351,  2},
    {0, NOTA_FAS4,  354,  2}, {2, NOTA_DOS5,  357,  2},
    {1, NOTA_SOLS4, 360,  2}, {0, NOTA_FAS4,  363,  2},
    {3, NOTA_RES5,  366,  2}, {0, NOTA_FAS4,  369,  2},
    {2, NOTA_DOS5,  372,  5}, {1, NOTA_SOLS4, 378, 12}
};

// ============================================================
// FASE 6: MINOR THREAT (Minor Threat) - Versão Estendida
// Verso 1 + Refrão 1 + Verso 2 + Refrão 2 (G5 - A5 - F5 - C5)
// Grade 4/4 (24 ticks/compasso): Colcheia = 3 | Semínima = 6 | Mínima = 12
// ============================================================
static const NotaMusical partitura_fase6[] = {
    // Compassos 1-2 (0..47): Intro / Verso 1 "I don't mind, it's all the same"
    {1, NOTA_SOL4,    0,  5}, {1, NOTA_SOL4,    6,  2},
    {1, NOTA_SOL4,    9,  2}, {2, NOTA_LA4,    12,  5},
    {2, NOTA_LA4,    18,  2}, {2, NOTA_LA4,    21,  2},
    {0, NOTA_FA4,    24,  5}, {0, NOTA_FA4,    30,  2},
    {0, NOTA_FA4,    33,  2}, {1, NOTA_SOL4,   36,  5},
    {1, NOTA_SOL4,   42,  2}, {1, NOTA_SOL4,   45,  2},

    // Compassos 3-4 (48..95): "Looks like I'm play-ing the game!"
    {1, NOTA_SOL4,   48,  5}, {1, NOTA_SOL4,   54,  2},
    {1, NOTA_SOL4,   57,  2}, {2, NOTA_LA4,    60,  5},
    {2, NOTA_LA4,    66,  2}, {2, NOTA_LA4,    69,  2},
    {0, NOTA_FA4,    72,  5}, {0, NOTA_FA4,    78,  2},
    {0, NOTA_FA4,    81,  2}, {1, NOTA_SOL4,   84, 10},

    // Compassos 5-6 (96..143): Refrão 1 "We're just... a MI-NOR THREAT!"
    {3, NOTA_DO5,    96,  5}, {2, NOTA_LA4,   102, 10},
    {2, NOTA_LA4,   114,  5}, {0, NOTA_FA4,   120,  5},
    {1, NOTA_SOL4,  126,  5}, {3, NOTA_DO5,   132, 10},

    // Compassos 7-8 (144..191): "We're just... a MI-NOR THREAT!"
    {3, NOTA_DO5,   144,  5}, {2, NOTA_LA4,   150, 10},
    {2, NOTA_LA4,   162,  5}, {0, NOTA_FA4,   168,  5},
    {1, NOTA_SOL4,  174,  5}, {1, NOTA_SOL4,  180, 10},

    // Compassos 9-10 (192..239): Verso 2 "Early man walked a-way / Modern man takes control"
    {1, NOTA_SOL4,  192,  5}, {1, NOTA_SOL4,  198,  2},
    {1, NOTA_SOL4,  201,  2}, {2, NOTA_LA4,   204,  5},
    {2, NOTA_LA4,   210,  2}, {2, NOTA_LA4,   213,  2},
    {0, NOTA_FA4,   216,  5}, {0, NOTA_FA4,   222,  2},
    {0, NOTA_FA4,   225,  2}, {1, NOTA_SOL4,  228, 10},

    // Compassos 11-12 (240..287): Ponte "And it's not a warn-ing, it's a prom-ise!"
    {2, NOTA_LA4,   240,  5}, {2, NOTA_LA4,   246,  5},
    {3, NOTA_DO5,   252,  5}, {2, NOTA_LA4,   258,  5},
    {0, NOTA_FA4,   264,  5}, {0, NOTA_FA4,   270,  5},
    {1, NOTA_SOL4,  276, 10},

    // Compassos 13-14 (288..335): Refrão Final "We're just... a MI-NOR THREAT!"
    {3, NOTA_DO5,   288,  5}, {2, NOTA_LA4,   294, 10},
    {2, NOTA_LA4,   306,  5}, {0, NOTA_FA4,   312,  5},
    {1, NOTA_SOL4,  318,  5}, {3, NOTA_DO5,   324, 12}
};

// ============================================================
// FASE 7: SK8ER BOI (Avril Lavigne)
// Baseada no MIDI (sk8er_boi.txt): 150 BPM exatos
// Intro/Verso em Ré Maior (D-A-Bm-Bb-A) -> Refrão em Fá Maior (F-C-Bb-A)
// Grade 4/4 (24 ticks/compasso): Colcheia = 3 | Semínima = 6 | Mínima = 12
// ============================================================
static const NotaMusical partitura_fase7[] = {
    // Compassos 1-2 (0..47): Intro Riff Power Chords
    {0, NOTA_RE4,     0,  2}, {0, NOTA_RE4,     3,  2},
    {0, NOTA_RE4,     6,  2}, {0, NOTA_RE4,     9,  2},
    {2, NOTA_LA4,    12,  2}, {2, NOTA_LA4,    15,  2},
    {2, NOTA_LA4,    18,  2}, {2, NOTA_LA4,    21,  2},
    {3, NOTA_SI4,    24,  2}, {3, NOTA_SI4,    27,  2},
    {3, NOTA_SI4,    30,  2}, {3, NOTA_SI4,    33,  2},
    {2, NOTA_LAS4,   36,  2}, {2, NOTA_LAS4,   39,  2},
    {1, NOTA_LA4,    42,  2}, {1, NOTA_LA4,    45,  2},

    // Compassos 3-4 (48..95): Verso 1
    {2, NOTA_FAS4,   48,  5}, {2, NOTA_FAS4,   54,  2},
    {1, NOTA_MI4,    57,  5}, {1, NOTA_MI4,    63,  2},
    {1, NOTA_MI4,    66,  5}, {0, NOTA_RE4,    72,  2},
    {0, NOTA_RE4,    75,  2}, {0, NOTA_RE4,    78,  2},
    {0, NOTA_RE4,    81,  2}, {3, NOTA_SOL4,   84,  2},
    {3, NOTA_SOL4,   87,  2}, {2, NOTA_FAS4,   90,  2},
    {0, NOTA_RE4,    93,  2},

    // Compassos 5-6 (96..143): Verso 2
    {2, NOTA_FAS4,   96,  5}, {2, NOTA_FAS4,  102,  2},
    {1, NOTA_MI4,   105,  5}, {1, NOTA_MI4,   111,  2},
    {1, NOTA_RE4,   114,  5}, {1, NOTA_RE4,   120,  2},
    {1, NOTA_RE4,   123,  2}, {1, NOTA_RE4,   126,  2},
    {0, NOTA_DO4,   129,  2}, {0, NOTA_SI3,   132,  5},
    {0, NOTA_LA3,   138,  5},

    // Compassos 7-8 (144..191 - Modulação F-C-Bb-A): Refrão 1
    {0, NOTA_FA4,   144,  2}, {0, NOTA_FA4,   147,  2},
    {2, NOTA_LA4,   150,  2}, {2, NOTA_LA4,   153,  2},
    {3, NOTA_LAS4,  156,  5}, {1, NOTA_SOL4,  162,  5},
    {1, NOTA_SOL4,  168,  2}, {1, NOTA_SOL4,  171,  2},
    {3, NOTA_LAS4,  174,  2}, {2, NOTA_LA4,   177,  2},
    {0, NOTA_FA4,   180,  5}, {0, NOTA_MI4,   186,  5},

    // Compassos 9-10 (192..239): Refrão 2
    {0, NOTA_FA4,   192,  2}, {2, NOTA_LA4,   195,  2},
    {2, NOTA_LA4,   198,  2}, {3, NOTA_LAS4,  201,  2},
    {3, NOTA_DO5,   204,  5}, {2, NOTA_LA4,   210,  5},
    {1, NOTA_SOL4,  216,  2}, {1, NOTA_SOL4,  219,  2},
    {0, NOTA_MI4,   222,  5}, {1, NOTA_FA4,   228, 10},

    // Compassos 11-12 (240..287): Ponte F - C - Bb - Db5
    {0, NOTA_FA4,   240,  2}, {1, NOTA_SOL4,  243,  2},
    {1, NOTA_SOL4,  246,  5}, {3, NOTA_DO5,   252,  2},
    {1, NOTA_SOL4,  255,  2}, {1, NOTA_SOL4,  258,  5},
    {2, NOTA_LAS4,  264,  2}, {1, NOTA_SOL4,  267,  2},
    {1, NOTA_SOL4,  270,  5}, {3, NOTA_DOS5,  276,  5},
    {3, NOTA_DOS5,  282,  5},

    // Compassos 13-14 (288..335): Solo Dm -> F -> C
    {0, NOTA_RE4,   288,  2}, {1, NOTA_MI4,   291,  2},
    {1, NOTA_FA4,   294,  2}, {3, NOTA_LA4,   297,  2},
    {1, NOTA_MI4,   300,  5}, {0, NOTA_RE4,   306,  5},
    {2, NOTA_SOL4,  312,  2}, {1, NOTA_FA4,   315,  2},
    {3, NOTA_LA4,   318,  2}, {2, NOTA_SOL4,  321,  2},
    {1, NOTA_FA4,   324,  5}, {2, NOTA_SOL4,  330,  5},

    // Compassos 15-16 (336..383): Refrão Final + Fecho
    {2, NOTA_LA4,   336,  2}, {2, NOTA_LA4,   339,  2},
    {3, NOTA_DO5,   342,  2}, {3, NOTA_LAS4,  345,  2},
    {2, NOTA_LA4,   348,  5}, {1, NOTA_SOL4,  354,  5},
    {0, NOTA_FA4,   360,  2}, {1, NOTA_SOL4,  363,  2},
    {0, NOTA_MI4,   366,  5}, {3, NOTA_LAS4,  372,  5},
    {1, NOTA_FA4,   378, 12}
};

// ============================================================================
// FASE 8: ANARCHY IN THE U.K. (Sex Pistols) - ~134 BPM (75000 us/tick)
//
// ============================================================================
static const NotaMusical partitura_anarchy_uk[] = {
    // --- Compasso 1-2: Intro cavalgada em G ---
    {2, 392,   0, 2}, {2, 392,   3, 2}, {2, 392,   6, 2}, {2, 392,   9, 2},
    {2, 392,  12, 2}, {2, 392,  15, 2}, {2, 392,  18, 2}, {2, 392,  21, 2},
    {2, 392,  24, 5}, {2, 392,  30, 2}, {2, 392,  33, 2}, {3, 587,  36, 5}, {2, 392,  42, 5},

    // --- Compasso 3-4: Descida F -> E -> D -> C ---
    {2, 349,  48, 5}, {2, 349,  54, 2}, {2, 349,  57, 2}, {1, 330,  60, 5}, {1, 294,  66, 5},
    {0, 262,  72, 5}, {0, 262,  78, 2}, {0, 262,  81, 2}, {0, 262,  84, 5}, {0, 262,  90, 5},

    // --- Compasso 5-8: Verso (C - F - E - C) ---
    {0, 262,  96, 5}, {0, 262, 102, 5}, {2, 349, 108, 5}, {1, 330, 114, 5},
    {0, 262, 120, 5}, {0, 262, 126, 2}, {1, 330, 129, 2}, {3, 523, 132, 5}, {1, 330, 138, 5},
    {0, 262, 144, 5}, {0, 262, 150, 5}, {2, 349, 156, 5}, {1, 330, 162, 5},
    {0, 262, 168, 5}, {0, 262, 174, 2}, {0, 262, 177, 2}, {2, 392, 180, 5}, {2, 349, 186, 5},

    // --- Compasso 9-12: Refrao (G - F - E - D - C) ---
    {2, 392, 192, 5}, {2, 392, 198, 2}, {2, 392, 201, 2}, {3, 587, 204, 5}, {2, 392, 210, 5},
    {2, 349, 216, 5}, {2, 349, 222, 2}, {2, 349, 225, 2}, {1, 330, 228, 5}, {1, 294, 234, 5},
    {0, 262, 240, 5}, {3, 523, 246, 5}, {2, 392, 252, 5}, {1, 330, 258, 5},
    {0, 262, 264, 5}, {2, 349, 270, 5}, {1, 330, 276, 5}, {0, 262, 282, 5},

    // --- Compasso 13-16: Ponte cromatica (D - D# - E - D# - D - F - G) ---
    {0, 294, 288, 5}, {0, 294, 294, 2}, {0, 294, 297, 2}, {1, 311, 300, 5}, {2, 330, 306, 5},
    {2, 330, 312, 5}, {1, 311, 318, 5}, {0, 294, 324, 5}, {1, 311, 330, 5},
    {2, 330, 336, 5}, {1, 311, 342, 5}, {0, 294, 348, 5}, {2, 349, 354, 5},
    {3, 392, 360, 2}, {3, 392, 363, 2}, {3, 392, 366, 2}, {3, 392, 369, 2}, {3, 392, 372, 5}, {3, 392, 378, 5},

    // --- Compasso 17-20: Refrao Final e encerramento em C5 ---
    {2, 392, 384, 5}, {3, 587, 390, 5}, {2, 349, 396, 5}, {1, 330, 402, 5},
    {1, 294, 408, 5}, {0, 262, 414, 5}, {2, 349, 420, 5}, {1, 330, 426, 5},
    {0, 262, 432, 5}, {0, 262, 438, 2}, {0, 262, 441, 2}, {2, 392, 444, 5}, {3, 523, 450, 5},
    {3, 523, 456, 5}, {3, 523, 462, 5}, {3, 523, 468, 12}
};

// ============================================================
// FASE 9: BACK IN BLACK (AC/DC) - Riff Clássico + Verso + Refrão
// Tom Original: Mi menor / Lá Maior / Ré Maior (E5 - D5 - A5)
// Grade 4/4 (24 ticks/compasso): Colcheia = 3 | Semínima = 6 | Mínima = 12
// ============================================================
static const NotaMusical partitura_fase9[] = {
    // Compasso 1 (0..23): Riff Principal (E5 ... D5-D5-D5 ... A5-A5-A5)
    {0, NOTA_MI4,     0,  5},
    {2, NOTA_RE5,     6,  2}, {2, NOTA_RE5,     9,  2}, {2, NOTA_RE5,    12,  2},
    {1, NOTA_LA4,    15,  2}, {1, NOTA_LA4,    18,  2}, {1, NOTA_LA4,    21,  2},

    // Compasso 2 (24..47): Lick 1 pentatônico (G5 - E5 - D5 - B4 - A4 - G4 - E4)
    {3, NOTA_SOL5,   24,  2}, {3, NOTA_MI5,    27,  2},
    {2, NOTA_RE5,    30,  2}, {1, NOTA_SI4,    33,  2},
    {1, NOTA_LA4,    36,  2}, {0, NOTA_SOL4,   39,  2},
    {0, NOTA_MI4,    42,  5},

    // Compasso 3 (48..71): Riff Principal (E5 ... D5-D5-D5 ... A5-A5-A5)
    {0, NOTA_MI4,    48,  5},
    {2, NOTA_RE5,    54,  2}, {2, NOTA_RE5,    57,  2}, {2, NOTA_RE5,    60,  2},
    {1, NOTA_LA4,    63,  2}, {1, NOTA_LA4,    66,  2}, {1, NOTA_LA4,    69,  2},

    // Compasso 4 (72..95): Lick 2 cromático (A4 - G#4 - A4 - A#4 - B4)
    {1, NOTA_LA4,    72,  2}, {0, NOTA_SOLS4,  75,  2},
    {1, NOTA_LA4,    78,  2}, {1, NOTA_LAS4,   81,  2},
    {2, NOTA_SI4,    84,  5}, {2, NOTA_SI4,    90,  5},

    // Compassos 5-6 (96..143): Verso "Back in black, I hit the sack!"
    {2, NOTA_MI5,    96,  2}, {2, NOTA_MI5,    99,  2},
    {2, NOTA_MI5,   102,  5}, {2, NOTA_RE5,   108,  2},
    {2, NOTA_RE5,   111,  2}, {2, NOTA_RE5,   114,  5},
    {1, NOTA_DOS5,  120,  2}, {1, NOTA_DOS5,  123,  2},
    {1, NOTA_DOS5,  126,  5}, {1, NOTA_SI4,   132, 10},

    // Compassos 7-8 (144..191): "I've been too long, I'm glad to be back!"
    {2, NOTA_MI5,   144,  2}, {2, NOTA_MI5,   147,  2},
    {2, NOTA_MI5,   150,  5}, {2, NOTA_RE5,   156,  2},
    {2, NOTA_RE5,   159,  2}, {2, NOTA_RE5,   162,  5},
    {1, NOTA_LA4,   168,  5}, {2, NOTA_SI4,   174,  5},
    {0, NOTA_MI4,   180, 10},

    // Compassos 9-10 (192..239): Refrão "'Cause I'm BACK! Yes I'm BACK!"
    {1, NOTA_LA4,   192,  2}, {2, NOTA_SI4,   195,  2},
    {3, NOTA_DOS5,  198,  8}, {1, NOTA_SI4,   207,  2},
    {2, NOTA_DOS5,  210,  2}, {3, NOTA_RE5,   213,  8},
    {1, NOTA_LA4,   222,  2}, {2, NOTA_SI4,   225,  2},
    {3, NOTA_DOS5,  228, 10},

    // Compassos 11-12 (240..287): "Well I'm BACK, yes I'm BACK IN BLACK!"
    {2, NOTA_SI4,   240,  5}, {1, NOTA_SOL4,  246,  5},
    {2, NOTA_RE5,   252,  5}, {1, NOTA_LA4,   258,  5},
    {0, NOTA_MI4,   264,  5}, {2, NOTA_RE5,   270,  2},
    {2, NOTA_RE5,   273,  2}, {1, NOTA_LA4,   276, 12}
};

// ============================================================
// FASE 10: SMELLS LIKE TEEN SPIRIT (Nirvana) - Versão Estendida
// Tom Original: Fá menor (F5 - Bb5 - Ab5 - Db5)
// Grade 4/4 (24 ticks/compasso): Colcheia = 3 | Semínima = 6 | Mínima = 12
// ============================================================
static const NotaMusical partitura_fase10[] = {
    // Compassos 1-2 (0..47): Riff Principal (F5 - Bb5 - Ab5 - Db5)
    {0, NOTA_FA4,     0,  3}, {0, NOTA_FA4,     4,  1}, {0, NOTA_FA4,     6,  2},
    {2, NOTA_LAS4,   12,  2}, {2, NOTA_LAS4,   15,  2}, {2, NOTA_LAS4,   18,  2},
    {1, NOTA_SOLS4,  24,  3}, {1, NOTA_SOLS4,  28,  1}, {1, NOTA_SOLS4,  30,  2},
    {3, NOTA_DOS5,   36,  2}, {3, NOTA_DOS5,   39,  2}, {3, NOTA_DOS5,   42,  2},

    // Compassos 3-4 (48..95): Repetição do Riff Principal
    {0, NOTA_FA4,    48,  3}, {0, NOTA_FA4,    52,  1}, {0, NOTA_FA4,    54,  2},
    {2, NOTA_LAS4,   60,  2}, {2, NOTA_LAS4,   63,  2}, {2, NOTA_LAS4,   66,  2},
    {1, NOTA_SOLS4,  72,  3}, {1, NOTA_SOLS4,  76,  1}, {1, NOTA_SOLS4,  78,  2},
    {3, NOTA_DOS5,   84,  2}, {3, NOTA_DOS5,   87,  2}, {3, NOTA_DOS5,   90,  2},

    // Compassos 5-6 (96..143): Verso "Load up on guns, bring your friends / It's fun to lose and to pretend"
    {3, NOTA_DO5,    96,  5}, {2, NOTA_LAS4,  102,  2}, {1, NOTA_SOLS4, 105,  2},
    {0, NOTA_FA4,   108, 10},
    {3, NOTA_DO5,   120,  5}, {2, NOTA_LAS4,  126,  2}, {1, NOTA_SOLS4, 129,  2},
    {0, NOTA_FA4,   132, 10},

    // Compassos 7-8 (144..191): Pré-Refrão "Hel-lo, hel-lo, hel-lo, how low?"
    {3, NOTA_DO5,   144,  2}, {2, NOTA_LAS4,  147,  2},
    {3, NOTA_DO5,   150,  2}, {2, NOTA_LAS4,  153,  2},
    {3, NOTA_DO5,   156,  2}, {2, NOTA_LAS4,  159,  2},
    {3, NOTA_DO5,   162,  5}, {1, NOTA_SOLS4, 168,  8},
    {3, NOTA_DO5,   177,  2}, {2, NOTA_LAS4,  180,  2},
    {3, NOTA_DO5,   183,  2}, {1, NOTA_SOLS4, 186,  5},

    // Compassos 9-10 (192..239): Refrão "With the lights out, it's less dan-ger-ous!"
    {3, NOTA_FA5,   192,  2}, {3, NOTA_FA5,   195,  2},
    {3, NOTA_FA5,   198,  5}, {2, NOTA_RES5,  204,  5},
    {1, NOTA_DOS5,  210,  2}, {1, NOTA_DO5,   213,  2},
    {0, NOTA_LAS4,  216,  5}, {0, NOTA_SOLS4, 222,  5},
    {0, NOTA_FA4,   228, 10},

    // Compassos 11-12 (240..287): "Here we are now, en-ter-tain us!" + Solo Final
    {3, NOTA_FA5,   240,  2}, {3, NOTA_FA5,   243,  2},
    {3, NOTA_FA5,   246,  5}, {2, NOTA_RES5,  252,  5},
    {1, NOTA_DOS5,  258,  2}, {1, NOTA_DO5,   261,  2},
    {0, NOTA_LAS4,  264,  5}, {1, NOTA_SOLS4, 270,  5},
    {0, NOTA_FA4,   276, 12}
};

// ============================================================================
// FASE 11: LONDON CALLING (The Clash) - ~133 BPM (75000 us/tick)
//
// ============================================================================
static const NotaMusical partitura_london_calling[] = {
    // --- Compasso 1-4: Riff principal (B3 -> Em -> C) ---
    {0, 247,   0, 2}, {1, 330,   3, 5}, {1, 330,   9, 5}, {1, 330,  15, 2}, {2, 392,  18, 5},
    {1, 330,  24, 5}, {0, 262,  30, 5}, {0, 262,  36, 5}, {0, 247,  42, 5},
    {1, 330,  48, 5}, {1, 330,  54, 5}, {1, 330,  60, 2}, {2, 392,  63, 2}, {1, 330,  66, 5},
    {0, 262,  72, 5}, {0, 262,  78, 5}, {2, 392,  84, 5}, {0, 247,  90, 5},

    // --- Compasso 5-8: Refrao (Em -> F -> G) ---
    {1, 330,  96, 5}, {3, 494, 102, 5}, {1, 330, 108, 5}, {3, 494, 114, 5},
    {2, 349, 120, 5}, {3, 523, 126, 5}, {2, 349, 132, 5}, {3, 523, 138, 5},
    {2, 392, 144, 5}, {3, 494, 150, 5}, {2, 392, 156, 5}, {3, 494, 162, 5},
    {2, 392, 168, 5}, {3, 494, 174, 2}, {2, 392, 177, 2}, {1, 330, 180, 5}, {0, 247, 186, 5},

    // --- Compasso 9-12: Ponte (E - F# - G - D) + Descida (D - C# - C - B) ---
    {1, 330, 192, 5}, {1, 330, 198, 5}, {2, 370, 204, 5}, {3, 392, 210, 5},
    {3, 494, 216, 5}, {3, 392, 222, 5}, {1, 294, 228, 5}, {1, 330, 234, 5},
    {2, 370, 240, 5}, {3, 392, 246, 5}, {1, 294, 252, 5}, {1, 330, 258, 5},
    {3, 294, 264, 5}, {2, 277, 270, 5}, {1, 262, 276, 5}, {0, 247, 282, 5},

    // --- Compasso 13-16: Solo agudo (E5 - G5 - F#5 - E5) ---
    {2, 659, 288, 5}, {3, 784, 294, 5}, {3, 740, 300, 5}, {2, 659, 306, 5},
    {2, 659, 312, 5}, {1, 392, 318, 5}, {2, 659, 324, 5}, {3, 784, 330, 5},
    {3, 740, 336, 5}, {2, 659, 342, 5}, {1, 494, 348, 5}, {2, 659, 354, 5},
    {3, 784, 360, 5}, {2, 659, 366, 5}, {1, 330, 372, 5}, {0, 247, 378, 5},

    // --- Compasso 17-20: Riff final e encerramento em Codigo Morse ---
    {1, 330, 384, 5}, {1, 330, 390, 5}, {0, 262, 396, 5}, {0, 247, 402, 5},
    {1, 330, 408, 5}, {2, 349, 414, 5}, {2, 392, 420, 5}, {3, 494, 426, 5},
    {1, 330, 432, 2}, {1, 330, 435, 2}, {1, 330, 438, 2}, {1, 330, 444, 5}, {1, 330, 450, 2},
    {1, 330, 456, 5}, {3, 740, 462, 5}, {1, 330, 468, 12}
};

// ============================================================
// FASE 12: I WANNA BE YOURS (Arctic Monkeys) - Versão Estendida
// Tom Original: Dó menor (Cm - Fm - Gm)
// Grade 4/4 (24 ticks/compasso): Colcheia = 3 | Semínima = 6 | Mínima = 12
// ============================================================
static const NotaMusical partitura_fase12[] = {
    // Compassos 1-2 (0..47): Intro Riff de Guitarra Slide (Cm -> Fm)
    {0, NOTA_SOL4,    0,  5}, {1, NOTA_DO5,     6,  5},
    {2, NOTA_RE5,    12,  5}, {3, NOTA_RES5,   18,  5},
    {2, NOTA_RE5,    24,  5}, {1, NOTA_DO5,    30,  5},
    {0, NOTA_SOLS4,  36, 10},

    // Compassos 3-4 (48..95): "I wan-na be your vac-uum clean-er / Breath-ing in your dust"
    {1, NOTA_DO5,    48,  2}, {1, NOTA_DO5,    51,  2},
    {1, NOTA_DO5,    54,  2}, {2, NOTA_RE5,    57,  2},
    {3, NOTA_RES5,   60,  2}, {2, NOTA_RE5,    63,  2},
    {1, NOTA_DO5,    66,  2}, {0, NOTA_SOL4,   69,  2},
    {0, NOTA_SOLS4,  72,  2}, {0, NOTA_SOLS4,  75,  2},
    {0, NOTA_SOL4,   78,  2}, {0, NOTA_FA4,    81,  2},
    {0, NOTA_SOL4,   84, 10},

    // Compassos 5-6 (96..143): "I wan-na be your Ford Cor-ti-na / I will nev-er rust"
    {1, NOTA_DO5,    96,  2}, {1, NOTA_DO5,    99,  2},
    {1, NOTA_DO5,   102,  2}, {2, NOTA_RE5,   105,  2},
    {3, NOTA_RES5,  108,  2}, {2, NOTA_RE5,   111,  2},
    {1, NOTA_DO5,   114,  2}, {0, NOTA_SOL4,  117,  2},
    {0, NOTA_SOLS4, 120,  2}, {0, NOTA_SOLS4, 123,  2},
    {0, NOTA_SOL4,  126,  2}, {0, NOTA_FA4,   129,  2},
    {1, NOTA_DO5,   132, 10},

    // Compassos 7-8 (144..191): Refrão "Se-crets I have held in my heart / Are hard-er to hide than I thought"
    {3, NOTA_RES5,  144,  5}, {2, NOTA_RE5,   150,  2}, {1, NOTA_DO5,   153,  2},
    {2, NOTA_RE5,   156,  2}, {1, NOTA_DO5,   159,  2}, {0, NOTA_LAS4,  162,  2},
    {0, NOTA_SOLS4, 165,  2},
    {3, NOTA_RES5,  168,  5}, {2, NOTA_RE5,   174,  2}, {1, NOTA_DO5,   177,  2},
    {2, NOTA_RE5,   180,  2}, {1, NOTA_DO5,   183,  2}, {0, NOTA_LAS4,  186,  2},
    {0, NOTA_SOL4,  189,  2},

    // Compassos 9-10 (192..239): "May-be I just wan-na be yours / I wan-na be yours!"
    {1, NOTA_DO5,   192,  2}, {1, NOTA_DO5,   195,  2},
    {2, NOTA_RE5,   198,  2}, {3, NOTA_RES5,  201,  2},
    {2, NOTA_RE5,   204,  2}, {1, NOTA_DO5,   207,  2},
    {0, NOTA_LAS4,  210,  5}, {0, NOTA_SOLS4, 216,  5},
    {1, NOTA_DO5,   222,  2}, {2, NOTA_RE5,   225,  2},
    {3, NOTA_RES5,  228,  5}, {2, NOTA_RE5,   234,  5},

    // Compassos 11-12 (240..287): Outro "Wan-na be yours... wan-na be yours!"
    {1, NOTA_DO5,   240,  8}, {0, NOTA_SOL4,  249,  2},
    {1, NOTA_DO5,   252,  2}, {2, NOTA_RE5,   255,  2},
    {3, NOTA_RES5,  258,  5}, {2, NOTA_RE5,   264,  5},
    {1, NOTA_DO5,   270,  5}, {0, NOTA_RES4,  276, 12}
};

// ============================================================
// FASE 13: SÓ OS LOUCOS SABEM (Charlie Brown Jr.)
// Baseada no MIDI (so_os_loucos.txt): Sol Maior (G - C/G - Em7 - Cadd9 - D/F#) | ~96 BPM
// Grade 4/4 (24 ticks/compasso): Colcheia = 3 | Semínima = 6 | Mínima = 12
// ============================================================
static const NotaMusical partitura_fase13[] = {
    // Compassos 1-2 (0..47): Intro Arpejo Clássico G -> C/G
    {1, NOTA_SOL4,    0,  2}, {2, NOTA_SI4,     3,  2},
    {1, NOTA_SOL4,    6,  5}, {0, NOTA_RE4,    12,  2},
    {2, NOTA_LA4,    15,  5}, {1, NOTA_SOL4,   21,  2},
    {3, NOTA_DO5,    24,  5}, {3, NOTA_DO5,    30,  5},
    {1, NOTA_SOL4,   36,  2}, {2, NOTA_LA4,    39,  2},
    {1, NOTA_SOL4,   42,  5},

    // Compassos 3-4 (48..95): Intro Arpejo Em7 -> Cadd9
    {0, NOTA_MI4,    48,  2}, {1, NOTA_SOL4,   51,  2},
    {3, NOTA_RE5,    54,  5}, {1, NOTA_SOL4,   60,  2},
    {0, NOTA_MI4,    63,  2}, {3, NOTA_RE5,    66,  5},
    {0, NOTA_DO4,    72,  2}, {1, NOTA_SOL4,   75,  2},
    {3, NOTA_RE5,    78,  5}, {1, NOTA_SOL4,   84,  2},
    {3, NOTA_RE5,    87,  2}, {1, NOTA_SOL4,   90,  5},

    // Compassos 5-6 (96..143): Verso 1
    {1, NOTA_SOL4,   96,  2}, {0, NOTA_MI4,    99,  2},
    {1, NOTA_SOL4,  102,  5}, {0, NOTA_RE4,   108,  5},
    {1, NOTA_SOL4,  114,  5}, {3, NOTA_SI4,   120,  2},
    {2, NOTA_LA4,   123,  2}, {1, NOTA_SOL4,  126,  2},
    {3, NOTA_SI4,   129,  2}, {2, NOTA_LA4,   132,  2},
    {3, NOTA_SI4,   135,  2}, {2, NOTA_LA4,   138,  5},

    // Compassos 7-8 (144..191): Verso 2
    {1, NOTA_LA4,   144,  2}, {2, NOTA_SI4,   147,  2},
    {1, NOTA_LA4,   150,  5}, {1, NOTA_LA4,   156,  2},
    {1, NOTA_LA4,   159,  2}, {2, NOTA_SI4,   162,  5},
    {2, NOTA_SI4,   168,  2}, {3, NOTA_DO5,   171,  2},
    {3, NOTA_DO5,   174,  5}, {0, NOTA_SOL4,  180,  5},
    {0, NOTA_SOL4,  186,  5},

    // Compassos 9-10 (192..239): Verso 3
    {2, NOTA_SI4,   192,  2}, {1, NOTA_LA4,   195,  2},
    {1, NOTA_LA4,   198,  5}, {1, NOTA_LA4,   204,  2},
    {2, NOTA_SI4,   207,  2}, {0, NOTA_SOL4,  210,  5},
    {1, NOTA_LA4,   216,  2}, {3, NOTA_DO5,   219,  2},
    {0, NOTA_SOL4,  222,  5}, {0, NOTA_MI4,   228,  2},
    {1, NOTA_LA4,   231,  2}, {0, NOTA_SOL4,  234,  5},

    // Compassos 11-12 (240..287 - G - D/F# - Em - C): Refrão 1
    {2, NOTA_SOL4,  240,  2}, {1, NOTA_FAS4,  243,  2},
    {2, NOTA_SOL4,  246,  2}, {1, NOTA_FAS4,  249,  2},
    {2, NOTA_SOL4,  252,  5}, {1, NOTA_FAS4,  258,  5},
    {3, NOTA_SI4,   264,  2}, {1, NOTA_FAS4,  267,  2},
    {2, NOTA_SOL4,  270,  2}, {0, NOTA_MI4,   273,  2},
    {2, NOTA_LA4,   276,  2}, {3, NOTA_SI4,   279,  2},
    {3, NOTA_SI4,   282,  5},

    // Compassos 13-14 (288..335): Refrão 2
    {2, NOTA_SOL4,  288,  2}, {1, NOTA_FAS4,  291,  2},
    {2, NOTA_SOL4,  294,  2}, {1, NOTA_FAS4,  297,  2},
    {2, NOTA_SOL4,  300,  5}, {0, NOTA_RE4,   306,  5},
    {3, NOTA_SI4,   312,  2}, {0, NOTA_MI4,   315,  2},
    {1, NOTA_FAS4,  318,  2}, {2, NOTA_SOL4,  321,  2},
    {2, NOTA_LA4,   324,  2}, {3, NOTA_SI4,   327,  2},
    {3, NOTA_SI4,   330,  2}, {2, NOTA_LA4,   333,  2},

    // Compassos 15-16 (336..383): Outro + Acorde Final em Sol Maior
    {1, NOTA_SOL4,  336,  2}, {2, NOTA_SI4,   339,  2},
    {1, NOTA_SOL4,  342,  5}, {2, NOTA_LA4,   348,  5},
    {3, NOTA_DO5,   354,  5}, {1, NOTA_SOL4,  360,  2},
    {0, NOTA_MI4,   363,  2}, {0, NOTA_RE4,   366,  2},
    {1, NOTA_SOL4,  369,  2}, {2, NOTA_SI4,   372,  5},
    {1, NOTA_SOL4,  378, 12}
};

// ============================================================
// FASE 14: HOT N COLD - ROCK VERSION (Katy Perry)
// Baseada no MIDI (hot_n_cold.txt): Sol Maior (G - D - Am - C | Em - C - G - D) | 132 BPM
// Grade 4/4 (24 ticks/compasso): Colcheia = 3 | Semínima = 6 | Mínima = 12
// ============================================================
static const NotaMusical partitura_fase14[] = {
    // Compassos 1-2 (0..47): Intro Synth/Rock Hook (G - D - Am - C)
    {3, NOTA_SI4,     0,  5}, {1, NOTA_SOL4,    6,  2}, {1, NOTA_SOL4,    9,  2},
    {2, NOTA_LA4,    12,  5}, {0, NOTA_RE4,    18,  2}, {0, NOTA_RE4,    21,  2},
    {2, NOTA_LA4,    24,  5}, {1, NOTA_MI4,    30,  2}, {2, NOTA_LA4,    33,  2},
    {1, NOTA_MI4,    36,  5}, {0, NOTA_RE4,    42,  2}, {0, NOTA_RE4,    45,  2},

    // Compassos 3-4 (48..95): Verso "You change your mind like a girl changes clothes"
    {1, NOTA_SOL4,   48,  2}, {3, NOTA_SI4,    51,  2},
    {3, NOTA_SI4,    54,  2}, {2, NOTA_LA4,    57,  2},
    {1, NOTA_SOL4,   60,  2}, {1, NOTA_SOL4,   63,  2},
    {2, NOTA_LA4,    66,  2}, {1, NOTA_FAS4,   69,  2},
    {2, NOTA_LA4,    72,  2}, {2, NOTA_LA4,    75,  2},
    {1, NOTA_SOL4,   78,  2}, {0, NOTA_MI4,    81,  2},
    {0, NOTA_MI4,    84,  2}, {0, NOTA_MI4,    87,  2},
    {0, NOTA_RE4,    90,  2}, {0, NOTA_RE4,    93,  2},

    // Compassos 5-6 (96..143): Refrão 1 "'Cause you're hot then you're cold / You're yes then you're no"
    {3, NOTA_SI4,    96,  2}, {3, NOTA_SI4,    99,  2},
    {2, NOTA_LA4,   102,  2}, {1, NOTA_SOL4,  105,  2},
    {2, NOTA_LA4,   108,  2}, {2, NOTA_LA4,   111,  2},
    {1, NOTA_SOL4,  114,  2}, {0, NOTA_FAS4,  117,  2},
    {2, NOTA_LA4,   120,  2}, {2, NOTA_LA4,   123,  2},
    {1, NOTA_SOL4,  126,  2}, {0, NOTA_MI4,   129,  2},
    {1, NOTA_SOL4,  132,  2}, {1, NOTA_SOL4,  135,  2},
    {0, NOTA_MI4,   138,  2}, {0, NOTA_RE4,   141,  2},

    // Compassos 7-8 (144..191): Refrão 2 "You're wrong when it's right / We fight, we break up"
    {3, NOTA_SI4,   144,  2}, {3, NOTA_SI4,   147,  2},
    {2, NOTA_LA4,   150,  2}, {1, NOTA_SOL4,  153,  2},
    {2, NOTA_LA4,   156,  2}, {2, NOTA_LA4,   159,  2},
    {1, NOTA_SOL4,  162,  2}, {0, NOTA_FAS4,  165,  2},
    {0, NOTA_MI4,   168,  2}, {2, NOTA_LA4,   171,  2},
    {1, NOTA_SOL4,  174,  2}, {0, NOTA_MI4,   177,  2},
    {0, NOTA_MI4,   180,  2}, {1, NOTA_SOL4,  183,  2},
    {0, NOTA_MI4,   186,  2}, {0, NOTA_RE4,   189,  2},

    // Compassos 9-10 (192..239): Ponte Rock Em - C - G - D
    {0, NOTA_MI4,   192,  2}, {2, NOTA_LA4,   195,  2}, {3, NOTA_SI4,   198,  5},
    {1, NOTA_MI4,   204,  2}, {1, NOTA_MI4,   207,  2}, {1, NOTA_MI4,   210,  5},
    {0, NOTA_RE4,   216,  2}, {3, NOTA_DO5,   219,  2}, {3, NOTA_DO5,   222,  5},
    {1, NOTA_FAS4,  228,  2}, {1, NOTA_FAS4,  231,  2}, {2, NOTA_SOL4,  234,  5},

    // Compassos 11-12 (240..287): Ponte Parte 2 + Subida F#4 -> G4 -> A4
    {0, NOTA_MI4,   240,  2}, {3, NOTA_SI4,   243,  2}, {3, NOTA_SI4,   246,  5},
    {1, NOTA_MI4,   252,  2}, {2, NOTA_SOL4,  255,  2}, {1, NOTA_MI4,   258,  5},
    {2, NOTA_SOL4,  264,  2}, {3, NOTA_DO5,   267,  2}, {2, NOTA_SOL4,  270,  5},
    {1, NOTA_FAS4,  276,  2}, {1, NOTA_FAS4,  279,  2},
    {2, NOTA_SOL4,  282,  2}, {3, NOTA_LA4,   285,  2},

    // Compassos 13-14 (288..335): Breakdown Refrão
    {3, NOTA_SI4,   288,  5}, {1, NOTA_SOL4,  294,  5},
    {2, NOTA_LA4,   300,  5}, {2, NOTA_LA4,   306,  5},
    {0, NOTA_MI4,   312,  2}, {2, NOTA_LA4,   315,  2},
    {0, NOTA_MI4,   318,  2}, {2, NOTA_LA4,   321,  2},
    {0, NOTA_MI4,   324,  5}, {0, NOTA_RE4,   330,  2}, {0, NOTA_RE4,   333,  2},

    // Compassos 15-16 (336..383): Refrão Final Explosivo + Fecho em Sol Maior
    {3, NOTA_SI4,   336,  2}, {3, NOTA_SI4,   339,  2},
    {2, NOTA_LA4,   342,  2}, {1, NOTA_SOL4,  345,  2},
    {2, NOTA_LA4,   348,  2}, {2, NOTA_LA4,   351,  2},
    {1, NOTA_SOL4,  354,  2}, {0, NOTA_FAS4,  357,  2},
    {2, NOTA_LA4,   360,  2}, {1, NOTA_SOL4,  363,  2},
    {0, NOTA_MI4,   366,  2}, {1, NOTA_SOL4,  369,  2},
    {0, NOTA_RE4,   372,  2}, {2, NOTA_LA4,   375,  2},
    {3, NOTA_SOL5,  378, 12}
};

// ============================================================
// FASE 15: EPITÁFIO (Titãs) - ATUALIZADA PELO MIDI
// Baseada em epitafio_2.txt: Sol Maior (G - D/F# - Em - G7 - C - Cm - G) | ~112.5 BPM
// Ponte: C - Cm - G - E7 - A7 - D7 - C - Cm - G
// Grade 4/4 (24 ticks/compasso): Colcheia = 3 | Semínima = 6 | Mínima = 12
// ============================================================
static const NotaMusical partitura_fase15[] = {
    // Compassos 1-2 (0..47): Intro Acordeon/Violão (ticks 163..2039: G - D/F# - Em - G7)
    {0, NOTA_SOL4,    0,  2}, {1, NOTA_SI4,     3,  2}, {2, NOTA_RE5,     6,  5},
    {0, NOTA_FAS4,   12,  2}, {1, NOTA_LA4,    15,  2}, {3, NOTA_FAS5,   18,  5},
    {0, NOTA_MI4,    24,  2}, {1, NOTA_SI4,    27,  2}, {3, NOTA_SOL5,   30,  5},
    {1, NOTA_SOL4,   36,  5}, {2, NOTA_FA5,    42,  5},

    // Compassos 3-4 (48..95): Intro Parte 2 (ticks 2039..4856: C -> Cm -> G)
    {1, NOTA_DO5,    48,  2}, {3, NOTA_MI5,    51,  2}, {1, NOTA_DO5,    54,  5},
    {0, NOTA_SOL4,   60,  5}, {1, NOTA_DO5,    66,  5},
    {3, NOTA_RES5,   72,  5}, {1, NOTA_DO5,    78,  2}, {3, NOTA_RES5,   81,  2},
    {2, NOTA_RE5,    84,  5}, {1, NOTA_SI4,    90,  5},

    // Compassos 5-6 (96..143): Verso 1 "De-via ter a-ma-do mais / Ter cho-ra-do mais" (ticks 4856..6747)
    {2, NOTA_SI4,    96,  2}, {2, NOTA_SI4,    99,  2},
    {2, NOTA_SI4,   102,  2}, {3, NOTA_DO5,   105,  2},
    {1, NOTA_LA4,   108,  5}, {0, NOTA_FAS4,  114,  5},
    {1, NOTA_SOL4,  120,  2}, {1, NOTA_SOL4,  123,  2},
    {1, NOTA_SOL4,  126,  2}, {2, NOTA_LA4,   129,  2},
    {1, NOTA_SOL4,  132,  5}, {0, NOTA_FA4,   138,  5},

    // Compassos 7-8 (144..191): "Ter vis-to o sol nas-cer" (ticks 6747..9308: C - Cm - G)
    {0, NOTA_MI4,   144,  2}, {1, NOTA_SOL4,  147,  2},
    {2, NOTA_DO5,   150,  5}, {2, NOTA_SI4,   156,  2},
    {1, NOTA_LA4,   159,  2}, {1, NOTA_SOL4,  162,  5},
    {3, NOTA_RES5,  168,  5}, {2, NOTA_DO5,   174,  2},
    {3, NOTA_RES5,  177,  2}, {2, NOTA_RE5,   180,  5},
    {1, NOTA_SI4,   186,  5},

    // Compassos 9-10 (192..239): Ponte "O a-ca-so vai me pro-te-ger" (ticks 14287..16168: C - Cm - G - E7)
    {0, NOTA_MI4,   192,  2}, {2, NOTA_DO5,   195,  5},
    {1, NOTA_LA4,   201,  2}, {3, NOTA_RES5,  204,  5},
    {2, NOTA_DO5,   210,  5},
    {2, NOTA_SI4,   216,  2}, {2, NOTA_SI4,   219,  2},
    {1, NOTA_SOL4,  222,  2}, {3, NOTA_RE5,   225,  2},
    {0, NOTA_SOLS4, 228,  5}, {3, NOTA_RE5,   234,  5},

    // Compassos 11-12 (240..287): "En-quan-to eu an-dar dis-tra-í-do" (ticks 16173..18039: A7 - D7)
    {2, NOTA_DOS5,  240,  2}, {1, NOTA_LA4,   243,  2},
    {1, NOTA_LA4,   246,  5}, {0, NOTA_SOL4,  252,  2},
    {1, NOTA_LA4,   255,  2}, {2, NOTA_DOS5,  258,  5},
    {2, NOTA_RE5,   264,  2}, {1, NOTA_DO5,   267,  2},
    {0, NOTA_FAS4,  270,  2}, {3, NOTA_FAS5,  273,  5},
    {2, NOTA_RE5,   279,  2}, {1, NOTA_DO5,   282,  5},

    // Compassos 13-14 (288..335): Retorno da Ponte (ticks 18069..21341: C - Cm - G - E7 - Cm - G)
    {0, NOTA_MI4,   288,  2}, {1, NOTA_SOL4,  291,  2},
    {3, NOTA_RES5,  294,  5}, {2, NOTA_DO5,   300,  5},
    {1, NOTA_SI4,   306,  5},
    {0, NOTA_SOLS4, 312,  2}, {2, NOTA_RE5,   315,  2},
    {1, NOTA_DO5,   318,  5}, {3, NOTA_RES5,  324,  5},
    {1, NOTA_SI4,   330,  5},

    // Compassos 15-16 (336..383): Outro Acordeon + Fecho em Sol Maior (ticks 68103..71558)
    {0, NOTA_MI4,   336,  2}, {2, NOTA_DO5,   339,  5},
    {1, NOTA_SOL4,  345,  2}, {3, NOTA_RES5,  348,  5},
    {2, NOTA_DO5,   354,  2}, {3, NOTA_RES5,  357,  2},
    {2, NOTA_RE5,   360,  2}, {1, NOTA_SI4,   363,  2},
    {0, NOTA_SOL4,  366,  2}, {1, NOTA_SI4,   369,  2},
    {3, NOTA_SOL5,  372,  5}, {0, NOTA_SOL4,  378, 12}
};

// ============================================================================
// FASE 16 (EXTRA 1): I LOVE ROCK 'N' ROLL (Joan Jett) - ~96 BPM (104000 us/tick)
// ============================================================================
static const NotaMusical partitura_i_love_rock[] = {
    // --- Compasso 1-4: Riff classico (E - E - E - G - A - B - G - E) ---
    {0, 330,   0, 2}, {0, 330,   3, 5}, {0, 330,  12, 2}, {0, 330,  15, 5},
    {0, 330,  24, 2}, {1, 392,  27, 2}, {2, 440,  30, 5}, {3, 494,  36, 5}, {1, 392,  42, 5},
    {0, 330,  48, 2}, {0, 330,  51, 5}, {0, 330,  60, 2}, {0, 330,  63, 5},
    {0, 330,  72, 2}, {1, 392,  75, 2}, {2, 440,  78, 5}, {3, 494,  84, 5}, {0, 330,  90, 5},

    // --- Compasso 5-8: Verso ---
    {0, 330,  96, 5}, {1, 330, 102, 5}, {3, 494, 108, 5}, {2, 440, 114, 5},
    {1, 392, 120, 5}, {0, 330, 126, 5}, {2, 440, 132, 5}, {2, 440, 138, 5},
    {3, 494, 144, 5}, {3, 494, 150, 5}, {1, 392, 156, 5}, {2, 440, 162, 5},
    {3, 494, 168, 5}, {3, 494, 174, 2}, {3, 494, 177, 2}, {3, 494, 180, 5}, {3, 494, 186, 5},

    // --- Compasso 9-12: Refrao (E - G# - A - B) ---
    {0, 330, 192, 5}, {1, 415, 198, 5}, {2, 440, 204, 5}, {2, 440, 210, 5},
    {2, 440, 216, 2}, {2, 440, 219, 2}, {3, 494, 222, 5}, {3, 494, 228, 5}, {2, 440, 234, 5},
    {3, 494, 240, 5}, {3, 494, 246, 5}, {2, 440, 252, 5}, {1, 392, 258, 5},
    {3, 494, 264, 2}, {3, 494, 267, 2}, {3, 494, 270, 5}, {3, 494, 276, 5}, {0, 330, 282, 5},

    // --- Compasso 13-16: Solo (F# - G - G# - B - E5 - D5) ---
    {1, 370, 288, 2}, {1, 392, 291, 2}, {2, 415, 294, 5}, {3, 494, 300, 5}, {3, 659, 306, 5},
    {3, 659, 312, 5}, {2, 587, 318, 5}, {1, 494, 324, 5}, {0, 440, 330, 5},
    {1, 494, 336, 5}, {2, 587, 342, 5}, {3, 659, 348, 5}, {3, 740, 354, 5},
    {3, 659, 360, 5}, {2, 587, 366, 5}, {1, 494, 372, 5}, {0, 330, 378, 5},

    // --- Compasso 17-20: Riff Final ---
    {0, 330, 384, 2}, {0, 330, 387, 5}, {0, 330, 396, 2}, {0, 330, 399, 5},
    {0, 330, 408, 2}, {1, 392, 411, 2}, {2, 440, 414, 5}, {3, 494, 420, 5}, {1, 392, 426, 5},
    {0, 330, 432, 5}, {2, 440, 438, 5}, {3, 494, 444, 5}, {1, 392, 450, 5},
    {0, 330, 456, 5}, {3, 659, 462, 5}, {0, 330, 468, 12}
};

// ============================================================================
// FASE 17 (EXTRA 2): QUERO SER PUNK COM VOCE - ~167 BPM (60000 us/tick)
// ============================================================================
static const NotaMusical partitura_quero_ser_punk[] = {
    // --- Compasso 1-4: Intro melodica em La Maior ---
    {0, 330,   0, 5}, {1, 440,   6, 5}, {3, 587,  12, 5}, {1, 440,  18, 5},
    {2, 554,  24, 5}, {1, 370,  30, 5}, {1, 370,  36, 5}, {2, 440,  42, 5},
    {0, 294,  48, 5}, {3, 587,  54, 5}, {2, 440,  60, 5}, {0, 294,  66, 5},
    {1, 330,  72, 5}, {3, 494,  78, 5}, {1, 330,  84, 5}, {1, 330,  90, 5},

    // --- Compasso 5-8: Ciclo 1 (A - F#m - D - E) ---
    {2, 440,  96, 5}, {2, 440, 102, 2}, {3, 554, 105, 2}, {2, 440, 108, 5}, {1, 330, 114, 5},
    {1, 370, 120, 5}, {1, 370, 126, 2}, {1, 370, 129, 2}, {2, 440, 132, 5}, {1, 370, 138, 5},
    {0, 294, 144, 5}, {2, 440, 150, 5}, {3, 587, 156, 5}, {2, 440, 162, 5},
    {1, 330, 168, 5}, {3, 494, 174, 5}, {1, 330, 180, 5}, {2, 415, 186, 5},

    // --- Compasso 9-12: Ciclo 2 (A - C#m - D - E) ---
    {2, 440, 192, 5}, {2, 440, 198, 2}, {1, 330, 201, 2}, {3, 554, 204, 5}, {2, 440, 210, 5},
    {1, 277, 216, 5}, {3, 554, 222, 5}, {1, 277, 228, 5}, {3, 554, 234, 5},
    {0, 294, 240, 5}, {0, 294, 246, 2}, {0, 294, 249, 2}, {3, 587, 252, 5}, {0, 294, 258, 5},
    {1, 330, 264, 5}, {1, 330, 270, 2}, {1, 330, 273, 2}, {1, 330, 276, 5}, {3, 494, 282, 5},

    // --- Compasso 13-16: Refrao acelerado (A - F#m - D - E) ---
    {2, 440, 288, 5}, {3, 587, 294, 5}, {1, 330, 300, 5}, {2, 440, 306, 5},
    {1, 370, 312, 5}, {3, 554, 318, 5}, {1, 370, 324, 5}, {2, 440, 330, 5},
    {0, 294, 336, 5}, {2, 440, 342, 5}, {3, 587, 348, 5}, {2, 440, 354, 5},
    {1, 330, 360, 5}, {3, 494, 366, 5}, {1, 330, 372, 5}, {3, 494, 378, 5},

    // --- Compasso 17-20: Encerramento em A ---
    {2, 440, 384, 5}, {1, 330, 390, 5}, {3, 554, 396, 5}, {2, 440, 402, 5},
    {0, 294, 408, 5}, {3, 587, 414, 5}, {1, 330, 420, 5}, {3, 494, 426, 5},
    {2, 440, 432, 5}, {3, 554, 438, 5}, {3, 659, 444, 5}, {3, 554, 450, 5},
    {2, 440, 456, 5}, {1, 330, 462, 5}, {2, 440, 468, 12}
};

// ============================================================================
// FASE 18 (EXTRA 3): WOLF LIKE ME (TV on the Radio) - ~172 BPM (58000 us/tick)
// ============================================================================
static const NotaMusical partitura_wolf_like_me[] = {
    // --- Compasso 1-2: Intro (G - A - C# - E) ---
    {1, 392,   0, 5}, {2, 440,   6, 5}, {3, 554,  12, 5}, {2, 440,  18, 5},
    {1, 392,  24, 5}, {2, 440,  30, 5}, {3, 659,  36, 5}, {2, 440,  42, 5},

    // --- Compasso 3-6: Riff Principal Frenetico (Bm -> A -> G -> D) ---
    {2, 494,  48, 2}, {2, 494,  51, 2}, {2, 494,  54, 2}, {2, 494,  57, 2},
    {2, 494,  60, 2}, {2, 494,  63, 2}, {2, 494,  66, 2}, {2, 494,  69, 2},
    {2, 494,  72, 2}, {2, 494,  75, 2}, {2, 494,  78, 2}, {2, 494,  81, 2},
    {2, 494,  84, 5}, {1, 440,  90, 5},
    {1, 392,  96, 2}, {1, 392,  99, 2}, {1, 392, 102, 2}, {1, 392, 105, 2},
    {1, 392, 108, 2}, {1, 392, 111, 2}, {1, 392, 114, 2}, {1, 392, 117, 2},
    {0, 294, 120, 2}, {0, 294, 123, 2}, {0, 294, 126, 2}, {0, 294, 129, 2},
    {3, 587, 132, 5}, {0, 294, 138, 5},

    // --- Compasso 7-10: Verso com acentos em D5 / F#5 ---
    {2, 494, 144, 5}, {2, 494, 150, 2}, {2, 494, 153, 2}, {3, 740, 156, 5}, {2, 494, 162, 5},
    {2, 494, 168, 5}, {2, 494, 174, 5}, {1, 440, 180, 5}, {1, 392, 186, 5},
    {1, 392, 192, 5}, {1, 392, 198, 2}, {1, 392, 201, 2}, {3, 587, 204, 5}, {1, 392, 210, 5},
    {0, 294, 216, 5}, {3, 587, 222, 5}, {3, 740, 228, 5}, {3, 587, 234, 5},

    // --- Compasso 11-14: Virada / Ponte (B -> C# -> B -> A -> F# -> G -> E5 - D5) ---
    {0, 247, 240, 5}, {2, 494, 246, 5}, {3, 554, 252, 5}, {2, 494, 258, 5},
    {1, 440, 264, 5}, {0, 370, 270, 5}, {1, 392, 276, 5}, {1, 392, 282, 5},
    {3, 659, 288, 5}, {3, 659, 294, 5}, {2, 587, 300, 5}, {1, 494, 306, 5},
    {0, 294, 312, 5}, {1, 370, 318, 5}, {2, 494, 324, 5}, {3, 587, 330, 5},

    // --- Compasso 15-18: Climax Final e Outro (F# - D5 -> B3) ---
    {2, 494, 336, 2}, {2, 494, 339, 2}, {2, 494, 342, 2}, {2, 494, 345, 2},
    {2, 494, 348, 5}, {1, 440, 354, 5},
    {1, 392, 360, 2}, {1, 392, 363, 2}, {1, 392, 366, 2}, {1, 392, 369, 2},
    {0, 294, 372, 5}, {3, 587, 378, 5},
    {0, 370, 384, 5}, {3, 587, 390, 5}, {0, 370, 396, 5}, {3, 587, 402, 5},
    {0, 247, 408, 5}, {2, 494, 414, 5}, {0, 247, 420, 12}
};

// ============================================================================
// FASE 19: I WANNA BE YOUR DOG (The Stooges) - ~139 BPM (72000 us/tick)
// Baseada em i_wanna_be_your_dog.txt: Riff G - F# - Em | Virada D - B - C
// Grade 4/4 (24 ticks/compasso): Colcheia = 3 | Semínima = 6 | Mínima = 12
// ============================================================================
static const NotaMusical partitura_i_wanna_be_your_dog[] = {
    // --- Compasso 1-2: Intro Fuzz em E5 ---
    {0, NOTA_MI4,    0,  2}, {0, NOTA_MI4,    3,  2}, {0, NOTA_MI4,    6,  5},
    {3, NOTA_MI5,   12,  2}, {0, NOTA_MI4,   15,  2}, {0, NOTA_MI4,   18,  5},
    {0, NOTA_MI4,   24,  2}, {0, NOTA_MI4,   27,  2}, {2, NOTA_SOL4,  30,  5},
    {3, NOTA_MI5,   36,  5}, {0, NOTA_MI4,   42,  5},

    // --- Compasso 3-4: Riff Principal 1 (G -> F# -> Em) ---
    {2, NOTA_SOL4,  48,  2}, {2, NOTA_SOL4,  51,  2}, {2, NOTA_SOL4,  54,  5},
    {1, NOTA_FAS4,  60,  2}, {1, NOTA_FAS4,  63,  2}, {1, NOTA_FAS4,  66,  5},
    {0, NOTA_MI4,   72,  2}, {0, NOTA_MI4,   75,  2}, {3, NOTA_MI5,   78,  5},
    {0, NOTA_MI4,   84,  2}, {2, NOTA_SI4,   87,  2}, {0, NOTA_MI4,   90,  5},

    // --- Compasso 5-6: Riff Principal 2 (G -> F# -> Em) ---
    {2, NOTA_SOL4,  96,  2}, {2, NOTA_SOL4,  99,  2}, {2, NOTA_SOL4, 102,  5},
    {1, NOTA_FAS4, 108,  2}, {1, NOTA_FAS4, 111,  2}, {1, NOTA_FAS4, 114,  5},
    {0, NOTA_MI4,  120,  2}, {0, NOTA_MI4,  123,  2}, {3, NOTA_MI5,  126,  5},
    {0, NOTA_MI4,  132,  2}, {3, NOTA_MI5,  135,  2}, {0, NOTA_MI4,  138,  5},

    // --- Compasso 7-8: Verso "So messed up, I want you here" ---
    {2, NOTA_SOL4, 144,  5}, {2, NOTA_SOL4, 150,  5},
    {1, NOTA_FAS4, 156,  5}, {1, NOTA_FAS4, 162,  5},
    {0, NOTA_MI4,  168,  2}, {0, NOTA_MI4,  171,  2}, {3, NOTA_MI5,  174,  5},
    {0, NOTA_MI4,  180,  2}, {0, NOTA_MI4,  183,  2}, {3, NOTA_MI5,  186,  5},

    // --- Compasso 9-10: Virada / Ponte (D5 -> B5 -> C5) ---
    {3, NOTA_RE5,  192,  5}, {3, NOTA_RE5,  198,  5},
    {2, NOTA_SI4,  204,  5}, {2, NOTA_SI4,  210,  5},
    {1, NOTA_DO5,  216,  2}, {1, NOTA_DO5,  219,  2}, {1, NOTA_DO5,  222,  5},
    {1, NOTA_DO5,  228,  5}, {2, NOTA_SOL4, 234,  5},

    // --- Compasso 11-12: Refrão ("Now I wanna be your dog!") ---
    {2, NOTA_SOL4, 240,  2}, {2, NOTA_SOL4, 243,  2}, {2, NOTA_SOL4, 246,  5},
    {1, NOTA_FAS4, 252,  2}, {1, NOTA_FAS4, 255,  2}, {1, NOTA_FAS4, 258,  5},
    {0, NOTA_MI4,  264,  2}, {0, NOTA_MI4,  267,  2}, {3, NOTA_MI5,  270,  5},
    {2, NOTA_SI4,  276,  5}, {0, NOTA_MI4,  282,  5},

    // --- Compasso 13-14: Solo Fuzz Oitavado (G - F# - E) ---
    {2, NOTA_SOL4, 288,  2}, {3, NOTA_SOL5, 291,  2}, {2, NOTA_SOL4, 294,  5},
    {1, NOTA_FAS4, 300,  2}, {3, NOTA_FAS5, 303,  2}, {1, NOTA_FAS4, 306,  5},
    {0, NOTA_MI4,  312,  2}, {3, NOTA_MI5,  315,  2}, {0, NOTA_MI4,  318,  2},
    {3, NOTA_MI5,  321,  2}, {0, NOTA_MI4,  324,  5}, {2, NOTA_SI4,  330,  5},

    // --- Compasso 15-16: Segunda Virada (D5 -> B5 -> C5) ---
    {3, NOTA_RE5,  336,  5}, {3, NOTA_RE5,  342,  2}, {3, NOTA_RE5,  345,  2},
    {2, NOTA_SI4,  348,  5}, {2, NOTA_SI4,  354,  5},
    {1, NOTA_DO5,  360,  2}, {1, NOTA_DO5,  363,  2}, {1, NOTA_DO5,  366,  2},
    {1, NOTA_DO5,  369,  2}, {1, NOTA_DO5,  372,  5}, {2, NOTA_SOL4, 378,  5},

    // --- Compasso 17-18: Clímax Final ("Come on!") ---
    {2, NOTA_SOL4, 384,  2}, {2, NOTA_SOL4, 387,  2}, {2, NOTA_SOL4, 390,  5},
    {1, NOTA_FAS4, 396,  2}, {1, NOTA_FAS4, 399,  2}, {1, NOTA_FAS4, 402,  5},
    {0, NOTA_MI4,  408,  2}, {0, NOTA_MI4,  411,  2}, {3, NOTA_MI5,  414,  5},
    {3, NOTA_RE5,  420,  5}, {2, NOTA_SI4,  426,  5},

    // --- Compasso 19-20: Outro Stomp + Fecho em E5 ---
    {1, NOTA_DO5,  432,  5}, {1, NOTA_DO5,  438,  5},
    {0, NOTA_MI4,  444,  2}, {0, NOTA_MI4,  447,  2}, {3, NOTA_MI5,  450,  5},
    {0, NOTA_MI4,  456,  2}, {2, NOTA_SOL4, 459,  2}, {1, NOTA_FAS4, 462,  2},
    {0, NOTA_MI4,  465,  2}, {3, NOTA_MI5,  468, 12}
};

// ============================================================================
// FASE 20: CAN'T STOP (Red Hot Chili Peppers) - ~92 BPM (109000 us/tick)
// Baseada em cant_stop.txt: Riff Em - D - Bm - C (hook D5-E5) | Refrão G - D - Bm - C
// Grade 4/4 (24 ticks/compasso): Colcheia = 3 | Semínima = 6 | Mínima = 12
// ============================================================================
static const NotaMusical partitura_cant_stop[] = {
    // --- Compasso 1-2: Intro Build-up em Mi (E4 - D4 - E4 - D5 - E5) ---
    {0, NOTA_MI4,    0,  2}, {0, NOTA_RE4,    3,  2}, {1, NOTA_MI4,    6,  5},
    {1, NOTA_MI4,   12,  2}, {0, NOTA_RE4,   15,  2}, {1, NOTA_MI4,   18,  5},
    {1, NOTA_MI4,   24,  2}, {1, NOTA_MI4,   27,  2}, {0, NOTA_RE4,   30,  2},
    {1, NOTA_MI4,   33,  2}, {2, NOTA_RE5,   36,  5}, {3, NOTA_MI5,   42,  5},

    // --- Compasso 3-6: Riff Principal 1 (Em -> D -> Bm -> C) ---
    {1, NOTA_MI4,   48,  2}, {2, NOTA_RE5,   51,  2}, {3, NOTA_MI5,   54,  5},
    {1, NOTA_MI4,   60,  2}, {1, NOTA_MI4,   63,  2}, {2, NOTA_RE5,   66,  2}, {3, NOTA_MI5,   69,  2},

    {0, NOTA_RE4,   72,  2}, {2, NOTA_RE5,   75,  2}, {3, NOTA_MI5,   78,  5},
    {0, NOTA_RE4,   84,  2}, {0, NOTA_RE4,   87,  2}, {2, NOTA_RE5,   90,  2}, {3, NOTA_MI5,   93,  2},

    {0, NOTA_SI3,   96,  2}, {2, NOTA_RE5,   99,  2}, {3, NOTA_MI5,  102,  5},
    {0, NOTA_SI3,  108,  2}, {0, NOTA_SI3,  111,  2}, {2, NOTA_RE5,  114,  2}, {3, NOTA_MI5,  117,  2},

    {0, NOTA_DO4,  120,  2}, {2, NOTA_RE5,  123,  2}, {3, NOTA_MI5,  126,  5},
    {0, NOTA_DO4,  132,  2}, {0, NOTA_DO4,  135,  2}, {2, NOTA_RE5,  138,  2}, {3, NOTA_MI5,  141,  2},

    // --- Compasso 7-10: Verso / Riff Sincopado (Em -> D -> Bm -> C) ---
    {1, NOTA_MI4,  144,  2}, {1, NOTA_MI4,  147,  2}, {2, NOTA_RE5,  150,  2},
    {3, NOTA_MI5,  153,  5}, {1, NOTA_MI4,  159,  2}, {2, NOTA_RE5,  162,  2}, {3, NOTA_MI5,  165,  2},

    {0, NOTA_RE4,  168,  2}, {0, NOTA_RE4,  171,  2}, {2, NOTA_RE5,  174,  2},
    {3, NOTA_MI5,  177,  5}, {0, NOTA_RE4,  183,  2}, {2, NOTA_RE5,  186,  2}, {3, NOTA_MI5,  189,  2},

    {0, NOTA_SI3,  192,  2}, {0, NOTA_SI3,  195,  2}, {2, NOTA_RE5,  198,  2},
    {3, NOTA_MI5,  201,  5}, {0, NOTA_SI3,  207,  2}, {2, NOTA_RE5,  210,  2}, {3, NOTA_MI5,  213,  2},

    {0, NOTA_DO4,  216,  2}, {0, NOTA_DO4,  219,  2}, {2, NOTA_RE5,  222,  2},
    {3, NOTA_MI5,  225,  5}, {0, NOTA_DO4,  231,  2}, {1, NOTA_SOL4, 234,  2}, {2, NOTA_SI4,  237,  2},

    // --- Compasso 11-14: Refrão ("Can't stop, addicted to the shindig" - G -> D -> Bm -> C) ---
    {1, NOTA_SOL4, 240,  5}, {2, NOTA_RE5,  246,  2}, {3, NOTA_FAS5, 249,  2},
    {2, NOTA_RE5,  252,  5}, {1, NOTA_SI4,  258,  5},

    {0, NOTA_RE4,  264,  5}, {3, NOTA_FAS5, 270,  2}, {2, NOTA_RE5,  273,  2},
    {3, NOTA_FAS5, 276,  5}, {2, NOTA_RE5,  282,  5},

    {0, NOTA_SI3,  288,  5}, {3, NOTA_FAS5, 294,  2}, {2, NOTA_RE5,  297,  2},
    {1, NOTA_LA4,  300,  5}, {2, NOTA_SI4,  306,  5},

    {0, NOTA_DO4,  312,  5}, {3, NOTA_SOL5, 318,  2}, {3, NOTA_MI5,  321,  2},
    {1, NOTA_MI4,  324,  5}, {0, NOTA_RE4,  330,  5},

    // --- Compasso 15-16: Ponte / Solo Melódico (E5 -> D5 -> B4 -> G4 -> A4) ---
    {3, NOTA_MI5,  336,  5}, {3, NOTA_MI5,  342,  5},
    {2, NOTA_RE5,  348,  5}, {2, NOTA_RE5,  354,  5},
    {1, NOTA_SI4,  360,  5}, {1, NOTA_SI4,  366,  5},
    {1, NOTA_SOL4, 372,  5}, {2, NOTA_LA4,  378,  5},

    // --- Compasso 17-20: Riff Final + Bends D5-E5 ---
    {1, NOTA_MI4,  384,  2}, {2, NOTA_RE5,  387,  2}, {3, NOTA_MI5,  390,  5},
    {1, NOTA_MI4,  396,  2}, {2, NOTA_RE5,  399,  2}, {3, NOTA_MI5,  402,  5},

    {0, NOTA_RE4,  408,  2}, {2, NOTA_RE5,  411,  2}, {3, NOTA_MI5,  414,  5},
    {0, NOTA_RE4,  420,  2}, {2, NOTA_RE5,  423,  2}, {3, NOTA_MI5,  426,  5},

    {0, NOTA_SI3,  432,  2}, {2, NOTA_RE5,  435,  2}, {3, NOTA_MI5,  438,  5},
    {0, NOTA_DO4,  444,  2}, {2, NOTA_RE5,  447,  2}, {3, NOTA_MI5,  450,  5},

    {2, NOTA_RE5,  456,  2}, {3, NOTA_MI5,  459,  2}, {2, NOTA_RE5,  462,  2},
    {1, NOTA_MI4,  465,  2}, {3, NOTA_MI5,  468, 12}
};

// ============================================================
// TABELA UNIFICADA DE FASES DO JOGO
// ============================================================
#define TOTAL_FASES 20

static const FaseMusical fases[TOTAL_FASES] = {
    {"1-ESTRELINHA",       partitura_fase1,               sizeof(partitura_fase1)               / sizeof(NotaMusical), 125000},
    {"2-BLITZKRIEG BOP",   partitura_fase2,               sizeof(partitura_fase2)               / sizeof(NotaMusical),  65000},
    {"3-CHICLETEIRO EU",   partitura_fase3,               sizeof(partitura_fase3)               / sizeof(NotaMusical),  70000},
    {"4-DANCING W MYSELF", partitura_fase4,               sizeof(partitura_fase4)               / sizeof(NotaMusical),  56818},
    {"5-AMERICAN IDIOT",   partitura_fase5,               sizeof(partitura_fase5)               / sizeof(NotaMusical),  54000},
    {"6-MINOR THREAT",     partitura_fase6,               sizeof(partitura_fase6)               / sizeof(NotaMusical),  56000},
    {"7-SK8ER BOI",        partitura_fase7,               sizeof(partitura_fase7)               / sizeof(NotaMusical),  66667},
    {"8-ANARCHY IN UK",    partitura_anarchy_uk,          sizeof(partitura_anarchy_uk)          / sizeof(NotaMusical),  75000},
    {"9-BACK IN BLACK",    partitura_fase9,               sizeof(partitura_fase9)               / sizeof(NotaMusical),  76000},
    {"10-TEEN SPIRIT",     partitura_fase10,              sizeof(partitura_fase10)              / sizeof(NotaMusical),  74000},
    {"11-LONDON CALLING",  partitura_london_calling,      sizeof(partitura_london_calling)      / sizeof(NotaMusical),  75000},
    {"12-WANNA BE YOURS",  partitura_fase12,              sizeof(partitura_fase12)              / sizeof(NotaMusical),  78000},
    {"13-SO OS LOUCOS",    partitura_fase13,              sizeof(partitura_fase13)              / sizeof(NotaMusical), 104000},
    {"14-HOT N COLD",      partitura_fase14,              sizeof(partitura_fase14)              / sizeof(NotaMusical),  75758},
    {"15-EPITAFIO",        partitura_fase15,              sizeof(partitura_fase15)              / sizeof(NotaMusical),  89000},
    {"16-I LOVE ROCK",     partitura_i_love_rock,         sizeof(partitura_i_love_rock)         / sizeof(NotaMusical), 104000},
    {"17-QUERO SER PUNK",  partitura_quero_ser_punk,      sizeof(partitura_quero_ser_punk)      / sizeof(NotaMusical),  60000},
    {"18-WOLF LIKE ME",    partitura_wolf_like_me,        sizeof(partitura_wolf_like_me)        / sizeof(NotaMusical),  58000},
    {"19-WANNA BE UR DOG", partitura_i_wanna_be_your_dog, sizeof(partitura_i_wanna_be_your_dog) / sizeof(NotaMusical),  72000},
    {"20-CANT STOP",       partitura_cant_stop,           sizeof(partitura_cant_stop)           / sizeof(NotaMusical), 109000}
};
#endif // MUSICAS_H