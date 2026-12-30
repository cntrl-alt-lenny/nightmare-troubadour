#include "game/angle_tables.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

#define REG_BG2CNT_SUB (*(volatile u16 *)0x0400100c)
#define REG_BG3CNT_SUB (*(volatile u16 *)0x0400100e)

typedef struct {
    u8 pad0[0x98];
    u32 person : 8;
    u32 expression : 4;
    u32 layer : 5;
    u32 priority : 2;
    u32 order : 5;
    u32 extendedPalette : 1;
    u32 talking : 1;
    u32 blinking : 1;
    u32 shown : 1;
    u32 unk98_28 : 4;
    u32 unk9C;
} Portrait;

typedef struct {
    u8 pad0[0x4d0];
    Portrait unk4D0;
    u8 pad570[0xa0];
    u8 unk610[0x30];
    u32 unk640_0 : 1;
    u32 unk640_1 : 8;
    u32 unk640_9 : 8;
    u32 unk640_17 : 1;
    u32 unk640_18 : 4;
    u32 unk640_22 : 10;
    u8 unk644[0x580];
    u32 unkBC4_0 : 17;
    u32 unkBC4_17 : 8;
    u32 unkBC4_25 : 7;
} Unk0226ba90;

typedef struct {
    u8 unk0[40][3];
} Unk0226a2d4;

extern Unk0226ba90 data_ov015_0226ba90;
extern const Unk0226a2d4 data_ov015_0226a2d4;
extern u8 data_ov015_0226c0a0[];

extern int func_02018640(int arg0);
extern void Ov000_SetPortraitPosition(Portrait *portrait, int x, int y);
extern int func_020191d8(int arg0);
extern void func_ov000_021c1a74(Portrait *portrait, int person, int arg2);
extern void Ov000_SetExpression(Portrait *portrait, u32 expression);
extern int func_02018b28(int arg0);
extern int func_02013010(void);
extern void func_ov015_022681ec(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5);
extern void func_ov000_021b7c9c(int screen, int first, int second);
extern void func_ov000_021b7ce8(int screen, int first, int second);
extern void Ov000_SetBlendWeights(int screen, int first, int second);

void func_ov015_02266d8c(void) {
    Unk0226ba90 *work = &data_ov015_0226ba90;
    Unk0226a2d4 expressions = data_ov015_0226a2d4;
    int kind = func_02018640(data_ov015_0226c0a0[data_ov015_0226ba90.unkBC4_17]);
    int column = 0;
    int phase = data_ov015_0226ba90.unk640_18;
    int time;
    Portrait *portrait;

    if (phase == 0) {
        return;
    }
    switch (phase) {
    case 1:
        if (work->unk640_1 > 0x7f) {
            phase++;
        } else if (work->unk640_1 == 0) {
            work->unk640_1 = 0xff;
            phase++;
        }
        break;
    case 2:
        if (work->unk640_1 == 0) {
            phase = 0;
        }
        break;
    }

    portrait = &work->unk4D0;
    time = work->unk640_1 - 8;
    if (time < 0) {
        time = 0;
    }
    if (time > 0x80) {
        Ov000_SetPortraitPosition(portrait, gSinCosTable[((0xff - time) * 0x4000 / 128 >> 4) * 2] * -0xc0 - 0x40000, 0);
    } else if (time == 0x7f) {
        int person = work->unk610[work->unkBC4_17];
        int offset;
        int count;

        if (person != work->unk640_9) {
            if (func_020191d8(person) == 0) {
                func_ov000_021c1a74(portrait, person, 0x200);
                switch (kind) {
                case 0:
                case 1:
                case 2:
                    column = 0;
                    break;
                case 3:
                    column = 1;
                    break;
                case 4:
                case 5:
                    column = 2;
                    break;
                }
                Ov000_SetExpression(portrait, expressions.unk0[person - 1][column]);
                portrait->order = 0;
                portrait->shown = 1;
            } else {
                portrait->shown = 0;
            }
            work->unk640_9 = person;
        }
        offset = 0x200;
        work->unk640_17 ^= 1;
        if (work->unk640_17) {
            offset = 0x400;
        }
        count = func_02018b28(0);
        func_ov015_022681ec(work->unk640_17 + 7, 0, offset, count - 1, work->unk644[person - 1], func_02013010());
    } else {
        int first;
        int second;
        int weight;
        int layer;
        int left;

        left = 0x80 - time;
        layer = work->unk640_17;
        Ov000_SetPortraitPosition(portrait, gSinCosTable[(left * 0x4000 / 128 >> 4) * 2] * 0x80 - 0xc1000, 0);
        second = 1 << (!layer + 2);
        first = 1 << (layer + 2);
        func_ov000_021b7c9c(1, first, second);
        func_ov000_021b7ce8(1, second, first | 0x20);
        weight = left * 16 / 128;
        Ov000_SetBlendWeights(1, 0x10 - weight, weight);
        REG_BG2CNT_SUB = (REG_BG2CNT_SUB & ~3) | ((layer ^ 1) + 2);
        REG_BG3CNT_SUB = (REG_BG3CNT_SUB & ~3) | (layer + 2);
    }
    work->unk640_1 = (u8)time;
    work->unk640_18 = (u8)phase;
}
