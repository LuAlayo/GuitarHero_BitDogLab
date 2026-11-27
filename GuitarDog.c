// ===============================================================
// PROJETO 2 - EA801 - Laboratório Projeto de Sistemas Embarcados
// Luíza Maria Cabel Alayo, RA: 243537
// Rafael Mattos Sacramento, RA: 247349
// ===============================================================

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "hardware_v7.h"
#include "sh1107.h"
#include "recorde_flash.h"
#include "musicas.h"



// Estados da Máquina de Estados Finitos (MEF)
#define ESTADO_TELA_INICIAL     0
#define ESTADO_MENU_PRINCIPAL   1
#define ESTADO_OPCOES           2
#define ESTADO_SELECAO_FASE     3
#define ESTADO_TELA_LOAD        4
#define ESTADO_TELA_JOGO        5
#define ESTADO_TELA_PONTUACAO   6

volatile int estado_mef = ESTADO_TELA_INICIAL;
int pontuacao = 0;
int recorde = 0;
bool novo_recorde = false;

// Variáveis de Menu, Modo de Jogo e Fases
#define TOTAL_ITENS_MENU 3
const char *itens_menu[TOTAL_ITENS_MENU] = {
    "MODO NORMAL",
    "MODO SANDBOX",
    "OPCOES"
};
int menu_selecionado = 0;
bool modo_sandbox = false;
int fase_selecionada = 0;

// Posições X das 4 cordas verticais na tela de 128x128
const int corda_x[4] = {20, 48, 76, 104};
const uint touch_pins[4] = {TOUCH_CH1_PIN, TOUCH_CH2_PIN, TOUCH_CH3_PIN, TOUCH_CH4_PIN};

#define Y_ALVO             112 // Posição vertical dos alvos
#define JANELA_MIN         96  // Início da janela de acerto
#define JANELA_MAX         124 // Fim da janela de acerto
#define PASSO_QUEDA        8   // Distância que a nota cai a cada tick

// ============================================================
// TELAS DO JOGO
// ============================================================
void desenhar_tela_inicial(bool exibir_texto) {
    sh1107_clear();
    sh1107_draw_bitmap(0, 0, epd_bitmap_image, 128, 128);

    if (exibir_texto) {
        // Limpa uma faixa na base para destacar o aviso piscante sobre o fundo
        sh1107_fill_rect(4, 114, 120, 12, 0);
        sh1107_draw_string(7, 116, "APERTE P- CONTINUAR", 1);
    }
    sh1107_show();
}

void desenhar_menu_principal(void) {
    sh1107_clear();
    sh1107_draw_string(34, 10, "GUITAR DOG", 1);
    sh1107_draw_hline(14, 114, 24, 1);

    for (int i = 0; i < TOTAL_ITENS_MENU; i++) {
        int y = 42 + (i * 24);
        sh1107_draw_string(20, y, itens_menu[i], 1);

        if (i == menu_selecionado) {
            sh1107_draw_hline(18, 110, y + 10, 1);
        }
    }

    sh1107_draw_string(12, 114, "USE JOYSTICK / BTN", 1);
    sh1107_show();
}

void desenhar_tela_opcoes(uint8_t vol_temp, int foco_opcoes) {
    sh1107_clear();
    sh1107_draw_string(46, 10, "OPCOES", 1);
    sh1107_draw_hline(14, 114, 24, 1);

    // Exibição do Volume e Barra Horizontal (100 pixels de largura interna)
    char txt_vol[24];
    sprintf(txt_vol, "VOLUME BUZZER: %d%%", vol_temp);
    sh1107_draw_string(10, 38, txt_vol, 1);

    sh1107_draw_rect(12, 52, 104, 14, 1);
    if (vol_temp > 0) {
        sh1107_fill_rect(14, 54, vol_temp, 10, 1);
    }

    // Sublinha a barra se o foco estiver no ajuste de volume (foco_opcoes == 0)
    if (foco_opcoes == 0) {
        sh1107_draw_hline(12, 115, 70, 1);
    }

    // Opção SALVAR na parte inferior
    sh1107_draw_string(46, 92, "SALVAR", 1);
    if (foco_opcoes == 1) {
        sh1107_draw_hline(40, 88, 102, 1);
    }

    sh1107_draw_string(10, 116, "H:VOL  V:MOVER  BTN", 1);
    sh1107_show();
}

