#ifndef GAME_GLYPH_TILES_H_
#define GAME_GLYPH_TILES_H_

#include "game/types.h"

/* Eight rows of eight pixels at four or eight bits per pixel. */
typedef struct GlyphTile4 { unsigned int rows[8]; } GlyphTile4;
typedef struct GlyphTile8 { unsigned int rows[16]; } GlyphTile8;

extern void Text_BlitOutlineMask(u32 src, int x, int y, int size, int tilesPerRow, GlyphTile4 *dst,
    int rowBytes);

#endif
