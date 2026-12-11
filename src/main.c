#include <stdint.h>

//FPGA I/O LED register
#define LED0 (*(volatile uint32_t *)0x40028000) //define hardware register; uint32_t treats address as pointer to 32bit int
// converts hardware address into pointer; * dereferences pointer allowing read/write to register
// volatile prevents compiler from treating register accesses like ordinary memory operations

//Semihosting output
void semihosting_write(const char *message)
{
    register uint32_t operation asm("r0") = 0x04;
    register const char *argument asm("r1") = message;

    asm volatile (
        "bkpt 0xAB"
        : "+r" (operation)
        : "r" (argument)
        : "memory"
    );
}

void delay(volatile uint32_t count)
{
    while (count--)
    {
        __asm volatile("nop");
    }
}

//Set LED states
void led_set(uint32_t state)
{
    LED0 = state & 0x03; //bitmask; ensures only 2 LED bits can be modified
}

int main(void)
{
    semihosting_write("Starting GPIO/FPGAIO project...\n");

    //Turn both LEDs off
    led_set(0);
    semihosting_write("LEDs OFF\n");
    delay(1000000);

    //Turn LED1 on
    led_set(1);
    semihosting_write("LED 1 ON\n");
    delay(1000000);

    //Turn LED2 on
    led_set(2);
    semihosting_write("LED 2 ON\n");
    delay(1000000);


    //Turn both LEDs on
    led_set(3);
    semihosting_write("BOTH LEDs ON\n");
    delay(1000000);

    //Turn both LEDs off
    led_set(0);
    semihosting_write("BOTH LEDs OFF\n");

    while (1)
    {
        __asm volatile("wfi");
    }

    return 0;
}