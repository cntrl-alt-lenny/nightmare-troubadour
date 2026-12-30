typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0xa50];
    int unka50;
} Unk_0228204c;

typedef struct {
    u32 id : 13;
    u32 unk0_13 : 19;
} UnkCard;

typedef struct {
    u8 pad0[0x158];
    UnkCard unk158[0x19d];
} UnkPlayer;

extern Unk_0228204c data_ov020_0228204c;
extern UnkPlayer data_ov020_0228104c[];
extern int Card_IsSpirit(int id);

int func_ov020_0223a864(int player, int area, int index) {
    if (player != data_ov020_0228204c.unka50 && area == 0xb) {
        if (Card_IsSpirit(data_ov020_0228104c[player & 1].unk158[index].id) != 0) {
            return 0x800;
        }
    }
    return 0;
}
