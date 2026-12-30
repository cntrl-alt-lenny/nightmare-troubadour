typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} Ov020CardWord;

typedef struct {
    u16 command;
    u16 a;
    u16 b;
    u16 c;
    u8 pad8[0x80c - 0x8];
    int active;
    int step;
    int unk814;
    Ov020CardWord card;
} UnkCommandQueue;

typedef struct {
    u32 unk0;
    u8 pad4[0x7cc - 0x4];
} Unk_Player;

typedef union {
    u16 raw;
    struct {
        u16 player : 1;
        u16 area : 5;
        u16 index : 8;
        u16 faceUp : 1;
        u16 battlePosition : 1;
    } location;
} Ov020Selection;

extern UnkCommandQueue gOv020_CommandQueue;
extern Unk_Player data_ov020_02281060[];
extern Ov020CardWord data_ov020_02281048;

extern Ov020CardWord *Ov020_GetCardWord(int player, int area, int index);
extern void func_ov020_021be670(Ov020CardWord *dst, const Ov020CardWord *src);
extern int Card_IsRitualMonster(int id);
extern void func_ov020_021c4e9c(int player, int area, int index);
extern void func_ov020_021c4d74(int player, int area, int value, Ov020CardWord *card);
extern int Ov020_StartScreenCommand(int kind, int a, int b, int c);

void func_ov020_021d0568(void) {
    Ov020Selection source;
    Ov020Selection dest;
    int player = (gOv020_CommandQueue.command & 0x8000) ? 1 : 0;

    if (gOv020_CommandQueue.step != 0) {
        return;
    }
    if (data_ov020_02281060[player & 1].unk0 != 0) {
        func_ov020_021be670(&data_ov020_02281048,
                Ov020_GetCardWord(player, 14, data_ov020_02281060[player & 1].unk0 - 1));
        source.location.player = (u16)player;
        source.location.area = 14;
        source.location.index = (u16)(data_ov020_02281060[player & 1].unk0 - 1);
        source.location.battlePosition = 0;
        source.location.faceUp = 1;
        dest.location.player = (u16)player;
        dest.location.area = (u16)(Card_IsRitualMonster(gOv020_CommandQueue.card.id) ? 12 : 13);
        dest.location.index = 0;
        dest.location.battlePosition = 0;
        dest.location.faceUp = 0;
        func_ov020_021c4e9c(player, 14, data_ov020_02281060[player & 1].unk0 - 1);
        func_ov020_021c4d74(dest.location.player, dest.location.area, dest.location.index,
                &data_ov020_02281048);
        Ov020_StartScreenCommand(24, gOv020_CommandQueue.card.id, source.raw, dest.raw);
    } else {
        gOv020_CommandQueue.active = 0;
    }
}
