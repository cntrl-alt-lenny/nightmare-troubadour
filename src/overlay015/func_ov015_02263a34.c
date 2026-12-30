typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int x;
    int y;
    int z;
} Vec3;

typedef struct Ov015Object {
    void (*unk0)(struct Ov015Object *obj, Vec3 *pos, int arg2);
    int unk4;
    int unk8;
    u8 padC[0x10];
    u32 unk1C_0 : 21;
    u32 unk1C_21 : 1;
    u32 unk1C_22 : 1;
    u32 unk1C_23 : 8;
    u32 unk1C_31 : 1;
    u8 unk20;
    u8 unk21;
} Ov015Object;

typedef struct {
    u8 pad0[0x448];
    int unk448;
    int unk44C;
} Ov015State;

extern Ov015State data_ov015_0226b4a8;
extern void func_ov015_02264bac(int arg0);

void func_ov015_02263a34(Ov015Object *obj) {
    int visible = 0;
    int always = 0;
    int x = obj->unk4 >> 12;
    int y = obj->unk8 >> 12;
    int cameraX = data_ov015_0226b4a8.unk448 >> 12;
    int cameraY = data_ov015_0226b4a8.unk44C >> 12;
    int active = obj->unk1C_21;

    if (!active) {
        return;
    }
    if (x > cameraX - 0x20 && x < cameraX + 0x120 && y > cameraY - 0x20 && y < cameraY + 0xe0) {
        visible = 1;
    }
    switch (obj->unk21) {
    case 0:
    case 4:
    case 5:
        if (!visible) {
            always = 1;
        }
        break;
    }
    if ((visible || always) && active) {
        Vec3 pos;

        pos.x = obj->unk4;
        pos.y = obj->unk8;
        pos.z = 0;
        obj->unk0(obj, &pos, always);
    } else if (obj->unk1C_23 != 0xff) {
        func_ov015_02264bac(obj->unk20);
        obj->unk1C_23 = 0xff;
    }
}
