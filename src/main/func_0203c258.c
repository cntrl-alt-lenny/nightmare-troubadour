typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[8];
    u32 unk8;
    u32 unkc;
    u32 unk10;
    u16 offsets[2];
} AnmResource;

typedef struct {
    u32 flags;
    char pad4[0x24];
    int unk28[9];
    int unk4c;
    int unk50;
    int unk54;
} JointResult;

typedef struct {
    int unk0[3];
    int unkc[3];
} ScaleData;

typedef struct {
    u8 *unk0;
    char pad4[0xe4];
    void (*unke8)(void *result, const void *data, const u8 *command, u32 flags);
} RenderState;

extern RenderState *gG3dRenderState;
extern void func_0203bf50(int *out, int frame, const u32 *data, void *resource);
extern void func_0203c0cc(int *out, int frame, const u32 *data, void *resource);
extern void func_0203b414(int *mtx, int frame, const u32 *data, void *resource);
extern void func_0203b760(int *mtx, int frame, const u32 *data, void *resource);
extern void func_0203bb68(int *out, int frame, const u32 *data, void *resource);
extern void func_0203bd20(int *out, int frame, const u32 *data, void *resource);
extern int func_0203b274(int *mtx, s16 *array3, s16 *array5, u32 info);
extern void func_0203c640(JointResult *result);
extern void func_0203c7a0(void *result);
extern void func_0203c808(JointResult *result);

void func_0203c258(AnmResource *resource, u32 index, int frame, JointResult *result) {
    ScaleData scale;
    int interpolate;
    u32 *node = (u32 *)((u8 *)resource + resource->offsets[index]);
    u32 flags = *node;
    u32 *data;

    if (flags & 1) {
        result->flags = 7;
    } else {
        data = node + 1;
        if ((frame & 0xfff) && (resource->unk8 & 1)) {
            interpolate = 1;
        } else {
            interpolate = 0;
        }

        result->flags = 0;
        if (!(flags & 6)) {
            if (!(flags & 8)) {
                if (interpolate) {
                    func_0203bf50(&result->unk4c, frame, data, resource);
                } else {
                    func_0203c0cc(&result->unk4c, frame, data, resource);
                }
                data += 2;
            } else {
                result->unk4c = *data++;
            }
            if (!(flags & 0x10)) {
                if (interpolate) {
                    func_0203bf50(&result->unk50, frame, data, resource);
                } else {
                    func_0203c0cc(&result->unk50, frame, data, resource);
                }
                data += 2;
            } else {
                result->unk50 = *data++;
            }
            if (!(flags & 0x20)) {
                if (interpolate) {
                    func_0203bf50(&result->unk54, frame, data, resource);
                } else {
                    func_0203c0cc(&result->unk54, frame, data, resource);
                }
                data += 2;
            } else {
                result->unk54 = *data++;
            }
        } else if (flags & 2) {
            result->flags |= 4;
        } else {
            func_0203c808(result);
        }

        if (!(flags & 0xc0)) {
            if (!(flags & 0x100)) {
                if (interpolate) {
                    func_0203b414(result->unk28, frame, data, resource);
                } else {
                    func_0203b760(result->unk28, frame, data, resource);
                }
                data += 2;
            } else {
                if (func_0203b274(result->unk28, (s16 *)((u8 *)resource + resource->unkc),
                                  (s16 *)((u8 *)resource + resource->unk10), *data)) {
                    int m5 = result->unk28[5];
                    int m0 = result->unk28[0];
                    int m3 = result->unk28[3];
                    int m2 = result->unk28[2];
                    int m1 = result->unk28[1];
                    int m4 = result->unk28[4];

                    result->unk28[6] = (m1 * m5 - m2 * m4) >> 12;
                    result->unk28[7] = (m2 * m3 - m0 * m5) >> 12;
                    result->unk28[8] = (m0 * m4 - m1 * m3) >> 12;
                }
                data++;
            }
        } else if (flags & 0x40) {
            result->flags |= 2;
        } else {
            func_0203c640(result);
        }

        if (!(flags & 0x600)) {
            if (!(flags & 0x800)) {
                int pair[2];

                if (interpolate) {
                    func_0203bb68(pair, frame, data, resource);
                } else {
                    func_0203bd20(pair, frame, data, resource);
                }
                scale.unk0[0] = pair[0];
                scale.unkc[0] = pair[1];
            } else {
                scale.unk0[0] = data[0];
                scale.unkc[0] = data[1];
            }
            if (!(flags & 0x1000)) {
                int pair[2];

                if (interpolate) {
                    func_0203bb68(pair, frame, data + 2, resource);
                } else {
                    func_0203bd20(pair, frame, data + 2, resource);
                }
                scale.unk0[1] = pair[0];
                scale.unkc[1] = pair[1];
            } else {
                scale.unk0[1] = data[2];
                scale.unkc[1] = data[3];
            }
            if (!(flags & 0x2000)) {
                int pair[2];

                if (interpolate) {
                    func_0203bb68(pair, frame, data + 4, resource);
                } else {
                    func_0203bd20(pair, frame, data + 4, resource);
                }
                scale.unk0[2] = pair[0];
                scale.unkc[2] = pair[1];
            } else {
                scale.unk0[2] = data[4];
                scale.unkc[2] = data[5];
            }
        } else if (flags & 0x200) {
            result->flags |= 1;
        } else {
            func_0203c7a0(result);
            return;
        }
    }
    gG3dRenderState->unke8(result, &scale, gG3dRenderState->unk0, (result->flags & 1) ? 4 : 0);
}
