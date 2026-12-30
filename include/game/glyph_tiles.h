#ifndef GAME_GLYPH_TILES_H_
#define GAME_GLYPH_TILES_H_

#include "game/types.h"

/* Eight rows of eight pixels at four or eight bits per pixel. */
typedef struct GlyphTile4 { unsigned int rows[8]; } GlyphTile4;
typedef struct GlyphTile8 { unsigned int rows[16]; } GlyphTile8;

extern void Text_BlitOutlineMask(const u8 *src, int x, int y, int size, int tilesPerRow, GlyphTile4 *dst,
    int rowBytes);

void func_0200366c(const char *src, int x, int y, int size, int tilesPerRow, u32 *dst, u32 rowBytes);

void func_02003c38(const void *glyph, int x, int y, int size, int tilesPerRow, u32 *dst, int rowBytes);

void func_02004644(const char *src, int x, int y, int size, int width, u32 *dst, u32 rowBytes);

void func_02004ba8(const u8 *src, int x, int y, int size, u32 paletteIndex,
                   int tilesPerRow, GlyphTile8 *dst, u32 rowBytes);

void func_020052d8(const u8 *src, int x, int y, int size, int tilesPerRow,
        GlyphTile4 *dst, u32 rowBytes);

void func_02005618(const u8 *glyph, int x, int y, int size, int tilesPerRow,
        GlyphTile4 *dst, u32 rowBytes);

#endif
