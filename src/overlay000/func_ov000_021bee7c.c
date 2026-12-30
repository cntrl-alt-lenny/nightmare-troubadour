#include "game/ov000_shared.h"

typedef struct {
    u32 unk0_0 : 8;
    u32 unk0_8 : 4;
    u32 unk0_12 : 1;
} TransitionFlags;

extern void Ov000_HidePlanes(int screen, int planes);
extern u16 *Layer_GetMap(int layer);
extern void func_ov000_021bf924(int from, int to);
extern void func_ov000_021bf720(void);
extern void func_ov000_021b7d58(int screen, int planes);
extern void Ov000_AddBrightPlanes(int screen, int planes);
extern void Ov000_SetBrightness(int screen, int brightness);
extern void func_ov000_021bea84(void);
extern void func_ov000_021bfc10(void);
extern const short gSinCosTable[];
extern int data_ov000_0225cf38;

void func_ov000_021bee7c(void) {
    Ov000_0225cf3c *bg = &data_ov000_0225cf3c;
    int mode = bg->unk14_0;
    int frame = bg->unk14_4;

    if (bg->unk1c) {
        int remaining = bg->unk1c - 4;
        int progress, y, x;
        u16 *map;
        if (remaining < 0)
            remaining = 0;
        if (((TransitionFlags *)&bg->unk1c)->unk0_12) {
            if ((((TransitionFlags *)&bg->unk1c)->unk0_12) == 1 && remaining == 0)
                Ov000_HidePlanes(1, 4);
        }
        progress = (gSinCosTable[2 * ((remaining * 0x4000 / 255) >> 4) + 1] * 255) >> 12;
        if (((TransitionFlags *)&bg->unk1c)->unk0_12)
            progress = 255 - progress;
        map = Layer_GetMap(7);
        switch (((TransitionFlags *)&bg->unk1c)->unk0_8) {
        case 0: {
            int limit = progress * 40 / 255;
            for (y = 0; y < 24; y++) {
                for (x = 0; x < 32; x++) {
                    *map = 0x7000 | ((limit - x > 0 ? limit - x : 0) < 8 ? (limit - x > 0 ? limit - x : 0) : 8);
                    map++;
                }
            }
            break;
        }
        case 1: {
            int limit = progress * 20 / 255;
            for (y = 0; y < 12; y++) {
                for (x = 0; x < 32; x++) {
                    map[x + y * 32] = 0x7800 | ((limit - y > 0 ? limit - y : 0) < 8 ? (limit - y > 0 ? limit - y : 0) : 8);
                    map[x + (23 - y) * 32] = 0x7000 | ((limit - y > 0 ? limit - y : 0) < 8 ? (limit - y > 0 ? limit - y : 0) : 8);
                }
            }
            break;
        }
        case 2: {
            int limit = progress * 20 / 255;
            for (y = 0; y < 12; y++) {
                for (x = 0; x < 32; x++) {
                    map[x + (11 - y) * 32] = 0x7000 | ((limit - y > 0 ? limit - y : 0) < 8 ? (limit - y > 0 ? limit - y : 0) : 8);
                    map[x + (12 + y) * 32] = 0x7000 | ((limit - y > 0 ? limit - y : 0) < 8 ? (limit - y > 0 ? limit - y : 0) : 8);
                }
            }
            break;
        }
        case 3:
            {
                int limit;
                int reverse = ((TransitionFlags *)&bg->unk1c)->unk0_12;
                int tile;
                if (progress < 128) {
                    tile = 1 - (reverse > 0 ? 1 : 0);
                    limit = progress / 2;
                } else {
                    tile = 2 - (reverse > 0 ? 1 : 0);
                    limit = (progress - 128) / 2;
                }
                for (y = 0; y < 24; y++) {
                    for (x = 0; x < 32; x++) {
                        int draw = 0;
                        if (reverse > 0) {
                            if (limit - x - y <= 0)
                                draw = 1;
                        } else {
                            if ((limit - x - y > 0 ? limit - x - y : 0) > 0)
                                draw = 1;
                        }
                        if (draw) {
                            u16 entry = tile | 0x7000;
                            map[x + y * 32] = entry;
                            map[(23 - y) * 32 + 31 - x] = entry;
                        }
                    }
                }
                break;
            }
        case 4:
            {
                int limit;
                int reverse = ((TransitionFlags *)&bg->unk1c)->unk0_12;
                int tile;
                if (progress < 128) {
                    tile = 1 - (reverse > 0 ? 1 : 0);
                    limit = progress / 2;
                } else {
                    tile = 2 - (reverse > 0 ? 1 : 0);
                    limit = (progress - 128) / 2;
                }
                for (y = 0; y < 12; y++) {
                    for (x = 0; x < 32; x++) {
                        int draw = 0;
                        if (reverse > 0) {
                            if (limit - x - y <= 0)
                                draw = 1;
                        } else {
                            if ((limit - x - y > 0 ? limit - x - y : 0) > 0)
                                draw = 1;
                        }
                        if (draw) {
                            u16 entry = tile | 0x7000;
                            map[x + y * 32] = entry;
                            map[(23 - y) * 32 + 31 - x] = entry;
                        }
                    }
                }
                break;
            }
        }
        bg->unk1c = remaining;
    }

    switch (bg->unk18_0) {
    case 2:
        func_ov000_021bf924(18, -72);
    case 1:
        *(volatile u32 *)0x04001014 = (-data_ov000_0225cf38 >> 3) & 0x1ff;
        data_ov000_0225cf38++;
        break;
    case 3:
        func_ov000_021bf720();
        break;
    case 0:
    case 4:
        break;
    }

    switch (bg->unk14_0) {
    case 1:
        frame += 4;
        if (frame > 255)
            frame = 255;
        if (frame < 32) {
            int sine = gSinCosTable[2 * ((frame * 0x4000 / 32) >> 4)];
            int offset = (-32 * sine >> 12) & 0x1ff;
            *(volatile u32 *)0x04001010 = offset;
            *(volatile u32 *)0x04001014 = offset;
            func_ov000_021b7d58(1, 31);
            Ov000_AddBrightPlanes(1, 35);
            Ov000_SetBrightness(1, -(16 * sine >> 12));
        } else if (frame == 32) {
            bg->unk18_0 = 0;
            func_ov000_021bea84();
        } else if (frame > 64) {
            mode = 0;
        } else {
            int sine = gSinCosTable[2 * ((0x4000 - (frame - 32) * 0x4000 / 32) >> 4)];
            int offset = (32 * sine >> 12) & 0x1ff;
            *(volatile u32 *)0x04001010 = offset;
            *(volatile u32 *)0x04001014 = offset;
            Ov000_SetBrightness(1, -(16 * sine >> 12));
        }
        break;
    case 2:
        frame++;
        if (frame > 255)
            frame = 255;
        if (frame == 1) {
            func_ov000_021bfc10();
            bg->unk10 = 0;
        }
        if (frame == 32) {
            switch (bg->unk18_0) {
            case 1:
                bg->unk14_25 = 4;
                break;
            case 2:
                bg->unk14_25 = 5;
                break;
            }
            func_ov000_021bea84();
        }
        if (frame <= 32) {
            func_ov000_021b7d58(1, 63);
            Ov000_AddBrightPlanes(1, 35);
            Ov000_SetBrightness(1, 16 * (frame * 0x1000 / 32) >> 12);
        } else if (frame > 96) {
            mode = 0;
        } else {
            int sine;
            func_ov000_021b7d58(1, 63);
            Ov000_AddBrightPlanes(1, 35);
            sine = gSinCosTable[2 * (((frame - 32) * 0x4000 / 64) >> 4)];
            Ov000_SetBrightness(1, 16 * (0x1000 - sine) >> 12);
        }
        break;
    }

    bg->unk14_0 = (u8)mode;
    bg->unk14_4 = (u8)frame;
}
