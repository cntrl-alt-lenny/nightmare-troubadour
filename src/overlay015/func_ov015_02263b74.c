typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 pad0[0x450];
    int unk450;
    int unk454;
} Ov015State;

typedef struct {
    void *unk0;
    int unk4;
    int unk8;
    u8 padC[0xc];
    u32 unk18_0 : 1;
    u32 unk18_1 : 2;
    u32 unk18_3 : 8;
    u32 unk18_11 : 8;
    u32 unk18_19 : 13;
    u32 unk1C_0 : 12;
    u32 unk1C_12 : 1;
    u32 unk1C_13 : 8;
    u32 unk1C_21 : 1;
    u32 unk1C_22 : 1;
    u32 unk1C_23 : 8;
    u32 unk1C_31 : 1;
} Unk02263b74;

extern Ov015State data_ov015_0226b4a8;

void func_ov015_02263b74(Unk02263b74 *obj) {
    int px = data_ov015_0226b4a8.unk450 >> 12;
    int py = data_ov015_0226b4a8.unk454 >> 12;
    int x = obj->unk4 >> 12;
    int y = obj->unk8 >> 12;
    int w = obj->unk18_3 / 2;
    int h = obj->unk18_11 / 2;
    int outside = 1;
    int active;

    obj->unk1C_12 = 0;
    if (px > x - w && px < x + w && py > y - h && py < y + h) {
        obj->unk1C_12 = 1;
        if (obj->unk1C_13 < 0xff) {
            obj->unk1C_13++;
        }
        outside = 0;
    }
    if (outside) {
        obj->unk1C_13 = 0;
    }
    active = 1;
    if (obj->unk1C_13 <= 0x1e && (!obj->unk1C_21 || obj->unk1C_13 == 0)) {
        active = 0;
    }
    if (active) {
        obj->unk1C_21 = 1;
    }
}