void desenhar_tela_selecao(void) {
    sh1107_clear();

    int pagina = fase_selecionada / 3;
    int fase_ini = (pagina * 3) + 1;
    int fase_fim = fase_ini + 2;
    if (fase_fim > TOTAL_FASES) fase_fim = TOTAL_FASES;

    char titulo[24];
    sprintf(titulo, "ESCOLHA FASE %d-%d", fase_ini, fase_fim);
    sh1107_draw_string(10, 10, titulo, 1);
    sh1107_draw_hline(8, 120, 24, 1);

    for (int i = 0; i < 3; i++) {
        int idx = (pagina * 3) + i;
        if (idx >= TOTAL_FASES) break;
        int y = 40 + (i * 24);

        sh1107_draw_string(8, y, fases[idx].nome, 1);

        if (idx == fase_selecionada) {
            sh1107_draw_hline(8, 120, y + 10, 1);
        }
    }

    sh1107_draw_string(10, 112, "JOYSTICK V-H : BTN", 1);
    sh1107_show();
}

void desenhar_tela_load(int segundos) {
    sh1107_clear();
    sh1107_draw_string(34, 20, "GUITAR DOG", 1);
    sh1107_draw_hline(20, 108, 32, 1);

    char titulo_carregando[24];
    sprintf(titulo_carregando, "FASE %d", fase_selecionada + 1);
    sh1107_draw_string(46, 46, titulo_carregando, 1);

    if (modo_sandbox) {
        sh1107_draw_string(28, 62, "MODO SANDBOX", 1);
    } else {
        sh1107_draw_string(31, 62, "MODO NORMAL", 1);
    }

    char digito[2] = {'0' + segundos, '\0'};
    sh1107_draw_string(61, 86, digito, 1);
    sh1107_show();
}

void desenhar_base_guitarra(void) {
    sh1107_clear();

    // Bordas verticais das 4 pistas (x = 6, 34, 62, 90, 118)
    for (int i = 0; i < 5; i++) {
        sh1107_draw_vline(6 + (i * 28), 0, 127, 1);
    }

    // Frets horizontais fixos ao longo do braço
    for (int y = 24; y <= 96; y += 24) {
        sh1107_draw_hline(6, 118, y, 1);
    }
    // Linha de referência da zona de acerto (logo acima dos 'O')
    sh1107_draw_hline(6, 118, 108, 1);

    // Cordas tracejadas e alvos
    for (int i = 0; i < 4; i++) {
        for (int y = 0; y < 108; y += 4) {
            sh1107_draw_pixel(corda_x[i], y, 1);
        }
        sh1107_draw_char(corda_x[i] - 2, Y_ALVO, 'O', 1);
    }

    // Pontuação no canto superior esquerdo
    char txt_pts[16];
    sprintf(txt_pts, "%d", pontuacao);
    sh1107_fill_rect(0, 0, (int)strlen(txt_pts) * 6 + 3, 11, 0);
    sh1107_draw_string(2, 2, txt_pts, 1);
}

void desenhar_tela_pontuacao(void) {
    sh1107_clear();
    sh1107_draw_string(30, 16, "FIM DE JOGO", 1);
    sh1107_draw_hline(20, 108, 28, 1);

    char buffer[24];
    sprintf(buffer, "PONTOS: %d", pontuacao);
    sh1107_draw_string(24, 50, buffer, 1);

    sprintf(buffer, "RECORDE: %d", recorde);
    sh1107_draw_string(20, 68, buffer, 1);

    if (novo_recorde) {
        sh1107_draw_string(14, 90, "NOVO RECORDE!", 1);
    }
    sh1107_show();
}

