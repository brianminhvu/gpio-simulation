#include <stdint.h>

// Defined in linker.ld
extern uint32_t _estack;

// Our main application
extern int main(void);

// Reset handler
void Reset_Handler(void)
{
    main();

    // Firmware should never return from main
    while (1)
    {
        __asm volatile("wfi");
    }
}

// Interrupt vector table
__attribute__((section(".isr_vector"), used))
const uintptr_t vector_table[] =
{
    (uintptr_t)&_estack,
    (uintptr_t)Reset_Handler
};