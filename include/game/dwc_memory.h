#ifndef GAME_DWC_MEMORY_H_
#define GAME_DWC_MEMORY_H_

typedef void *(*DwcAllocate)(int allocationKind, int size, int alignment);
typedef void (*DwcRelease)(int allocationKind, void *p, int size);

#endif /* GAME_DWC_MEMORY_H_ */
