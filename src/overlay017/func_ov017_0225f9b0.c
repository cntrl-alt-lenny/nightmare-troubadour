#include "game/main_shared.h"
#include "game/ov017_shared.h"
#include "game/scene2d.h"

extern Ov017_02260770 data_ov017_02260770;
extern HeapInfo data_02096f64;
extern const char data_ov017_02260690[];

extern char *func_02026d90(int arg0);
extern char *func_02026d68(int arg0);
extern char *func_020059d0(TextState *text);
extern void func_02007320(void *p);
extern void NNS_FndFreeToExpHeap(char *heap, int p);
extern char *func_ov000_021c2c00(char *text);
extern void func_02000c10(TextState *text, int value, const char *format, char *tiles, int x, int y, int size);

void func_ov017_0225f9b0(int flags, int first, int selected, int keep) {
    Ov017_02260770 *state = &data_ov017_02260770;
    int count;
    int i;

    if (flags & 1) {
        char *string = func_02026d90(state->unk25c[selected - 1].unk4);
        TextState *text = &state->unk3a0;

        if (selected != 0) {
            char *tiles = Vram_GetSubBg1TileBase() + 0x20;

            Text_Draw(text, string, tiles, 4, 2, 12);
        }
    }
    if (flags & 2) {
        Ov017_02260770Part25C *entry = &state->unk25c[selected - 1];
        char *source = func_02026d68(entry->unk4);
        TextState *text = &state->unk3d8;

        if (selected != 0) {
            char *tiles = Vram_GetSubBg1TileBase() + 0x620;
            char *string;

            if (keep && !Text_IsFinished(text)) {
                string = func_020059d0(text);
            } else {
                char *old = entry->unk0;

                if (old != 0) {
                    func_02007320(old);
                    NNS_FndFreeToExpHeap((char *)data_02096f64.unk2c, (int)old);
                }
                entry->unk0 = func_ov000_021c2c00(source);
                string = entry->unk0;
            }
            if (string != 0) {
                Text_Draw(text, string, tiles, 0, 0, 12);
            }
            if (!Text_IsFinished(text)) {
                state->unk47c_16 = 1;
            }
        }
    }
    count = state->unk47c_8 >= 6 ? 6 : state->unk47c_8;
    if (flags & 4) {
        char *tiles;
        TextState *text = &state->unk40c;

        tiles = G2_GetBG1CharPtr() + 0x3c20;
        for (i = 0; i < count; i++) {
            func_02000c10(text, first + i + 1, data_ov017_02260690, tiles, 0, i * 20 + 2, 8);
        }
    }
    if (flags & 8) {
        char *tiles;
        TextState *text = &state->unk440;

        tiles = G2_GetBG1CharPtr() + 0x4620;
        for (i = 0; i < count; i++) {
            Text_Draw(text, func_02026d90(state->unk25c[first + i].unk4), tiles, 0, i * 20, 12);
        }
    }
}
