#ifndef GAME_SPRITE_PALETTE_H_
#define GAME_SPRITE_PALETTE_H_

typedef struct SpritePalette {
    char unk00[0xc];
    union {
        unsigned int dataOffset; /* from the start of the palette block */
        void *data;
    };
} SpritePalette;
typedef struct SpritePaletteLocation {
    int unk00, unk04;
    int location[3];
} SpritePaletteLocation;

#endif
