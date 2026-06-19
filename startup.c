#include <stdint.h>
#include "stm32f4xx.h"

// ----- External declarations -----
extern int main(void);
extern uint32_t _sbss, _ebss;   // defined in linker script

// ----- Stack -----
#define STACK_SIZE 0x400
static uint32_t stack_top[STACK_SIZE] __attribute__((section(".stack")));

// ----- Exception handler forward declarations -----
void Reset_Handler(void);
void NMI_Handler(void);
void HardFault_Handler(void);
void MemManage_Handler(void);
void BusFault_Handler(void);
void UsageFault_Handler(void);
void SVC_Handler(void);
void DebugMon_Handler(void);
void PendSV_Handler(void);
void SysTick_Handler(void);   // defined in blinky.c

// ----- Vector table (16 entries, placed at 0x08000000) -----
__attribute__((section(".isr_vector"), used))
void (* const g_pfnVectors[])(void) = {
    (void*)&stack_top[STACK_SIZE],          // 0: Initial SP
    Reset_Handler,                          // 1: Reset
    NMI_Handler,                            // 2: NMI
    HardFault_Handler,                      // 3: HardFault
    MemManage_Handler,                      // 4: MemManage
    BusFault_Handler,                       // 5: BusFault
    UsageFault_Handler,                     // 6: UsageFault
    0, 0, 0, 0,                             // 7-10: Reserved
    SVC_Handler,                            // 11: SVC
    DebugMon_Handler,                       // 12: DebugMon
    0,                                      // 13: Reserved
    PendSV_Handler,                         // 14: PendSV
    SysTick_Handler                         // 15: SysTick
};

// ----- Reset Handler (clears .bss, then calls main) -----
void Reset_Handler(void) {
    // Zero out .bss section
    uint32_t *p = &_sbss;
    while (p < &_ebss) {
        *p++ = 0;
    }
    // Call main
    main();
    // If main ever returns, hang
    while (1);
}

// ----- Dummy handlers for other exceptions -----
void NMI_Handler(void)          { while (1); }
void HardFault_Handler(void)    { while (1); }
void MemManage_Handler(void)    { while (1); }
void BusFault_Handler(void)     { while (1); }
void UsageFault_Handler(void)   { while (1); }
void SVC_Handler(void)          { while (1); }
void DebugMon_Handler(void)     { while (1); }
void PendSV_Handler(void)       { while (1); }
// SysTick_Handler is in blinky.c