// ============================================================
// MOTOR GENÉRICO DE EXECUÇÃO DE FASES
// ============================================================
void executar_jogo(const NotaMusical *partitura, size_t total_notas, uint32_t velocidade_tick_us, bool sandbox) {
    int pos_y[total_notas];
    bool julgada[total_notas];
    bool acertada[total_notas];

    for (size_t n = 0; n < total_notas; n++) {
        pos_y[n] = -1;
        julgada[n] = false;
        acertada[n] = false;
    }

    bool toque_anterior[4] = {false, false, false, false};
    int ticks_buzzer_restantes = 0;
    int ticks_decorridos = 0;

    tick_flag = false;
    timer_baixo_nivel_init(velocidade_tick_us);

    while (true) {
        // Leitura dos sensores touch (sempre ativa para permitir pontuar, e no Modo Normal aciona o buzzer)
        for (int c = 0; c < 4; c++) {
            bool toque_atual = touch_read(touch_pins[c]);
            if (toque_atual && !toque_anterior[c]) {
                for (size_t n = 0; n < total_notas; n++) {
                    if (partitura[n].corda == c && !julgada[n]) {
                        if (pos_y[n] >= JANELA_MIN && pos_y[n] <= JANELA_MAX) {
                            pontuacao += 10;
                            julgada[n] = true;
                            acertada[n] = true;

                            if (!sandbox) {
                                buzzer_tocar_nota(partitura[n].freq);
                                ticks_buzzer_restantes = partitura[n].duracao_ticks;
                            }

                            gpio_put(LED_RGB_G, 1);
                            gpio_put(LED_RGB_R, 0);
                            break;
                        }
                    }
                }
            }
            toque_anterior[c] = toque_atual;
        }

        if (tick_flag) {
            tick_flag = false;

            if (ticks_buzzer_restantes > 0) {
                ticks_buzzer_restantes--;
                if (ticks_buzzer_restantes == 0) {
                    buzzer_parar();
                    gpio_put(LED_RGB_G, 0);
                }
            } else {
                gpio_put(LED_RGB_G, 0);
            }
            gpio_put(LED_RGB_R, 0);

            bool todas_finalizadas = true;

            for (size_t n = 0; n < total_notas; n++) {
                if (ticks_decorridos >= partitura[n].tick_disparo) {
                    if (pos_y[n] < 128) {
                        if (pos_y[n] == -1) pos_y[n] = 0;
                        else pos_y[n] += PASSO_QUEDA;

                        // No Modo Sandbox, a música toca sozinha quando a nota cruza Y_ALVO
                        if (sandbox && pos_y[n] == Y_ALVO) {
                            buzzer_tocar_nota(partitura[n].freq);
                            ticks_buzzer_restantes = partitura[n].duracao_ticks;
                            gpio_put(LED_RGB_G, 1);
                        }

                        if (pos_y[n] > JANELA_MAX && !julgada[n]) {
                            julgada[n] = true;
                            if (!sandbox) {
                                gpio_put(LED_RGB_R, 1);
                            }
                        }
                    }
                }

                if (pos_y[n] < 128) {
                    todas_finalizadas = false;
                }
            }

            desenhar_base_guitarra();

            for (size_t n = 0; n < total_notas; n++) {
                if (pos_y[n] >= 0 && pos_y[n] <= 124 && !acertada[n]) {
                    uint8_t c = partitura[n].corda;
                    sh1107_draw_char(corda_x[c] - 2, pos_y[n], 'X', 1);
                }
            }

            sh1107_show();
            ticks_decorridos++;

            if (todas_finalizadas && ticks_buzzer_restantes == 0) {
                break;
            }
        }
    }

    buzzer_parar();
    gpio_put(LED_RGB_R, 0);
    gpio_put(LED_RGB_G, 0);
    timer_baixo_nivel_stop();
}

