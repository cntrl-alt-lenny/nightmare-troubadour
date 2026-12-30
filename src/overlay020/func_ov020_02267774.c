typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 visible : 1;
    u16 unk15 : 1;
} Ov020Cursor;

typedef struct {
    char pad0[0xa8];
    int first;
    char padAC[0xcc - 0xac];
} Ov020HandView;

typedef struct {
    char pad0[0x3e0];
    Ov020HandView hands[2];
    char pad578[0x588 - 0x578];
    u32 selectable[2];
    Ov020Cursor cursor;
} Ov020BoardMarkers;

typedef struct {
    int randomSeed;
    int localPlayer;
} Ov020DuelInfo;

typedef struct Unk_022834ac Unk_022834ac;

extern Ov020DuelInfo gOv020_DuelInfo;
extern Unk_022834ac data_ov020_022834ac;
extern int func_ov020_0226ac50(Unk_022834ac *menu);

int func_ov020_02267774(Ov020BoardMarkers *self) {
    Ov020Cursor *cursor = &self->cursor;

    if (cursor->area <= 10) {
        return (self->selectable[cursor->player] >> cursor->area) & 1;
    }
    if (cursor->area == 11) {
        return (self->selectable[cursor->player] >>
                (cursor->index - self->hands[cursor->player].first + 16)) & 1;
    }
    if (cursor->player == gOv020_DuelInfo.localPlayer && cursor->area == 13) {
        return func_ov020_0226ac50(&data_ov020_022834ac);
    }
    return 0;
}
