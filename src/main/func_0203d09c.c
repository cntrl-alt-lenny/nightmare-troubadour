typedef unsigned char u8;
typedef unsigned int u32;

int func_0203d09c(void *resource, u32 info, u32 offset, u32 frame) {
    void *data;
    u32 last;
    u32 near;
    u32 far;
    int a;
    int b;

    if (info & 0x20000000) {
        return offset;
    }
    data = (u8 *)resource + offset;
    switch (info & 0xc0000000) {
    default:
        last = info & 0xffff;
        if (info & 0x40000000) {
            if (frame & 1) {
                if (frame > last) {
                    frame = (last >> 1) + 1;
                } else {
                    frame >>= 1;
                    break;
                }
            } else {
                frame >>= 1;
            }
        } else if (frame & 3) {
            if (frame > last) {
                frame = (last >> 2) + (frame & 3);
            } else if (frame & 1) {
                if (frame & 2) {
                    far = frame >> 2;
                    near = far + 1;
                } else {
                    near = frame >> 2;
                    far = near + 1;
                }
                if (info & 0x10000000) {
                    a = ((short *)data)[near];
                    b = ((short *)data)[far];
                } else {
                    a = ((int *)data)[near];
                    b = ((int *)data)[far];
                }
                return (a * 3 + b) >> 2;
            } else {
                frame >>= 2;
                break;
            }
        } else {
            frame >>= 2;
        }
        /* Fall through to read the exact key. */
    case 0:
        if (info & 0x10000000) {
            return ((short *)data)[frame];
        }
        return ((int *)data)[frame];
    }

    if (info & 0x10000000) {
        a = ((short *)data)[frame];
        b = ((short *)data + frame)[1];
    } else {
        a = ((int *)data)[frame];
        b = ((int *)data + frame)[1];
    }
    return (a + b) >> 1;
}
