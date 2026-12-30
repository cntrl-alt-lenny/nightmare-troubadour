typedef unsigned char u8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct {
    s16 x;
    s16 y;
} Pair;

u32 func_0203ae74(void *anm, u32 track, u32 offset, u32 frame) {
    Pair *values;
    u32 last;
    u32 index;

    if (track & 0x20000000) {
        return offset;
    }
    values = (Pair *)((u8 *)anm + offset);
    switch (track & 0xc0000000) {
    default:
        last = track & 0xffff;
        if (track & 0x40000000) {
            if (frame & 1) {
                if (frame > last) {
                    frame = (last >> 1) + 1;
                } else {
                    index = frame >> 1;
                    break;
                }
            } else {
                frame >>= 1;
            }
        } else if (frame & 3) {
            if (frame > last) {
                frame = (frame & 3) + (last >> 2);
            } else if (frame & 1) {
                u32 far;
                int y1;
                int y0;
                int x1;
                int x0;

                if (frame & 2) {
                    far = frame >> 2;
                    index = far + 1;
                } else {
                    index = frame >> 2;
                    far = index + 1;
                }
                x0 = values[index].x;
                x1 = values[far].x;
                y0 = values[index].y;
                y1 = values[far].y;
                x0 = (x0 * 3 + x1) >> 2;
                y0 = (y0 * 3 + y1) >> 2;
                return (x0 & 0xffff) | ((u32)y0 << 16);
            } else {
                index = frame >> 2;
                break;
            }
        } else {
            frame >>= 2;
        }
        /* Fall through to read the exact key. */
    case 0:
        return *(u32 *)&values[frame];
    }

    return ((((values + index)->x + (values + index + 1)->x) >> 1) & 0xffff) |
           ((u32)(((values + index)->y + (values + index + 1)->y) >> 1) << 16);
}
