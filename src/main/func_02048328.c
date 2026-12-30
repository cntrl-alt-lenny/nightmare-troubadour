extern void OS_WakeupThreadDirect(void *thread);

void func_02048328(void *thread) {
    OS_WakeupThreadDirect(thread);
}
