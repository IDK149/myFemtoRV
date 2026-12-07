#ifndef AUX_DISPLAY_H
#define AUX_DISPLAY_H

#include <stdint.h>

#include "font3x5.h"

/* Pantallas auxiliares de cada cara de la consola: matrices LED de 32 x 8,
 * de un solo color (cada LED esta prendido o apagado).
 *
 *   AUX_INFO   (auxiliar 1): la MAX7219 del HUD. Nivel, vidas o los dibujos
 *              de los jugadores, segun el juego.
 *   AUX_SCORES (auxiliar 2): los puntajes.
 *
 * Todavia no hay hardware para ellas en el SoC ni en el simulador, asi que
 * AUX_PIXEL no hace nada y los juegos tambien muestran el puntaje en la
 * pantalla principal (como Pong). Cuando el equipo de pantallas entregue el
 * driver, solo se cambia AUX_PIXEL; los juegos ya dibujan aqui lo suyo. */

#define AUX_INFO 0
#define AUX_SCORES 1
#define AUX_W 32
#define AUX_H 8

/* Pendiente: driver de la matriz MAX7219. */
#define AUX_PIXEL(screen, x, y, on)                                            \
  ((void)(screen), (void)(x), (void)(y), (void)(on))

static inline void aux_pixel(uint8_t screen, int x, int y, uint8_t on) {
  if (x < 0 || y < 0 || x >= AUX_W || y >= AUX_H)
    return;
  AUX_PIXEL(screen, (uint8_t)x, (uint8_t)y, on);
}

static inline void aux_clear(uint8_t screen) {
  for (int y = 0; y < AUX_H; y++)
    for (int x = 0; x < AUX_W; x++)
      aux_pixel(screen, x, y, 0);
}

/* Dibujo de 8x8 (un modulo de la MAX7219): un byte por fila, el bit 7 es la
 * columna izquierda. */
static inline void aux_icon(uint8_t screen, int x, int y,
                            const uint8_t rows[8]) {
  for (int row = 0; row < 8; row++)
    for (int col = 0; col < 8; col++)
      aux_pixel(screen, x + col, y + row, (rows[row] >> (7 - col)) & 1);
}

/* Texto con la fuente 3x5; su ultimo pixel queda en la columna right. */
static inline void aux_text_right(uint8_t screen, int right, int y,
                                  const char *text) {
  int x = right + 1 - font3x5_width(text);
  for (; *text; text++, x += FONT3X5_W + 1) {
    const uint8_t *rows = font3x5_glyph(*text);
    if (!rows)
      continue;
    for (int row = 0; row < FONT3X5_H; row++)
      for (int col = 0; col < FONT3X5_W; col++)
        if (rows[row] & (4 >> col))
          aux_pixel(screen, x + col, y + row, 1);
  }
}

/* Dibujos comunes para AUX_INFO. */
static const uint8_t aux_icon_best[8] = { /* trofeo: record */
    0x7E, 0xFF, 0xBD, 0x7E, 0x3C, 0x18, 0x18, 0x3C};
static const uint8_t aux_icon_lost[8] = { /* X: jugador fuera */
    0xC3, 0xE7, 0x7E, 0x3C, 0x3C, 0x7E, 0xE7, 0xC3};

#endif
