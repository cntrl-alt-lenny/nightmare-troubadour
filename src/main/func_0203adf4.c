typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0xc];
    u16 unkC;
} Header;

void *func_0203adf4(Header *header, int index) {
    u32 *offsets = (u32 *)((char *)header + header->unkC);

    return (char *)header + offsets[index];
}
