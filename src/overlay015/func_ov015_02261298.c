typedef unsigned char u8;

typedef struct {
    u8 pad0[0x450];
    int unk450;
    int unk454;
} Ov015State;

typedef struct {
    u8 pad0[0x1450];
    int unk1450;
    int unk1454;
} Ov015Work;

extern Ov015State data_ov015_0226b4a8;
extern Ov015Work data_ov015_0226a4a8;

int func_ov015_02261298(int keys, int speed, int *dx, int *dy) {
    Ov015Work *work = &data_ov015_0226a4a8;
    int edgeX = 0;
    int edgeY;
    int x;
    int y;
    int moved;

    x = data_ov015_0226b4a8.unk450;
    y = data_ov015_0226b4a8.unk454;
    edgeY = 0;
    moved = 0;
    if (x < 0x80000 || x > 0x17f000) {
        edgeX = 1;
    }
    if (y < 0x60000 || y > 0x19f000) {
        edgeY = 1;
    }
    if (edgeX) {
        if (keys & 0x20) {
            if (x < 0x17f000) {
                *dx = -speed;
            }
            x -= speed;
            moved = 1;
        } else if (keys & 0x10) {
            if (x > 0x80000) {
                *dx = speed;
            }
            x += speed;
            moved = 1;
        }
    } else {
        if (keys & 0x20) {
            *dx = -speed;
            x -= speed;
            moved = 1;
        } else if (keys & 0x10) {
            *dx = speed;
            x += speed;
            moved = 1;
        }
    }
    if (edgeY) {
        if (keys & 0x40) {
            if (y < 0x19f000) {
                *dy = -speed;
            }
            y -= speed;
            moved = 1;
        } else if (keys & 0x80) {
            if (y > 0x60000) {
                *dy = speed;
            }
            y += speed;
            moved = 1;
        }
    } else {
        if (keys & 0x40) {
            *dy = -speed;
            y -= speed;
            moved = 1;
        } else if (keys & 0x80) {
            *dy = speed;
            y += speed;
            moved = 1;
        }
    }
    if (x < 0) {
        x = 0;
    } else if (x > 0x1ff000) {
        x = 0x1ff000;
    }
    if (y < 0) {
        y = 0;
    } else if (y > 0x1ff000) {
        y = 0x1ff000;
    }
    work->unk1450 = x;
    work->unk1454 = y;
    return moved;
}
