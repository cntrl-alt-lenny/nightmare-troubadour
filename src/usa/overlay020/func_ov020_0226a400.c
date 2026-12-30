#include "../game/ov020_status.h"
#include "../game/ov020_duel_info.h"
#include "../game/ov020_oam.h"
#include "../game/ov020_player_types.h"
#include "../game/shared_scene.h"

typedef struct {
    int unk0[6];
} PhaseTiles;

extern PhaseTiles data_ov020_0227cff4;
extern OamManager data_ov020_02280734;
extern int NNS_G2dEntryOamManagerOam(void *object, const void *sprites, int count);
extern int func_ov020_021c7b50(int player);

void func_ov020_0226a400(Ov020DuelStatus *self) {
    Ov020StatusSprite sprite;
    int x, y, tile;
    int left, step, phase;
    unsigned int match;

    if (self->turnPlayer < 0) {
        return;
    }
    left = 70;
    y = 10;
    step = 20;
    phase = -1;
    if (self->playerScale > 192) {
        step = (self->playerScale - 192) * step / 64;
    } else if (self->playerScale > 128) {
        y = (self->playerScale - 128) / 2 - 23;
        step = 0;
    } else if (self->playerScale > 64) {
        y = 9 - (self->playerScale - 64) / 2;
        left = 170;
        step = 0;
    } else if (self->playerScale > 0) {
        step = (64 - self->playerScale) * step / 64;
        left = 70 + (20 - step) * 5;
    } else {
        phase = self->phase;
    }
    if (self->slide < 4) {
        y -= (4 - self->slide) * 8;
    }
    sprite.attr = 0x40002000;
    sprite.tile = 0;
    for (int i = 0; i <= 5; i++) {
        PhaseTiles tiles;
        tiles = data_ov020_0227cff4;

        if (phase != i) {
            tile = 0x3080 + tiles.unk0[i] * 256;
        } else {
            tile = 0x3580 + ((self->unk14 / 16) & 3) * 256;
        }
        x = left + i * step;
        sprite.attr = (sprite.attr & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
        sprite.tile = (sprite.tile & ~1023) | (tile / 32);
        NNS_G2dEntryOamManagerOam(&data_ov020_02280734, &sprite, 1);
    }
    y = 10 - (4 - self->slide) * 8;
    for (int i = 0; i < 2; i++) {
        x = i == (gOv020_DuelInfo.localPlayer ^ 1) ? 189 : 52;
        sprite.attr = (sprite.attr & 0xfe00ff00) | (y & 255) | ((x & 511) << 16);
        tile = (0x4680 + (func_ov020_021c7b50(i) == 0) * 256) / 32;
        sprite.tile = (sprite.tile & ~1023) | tile;
        NNS_G2dEntryOamManagerOam(&data_ov020_02280734, &sprite, 1);
    }
    match = gSharedState.duelType == 1 ? 1U : 0U;
    if (match) {
        sprite.attr &= 0x3fff3fff;
        for (int i = 0; i < 2; i++) {
            int wins;

            x = i == (gOv020_DuelInfo.localPlayer ^ 1) ? 189 : 52;
            wins = gSharedState.gamesWon[i];
            sprite.attr = (sprite.attr & 0xfe00ff00) | ((y + 16) & 255) | ((x & 511) << 16);
            sprite.tile = (sprite.tile & ~1023) | ((0x3980 + (i * 2 + (wins > i)) * 64) / 32);
            NNS_G2dEntryOamManagerOam(&data_ov020_02280734, &sprite, 1);
            sprite.attr = (sprite.attr & 0xfe00ff00) | ((y + 16) & 255) | (((x + 8) & 511) << 16);
            sprite.tile = (sprite.tile & ~1023) | ((0x3980 + (i * 2 + (wins > (i == 0))) * 64) / 32);
            NNS_G2dEntryOamManagerOam(&data_ov020_02280734, &sprite, 1);
        }
    }
    if (self->unk5c == 0 && gOv020_PlayerTypes[gOv020_DuelInfo.localPlayer] != 1 &&
            func_ov020_021c7b50(gOv020_DuelInfo.localPlayer) != 0) {
        int promptY = ((self->unk14 / 8) & 3) + 157;

        sprite.attr = (sprite.attr & 0x3fff3fff) | 0x80000000;
        sprite.tile = (sprite.tile & ~1023) | 0x244;
        sprite.attr = (sprite.attr & 0xfe00ff00) | (promptY & 255) | 0x700000;
        NNS_G2dEntryOamManagerOam(&data_ov020_02280734, &sprite, 1);
        sprite.attr = (sprite.attr & 0xfe00ff00) | (promptY & 255) | 0xd40000;
        NNS_G2dEntryOamManagerOam(&data_ov020_02280734, &sprite, 1);
        sprite.attr = (sprite.attr & 0xfe00ff00) | (promptY & 255) | 0xc0000;
        NNS_G2dEntryOamManagerOam(&data_ov020_02280734, &sprite, 1);
    }
    if (self->playerScale != 0) {
        return;
    }
    sprite.attr &= 0x3fff3fff;
    tile = 0x2980 + (self->turnPlayer == (gOv020_DuelInfo.localPlayer ^ 1)) * 64;
    sprite.tile = (sprite.tile & ~1023) | (tile / 32);
    for (int i = 0; i < 5; i++) {
        x = left + i * step + 16;
        sprite.attr = (sprite.attr & 0xfe00ff00) | ((y + 4) & 255) | ((x & 511) << 16);
        NNS_G2dEntryOamManagerOam(&data_ov020_02280734, &sprite, 1);
    }
    sprite.attr = (sprite.attr & 0x3fff3fff) | 0x4000;
    for (int i = 0; i <= 5; i++) {
        tile = 0x2a80 + (i + (self->phase == i) * 6) * 128;
        x = left + i * step;
        sprite.attr = (sprite.attr & 0xfe00ff00) | ((y + 16) & 255) | ((x & 511) << 16);
        sprite.tile = (sprite.tile & ~1023) | (tile / 32);
        NNS_G2dEntryOamManagerOam(&data_ov020_02280734, &sprite, 1);
    }
}
