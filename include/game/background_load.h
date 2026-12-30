#ifndef GAME_BACKGROUND_LOAD_H_
#define GAME_BACKGROUND_LOAD_H_

typedef struct {
    unsigned short x, y;
} GraphicsMapArea;

/* A request to load backgrounds, sprites and palettes. */
typedef struct GraphicsLoadRequest {
    void *file;
    char *spriteData;
    union {
        int map;                    /* 0: that of the layer; -1: none */
        void *mapBuffer;
        unsigned short *tileMap;
    };
    int tileOffset;                 /* in the memory of the layer */
    short paletteOffset;            /* -1: no palette */
    unsigned short spriteCount;
    union {
        unsigned short flags;
        struct {
            unsigned short layer : 4;
            unsigned short useExtendedPalette : 1;
            unsigned short format : 2, subformat : 2;
            unsigned short largePalette : 1, priority : 2, unk14 : 4;
        };
    };
    unsigned short mapWidth : 7, mapHeight : 7;
    unsigned short useArea : 1;                /* only the part of the map given below */
    unsigned short skipTiles : 1;
    struct {
        unsigned int x : 7, y : 7;       /* tiles */
        int extendedSlot : 3;       /* -1 skips the palette */
        unsigned int unk18 : 7, objectMode : 2, : 1, : 5;
    };
    int paletteBytes;           /* 0x1c: zero uses the whole palette */
    union {
        GraphicsMapArea area;
        struct {
            unsigned short left : 8;
            unsigned short top : 8;
            unsigned short right : 8;
            unsigned short bottom : 8;
        };
    };
} GraphicsLoadRequest;                   /* 0x24 bytes */

extern int func_0201bafc(GraphicsLoadRequest *load);             /* clears a request */
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);

#endif
