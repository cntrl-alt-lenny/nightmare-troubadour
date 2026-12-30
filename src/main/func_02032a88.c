#include <nitro/io.h>
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    int unk0;
    int unk4;
    u16 unk8;
    u16 unka;
} SoundStreamChannel;

typedef struct {
    u32 unk0;
    u16 unk4;
    u16 unk6;
    SoundStreamChannel unk8[2];
} SoundStreamCursor;

typedef struct {
    u8 pad0[0x19];
    u8 unk19;
    u8 pad1a[6];
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2c;
    u32 unk30;
    u32 unk34;
    u32 unk38;
    u32 unk3c;
} SoundStreamHeader;

typedef struct StreamPlayer {
    u8 pad0[0x60];
    int unk60[2];
    u32 unk68;
    u8 pad6c[8];
    SoundStreamHeader *unk74;
    SoundStreamCursor *unk78;
    u8 pad7c[8];
    u8 *unk84;
    u8 pad88[0x28];
    u16 unkb0;
    u8 padb2[6];
    u16 unkb8;
    u8 padba[10];
} StreamPlayer;

extern void DC_InvalidateRange(void *p, unsigned int size);
extern int func_0202f708(int *pos, int offset, void *buf, int count);

int func_02032a88(StreamPlayer *player, int index) {
    u32 i;
    u32 block;
    u32 samples;
    u32 length;
    int last;
    u32 source;
    int *romBase;
    u32 blockOffset;
    SoundStreamCursor *cursor;
    SoundStreamCursor *cursors;
    void *buffers[2];

    cursors = player->unk78;
    buffers[0] = player->unk84 + (index << 9);
    buffers[1] = player->unk84 + 0x400 + (index << 9);
    block = cursors[index].unk0 / 1016;
    blockOffset = block * 1016;
    cursor = &cursors[index];
    romBase = &player->unk60[index];
    i = 0;
    do {
        if (block != cursor->unk8[i].unka) {
            samples = player->unk74->unk34;
            length = player->unk74->unk30;
            last = 0;
            if (block + 1 >= player->unk74->unk2c) {
                samples = player->unk74->unk3c;
                length = player->unk74->unk38;
                last = 1;
            }
            DC_InvalidateRange(buffers[i], 0x200);
            source = player->unk74->unk28 + player->unk68 + player->unkb8 * (block << 9);
            source += i * length;
            if (index == 0) {
                int lines = 0xc0 - REG_VCOUNT;

                if (lines > 0 && lines <= 10) {
                    return 0;
                }
            }
            if (func_0202f708(romBase, source, buffers[i], length) == 0) {
                return 0;
            }
            cursor->unk8[i].unk4 = blockOffset + samples;
            cursor->unk8[i].unka = block;
            if (last) {
                cursor->unk8[i].unk4 = player->unk74->unk20;
                if (player->unk74->unk19 == 0) {
                    cursor->unk8[i].unk4 = player->unk74->unk24;
                    player->unkb0 |= 2;
                }
            }
        }
        i++;
    } while (i < player->unkb8);
    return 1;
}
