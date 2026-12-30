typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

u16 func_0203a984(void *anm, u32 track, u32 frame) {
    u8 *values;
    u32 last;

    if (track & 0x20000000) {
        return (u16)track;
    }
    values = (u8 *)anm + (track & 0xffff);
    if (!(track & 0xc0000000)) {
        return values[frame];
    }
    last = (track & 0x1fff0000) >> 16;
    if (track & 0x40000000) {
        if (frame & 1) {
            if (frame > last) {
                return *(values + (last >> 1) + 1);
            }
            return (*(values + (frame >> 1)) + *(values + (frame >> 1) + 1)) >> 1;
        }
        return values[frame >> 1];
    }
    if (frame & 3) {
        if (frame > last) {
            return *(values + (last >> 2) + (frame & 3));
        }
        if (frame & 1) {
            u32 far;
            u32 near;

            if (frame & 2) {
                far = frame >> 2;
                frame = far + 1;
            } else {
                frame >>= 2;
                far = frame + 1;
            }
            near = values[frame];
            return (near * 3 + values[far]) >> 2;
        }
        return (*(values + (frame >> 2)) + *(values + (frame >> 2) + 1)) >> 1;
    }
    return values[frame >> 2];
}
