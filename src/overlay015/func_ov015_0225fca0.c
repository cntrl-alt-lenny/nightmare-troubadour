#include "game/ov015_shared.h"
#include "game/shared_scene.h"
#include "game/main_shared.h"

typedef struct {
    char pad0[4];
    unsigned int unk4;
    char pad8[8];
    unsigned char unk10;
} Struct_020192dc;

extern Ov015Work data_ov015_0226a4a8;

extern int func_ov000_021c384c(void);
extern int func_ov000_021c383c(void);
extern Main_020192dc *func_020192dc(void);
extern void func_ov015_022604d8(int value);
extern int func_ov015_022646f4(void);
extern void func_ov015_0226029c(int id);
extern void func_ov015_0226171c(int value);
extern void func_02018e18(int id, int x, int y);

void func_ov015_0225fca0(void) {
    Ov015Work *work = &data_ov015_0226a4a8;

    switch (func_ov000_021c384c()) {
    case 1:
        func_ov015_022604d8(6);
        gSharedState.extraFrames = func_ov000_021c383c();
        break;
    case 2:
        func_ov015_022604d8(8);
        break;
    case 8:
        func_ov015_022604d8(6);
        gSharedState.version = 1;
        gSharedState.extraFrames = -1;
        break;
    case 0x10:
        func_ov015_022604d8(6);
        gSharedState.version = 2;
        gSharedState.extraFrames = -1;
        break;
    case 0x80:
        func_ov015_022604d8(6);
        gSharedState.version = 3;
        gSharedState.extraFrames = -1;
        break;
    case 0x20:
        func_ov015_022604d8(6);
        gSharedState.version = 4;
        gSharedState.extraFrames = -1;
        break;
    case 0x40:
        func_ov015_022604d8(6);
        gSharedState.version = 5;
        gSharedState.extraFrames = -1;
        break;
    case 0x400:
        func_ov015_022604d8(6);
        gSharedState.version = 10;
        gSharedState.extraFrames = -1;
        break;
    case 0x800:
        func_ov015_022604d8(6);
        gSharedState.version = 11;
        gSharedState.extraFrames = -1;
        break;
    default:
        switch (((Struct_020192dc *)func_020192dc())->unk4) {
        case 1:
            func_ov015_022604d8(6);
            gSharedState.extraFrames = ((Struct_020192dc *)func_020192dc())->unk10;
            break;
        case 2:
            func_ov015_022604d8(8);
            break;
        case 8:
            func_ov015_022604d8(6);
            gSharedState.version = 1;
            gSharedState.extraFrames = -1;
            break;
        case 0x10:
            func_ov015_022604d8(6);
            gSharedState.version = 2;
            gSharedState.extraFrames = -1;
            break;
        case 0x20:
            func_ov015_022604d8(6);
            gSharedState.version = 4;
            gSharedState.extraFrames = -1;
            break;
        case 0x40:
            func_ov015_022604d8(6);
            gSharedState.version = 5;
            gSharedState.extraFrames = -1;
            break;
        case 0x400:
            func_ov015_022604d8(6);
            gSharedState.version = 10;
            gSharedState.extraFrames = -1;
            break;
        case 0x800:
            func_ov015_022604d8(6);
            gSharedState.version = 11;
            gSharedState.extraFrames = -1;
            break;
        default:
            func_ov015_0226029c(func_ov015_022646f4());
            func_ov015_0226171c(7);
            break;
        }
        break;
    }
    func_02018e18(0, work->unk1450, work->unk1454);
}
