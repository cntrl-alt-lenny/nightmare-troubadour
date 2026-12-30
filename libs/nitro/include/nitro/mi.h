/* nitro/mi.h: copying and clearing memory.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_MI_H_
#define NITRO_MI_H_

#ifdef __cplusplus
extern "C" {
#endif

/* The CPU functions take the source or the value first, then the destination. Sizes are in bytes.
 * They move 16 bits, 32 bits or (Fast) 32 bytes at a time. */
void MIi_CpuCopy16(const void *src, void *dst, int size);
void Copy32(const void *src, void *dst, unsigned int size);
void MIi_CpuCopyFast(const void *src, void *dst, unsigned int size);
/* Reconstructed fills. At all 528 direct calls to MIi_CpuClear32 and MIi_CpuClearFast
 * in EUR, the caller stores the value on the stack and reads it back. A volatile
 * temporary of the fill width reproduces that behaviour. The original source is unknown. */
void MIi_CpuClear16(unsigned short value, void *dest, int size);
void MIi_CpuClear32(unsigned int value, void *dest, unsigned int size);
void MIi_CpuClearFast(unsigned int value, void *dest, unsigned int size);

static inline void MI_CpuFill16(void *dest, unsigned short value, unsigned int size) {
    volatile unsigned short data = value;
    MIi_CpuClear16(data, dest, (int)size);
}

static inline void MI_CpuFill32(void *dest, unsigned int value, unsigned int size) {
    volatile unsigned int data = value;
    MIi_CpuClear32(data, dest, size);
}

static inline void MI_CpuFillFast(void *dest, unsigned int value, unsigned int size) {
    volatile unsigned int data = value;
    MIi_CpuClearFast(data, dest, size);
}

#define MI_CpuClear16(dest, size) MI_CpuFill16((dest), 0, (size))
#define MI_CpuClear32(dest, size) MI_CpuFill32((dest), 0, (size))
#define MI_CpuClearFast(dest, size) MI_CpuFillFast((dest), 0, (size))

/* The other way round: destination first. */
void MI_CpuFill8(void *dst, int value, unsigned int size);
void MI_WaitDma(int channel);
void MI_DmaCopy16(int channel, const void *src, void *dst, unsigned int size);
void MI_DmaCopy32(int channel, const void *src, void *dst, unsigned int size);
void MI_StopDma(int channel);
void MIi_CpuSend32(const void *src, void *port, unsigned int size);
void MI_Copy36B(const void *src, void *dst);
void MI_Copy64B(const void *src, void *dst);

#ifdef __cplusplus
}
#endif

#endif
