typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov020BoardLocation;

typedef union {
    Ov020BoardLocation bits;
    u16 raw;
} Ov020LocationWord;

typedef struct {
    u16 active;
    u16 unk2_0 : 1;
    u16 area : 5;
    u16 unk2_6 : 10;
    char pad4[0x28];
    int actions[5];
    int unk40[5];
    int unk54[5];
    int unk68;
    int unk6c;
    int unk70;
} Ov020ActionMenu;

typedef struct {
    char pad0[0x90];
    Ov020LocationWord unk90;
} Unk_022833c4;

typedef struct {
    char pad0[0xa4];
    int unkA4;
} Unk_02282ac8;

typedef struct SoundEntry SoundEntry;

extern Unk_022833c4 data_ov020_022833c4;
extern Unk_02282ac8 data_ov020_02282ac8;
extern int func_ov020_0226ac50(unsigned short *active);
extern void func_ov020_0222c098(int player, int slot, int index, int action);
extern void Ov020_SetCardTextView(int view);
extern void func_ov020_0226a980(Ov020ActionMenu *menu, int active);
extern SoundEntry *Sound_PlayEffect(u32 id, int slot, int value, int flags);

void func_ov020_0226a8dc(Ov020ActionMenu *menu) {
    int isDraw = func_ov020_0226ac50(&menu->active);
    Ov020LocationWord cursor;
    int action;

    cursor.raw = data_ov020_022833c4.unk90.raw;
    action = isDraw ? 12 : 11;
    func_ov020_0222c098(cursor.bits.player, cursor.bits.area, cursor.bits.index, action);
    if (data_ov020_02282ac8.unkA4 != 0) {
        Ov020_SetCardTextView(0);
    }
    func_ov020_0226a980(menu, 0);
    if (isDraw == 0) {
        Sound_PlayEffect(0x3a, -1, 0, 1);
    }
}
