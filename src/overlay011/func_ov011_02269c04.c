typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xd0];
    u32 unkD0 : 8;
    u32 unkD1 : 8;
    u32 unkD2_0 : 1;
    u32 unkD2_1 : 1;
    u32 unkD2_2 : 1;
    u32 unkD2_3 : 1;
    u8 padD4[8];
} Obj;

typedef struct {
    Obj unk0[4];
    u32 unk370_0 : 1;
    u32 unk370_1 : 4;
    u32 unk370_5 : 4;
    u32 unk370_9 : 12;
    u32 unk370_21 : 4;
    u32 unk370_25 : 7;
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
} UnkStruct_0227d0cc;

typedef struct {
    u8 pad0[0x44];
    u16 unk44;
    u16 unk46;
} Unk02094c60;

typedef struct {
    u8 row;
    u8 column;
} CursorPos;

typedef struct {
    CursorPos up;
    CursorPos down;
    CursorPos right;
    CursorPos left;
} CursorMoves;

typedef struct {
    CursorMoves unk0[5][9];
} CursorTable;

struct SoundEntry;

extern const CursorTable data_ov011_0226c0dc;
extern Unk02094c60 data_02094c60;

extern int Ov000_IsFadeOver(void);
extern unsigned int Touch_IsHeld(void);
extern int func_02006590(void);
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void func_ov011_0226a278(UnkStruct_0227d0cc *self);
extern void func_ov011_02268360(void);
extern void func_ov011_02267758(void);
extern void func_ov011_0226a060(Obj *objs, int x, int y, int stepX, int stepY);

void func_ov011_02269c04(UnkStruct_0227d0cc *self) {
    CursorTable table = data_ov011_0226c0dc;

    if (!Ov000_IsFadeOver()) {
        return;
    }
    if (!Touch_IsHeld() && !func_02006590()) {
        if (data_02094c60.unk46 & 0x40) {
            int row = self->unk370_1;
            int column = self->unk370_5;

            self->unk370_1 = table.unk0[row][column].up.row;
            self->unk370_5 = table.unk0[row][column].up.column;
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x80) {
            int row = self->unk370_1;
            int column = self->unk370_5;

            self->unk370_1 = table.unk0[row][column].down.row;
            self->unk370_5 = table.unk0[row][column].down.column;
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x10) {
            int row = self->unk370_1;
            int column = self->unk370_5;

            self->unk370_1 = table.unk0[row][column].right.row;
            self->unk370_5 = table.unk0[row][column].right.column;
            Sound_PlayEffect(0x4c, -1, 0, 1);
        } else if (data_02094c60.unk46 & 0x20) {
            int row = self->unk370_1;
            int column = self->unk370_5;

            self->unk370_1 = table.unk0[row][column].left.row;
            self->unk370_5 = table.unk0[row][column].left.column;
            Sound_PlayEffect(0x4c, -1, 0, 1);
        }
        if (data_02094c60.unk46 & 0xf0) {
            func_ov011_0226a278(self);
            func_ov011_02268360();
            func_ov011_02267758();
        }
    }
    func_ov011_0226a060(self->unk0, self->unk374, self->unk378, self->unk37c, self->unk380);
}