// ============================================================
// CONFIGURAÇÃO E LAÇO DA MEF
// ============================================================
void aguardar_soltar_entrada(void) {
    sleep_ms(50);
    while (entrada_inicio_pressionada()) {
        tight_loop_contents();
    }
    sleep_ms(50);
}

void configuracao(void) {
    bitdoglab_init_hardware();
    sh1107_init();
    recorde = recorde_carregar();
}

int main(void) {
    configuracao();

    adc_init();
    adc_gpio_init(26); // VRy (Vertical) do Joystick KY023 - Canal 0
    adc_gpio_init(27); // VRx (Horizontal) do Joystick KY023 - Canal 1

    while (true) {
        switch (estado_mef) {
            case ESTADO_TELA_INICIAL:
            {
                bool exibir_aviso = true;
                int contador_pisca = 0;
                desenhar_tela_inicial(exibir_aviso);

                while (!entrada_inicio_pressionada()) {
                    sleep_ms(25);
                    contador_pisca++;
                    if (contador_pisca >= 16) { // Alterna a cada ~400 ms
                        contador_pisca = 0;
                        exibir_aviso = !exibir_aviso;
                        desenhar_tela_inicial(exibir_aviso);
                    }
                }

                aguardar_soltar_entrada();
                estado_mef = ESTADO_MENU_PRINCIPAL;
                break;
            }

            case ESTADO_MENU_PRINCIPAL:
            {
                bool confirmou_menu = false;

                while (!confirmou_menu) {
                    desenhar_menu_principal();

                    adc_select_input(0); // Canal 0 = VRy (Vertical)
                    uint16_t raw_y = adc_read();

                    if (raw_y < 1000) {
                        menu_selecionado = (menu_selecionado - 1 + TOTAL_ITENS_MENU) % TOTAL_ITENS_MENU;
                        sleep_ms(220);
                    } else if (raw_y > 3000) {
                        menu_selecionado = (menu_selecionado + 1) % TOTAL_ITENS_MENU;
                        sleep_ms(220);
                    }

                    if (entrada_inicio_pressionada()) {
                        aguardar_soltar_entrada();
                        confirmou_menu = true;
                    }
                    sleep_ms(40);
                }

                if (menu_selecionado == 0) {
                    modo_sandbox = false;
                    estado_mef = ESTADO_SELECAO_FASE;
                } else if (menu_selecionado == 1) {
                    modo_sandbox = true;
                    estado_mef = ESTADO_SELECAO_FASE;
                } else {
                    estado_mef = ESTADO_OPCOES;
                }
                break;
            }

            case ESTADO_OPCOES:
            {
                uint8_t volume_Original = buzzer_get_volume();
                uint8_t volume_temp = volume_Original;
                int foco_opcoes = 0; // 0 = Barra de Volume | 1 = Botão Salvar
                bool salvou = false;

                while (!salvou) {
                    desenhar_tela_opcoes(volume_temp, foco_opcoes);

                    adc_select_input(0);
                    uint16_t raw_y = adc_read();
                    adc_select_input(1);
                    uint16_t raw_x = adc_read();

                    // Movimento vertical: alterna entre a barra de volume (0) e a opção SALVAR (1)
                    if (raw_y > 3000 && foco_opcoes == 0) {
                        foco_opcoes = 1;
                        sleep_ms(220);
                    } else if (raw_y < 1000 && foco_opcoes == 1) {
                        foco_opcoes = 0;
                        sleep_ms(220);
                    }
                    // Movimento horizontal na barra de volume: ajusta de 10 em 10%
                    else if (foco_opcoes == 0) {
                        if (raw_x > 3000 && volume_temp >= 10) { // Esquerda diminui
                            volume_temp -= 10;
                            buzzer_set_volume(volume_temp);
                            buzzer_tocar_nota(NOTA_LA4);
                            sleep_ms(60);
                            buzzer_parar();
                            sleep_ms(140);
                        } else if (raw_x < 1000 && volume_temp <= 90) { // Direita aumenta
                            volume_temp += 10;
                            buzzer_set_volume(volume_temp);
                            buzzer_tocar_nota(NOTA_LA4);
                            sleep_ms(60);
                            buzzer_parar();
                            sleep_ms(140);
                        }
                    }

                    // Ao apertar qualquer botão sobre a opção SALVAR, aplica o volume e volta ao menu
                    if (foco_opcoes == 1 && entrada_inicio_pressionada()) {
                        aguardar_soltar_entrada();
                        buzzer_set_volume(volume_temp);
                        salvou = true;
                    }
                    sleep_ms(40);
                }

                estado_mef = ESTADO_MENU_PRINCIPAL;
                break;
            }

            case ESTADO_SELECAO_FASE:
            {
                bool selecionou = false;

                while (!selecionou) {
                    desenhar_tela_selecao();

                    adc_select_input(0);
                    uint16_t raw_y = adc_read();

                    adc_select_input(1);
                    uint16_t raw_x = adc_read();

                    int total_paginas = (TOTAL_FASES + 2) / 3;
                    int pagina = fase_selecionada / 3;
                    int linha  = fase_selecionada % 3;

                    if (raw_y < 1000) {
                        linha = (linha - 1 + 3) % 3;
                        fase_selecionada = (pagina * 3) + linha;
                        if (fase_selecionada >= TOTAL_FASES) {
                            fase_selecionada = TOTAL_FASES - 1;
                        }
                        sleep_ms(250);
                    } else if (raw_y > 3000) {
                        linha = (linha + 1) % 3;
                        fase_selecionada = (pagina * 3) + linha;
                        if (fase_selecionada >= TOTAL_FASES) {
                            fase_selecionada = pagina * 3;
                        }
                        sleep_ms(250);
                    } else if (raw_x > 3000) {
                        pagina = (pagina - 1 + total_paginas) % total_paginas;
                        fase_selecionada = (pagina * 3) + linha;
                        if (fase_selecionada >= TOTAL_FASES) {
                            fase_selecionada = TOTAL_FASES - 1;
                        }
                        sleep_ms(250);
                    } else if (raw_x < 1000) {
                        pagina = (pagina + 1) % total_paginas;
                        fase_selecionada = (pagina * 3) + linha;
                        if (fase_selecionada >= TOTAL_FASES) {
                            fase_selecionada = TOTAL_FASES - 1;
                        }
                        sleep_ms(250);
                    }

                    if (entrada_inicio_pressionada()) {
                        aguardar_soltar_entrada();
                        selecionou = true;
                    }
                    sleep_ms(50);
                }

                pontuacao = 0;
                novo_recorde = false;
                estado_mef = ESTADO_TELA_LOAD;
                break;
            }

            case ESTADO_TELA_LOAD:
                for (int s = 3; s > 0; s--) {
                    desenhar_tela_load(s);
                    buzzer_tocar_nota(440);
                    sleep_ms(100);
                    buzzer_parar();
                    sleep_ms(900);
                }
                estado_mef = ESTADO_TELA_JOGO;
                break;

            case ESTADO_TELA_JOGO:
                executar_jogo(
                    fases[fase_selecionada].partitura,
                    fases[fase_selecionada].total_notas,
                    fases[fase_selecionada].velocidade_tick_us,
                    modo_sandbox
                );

                if (pontuacao > recorde) {
                    recorde = pontuacao;
                    novo_recorde = true;
                    recorde_salvar(recorde);
                }
                estado_mef = ESTADO_TELA_PONTUACAO;
                break;

            case ESTADO_TELA_PONTUACAO:
                desenhar_tela_pontuacao();
                sleep_ms(4000);
                estado_mef = ESTADO_MENU_PRINCIPAL;
                break;
        }
    }

    return 0;
}