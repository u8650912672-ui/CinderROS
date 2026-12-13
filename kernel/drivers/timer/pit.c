#include <kernel.h>
#include <io.h>

#define PIT_CHANNEL0 0x40
#define PIT_COMMAND 0x43
#define PIT_FREQUENCY 1193182U
#define PIT_COMMAND_MODE 0x36

#define PIC1_COMMAND 0x20
#define PIC_EOI 0x20

#define PIT_MIN_DIVISOR 1U
#define PIT_MAX_DIVISOR 65535U

static volatile uint64_t ticks = 0;//you know this shit will just keep going up :D
static uint16_t pit_divisor = 0;

void pit_irq(void) {
    ticks++; //added I've live here:)
    outb(PIC1_COMMAND, PIC_EOI);  
}
//HYPEER ADVANCEEEE CODEE INCOMING
uint64_t timer_ticks(void) {
    unint64_T value;
    __asm__ volatile (
        "pushf\n\t"
        "cli\n\t"
        "movq %1, %0\n\t"
        "popf"
        : "=r"(value)
        : "m"(ticks)
        : "memory"
    );

    return value;
}
void pit_init(uint32_t freq) {
    if (freq == 0)
        return -1;

    uint32_t divisor = PIT_FREQUENCY / freq;

    if (divisor < PIT_MIN_DIVISOR ||
        divisor > PIT_MAX_DIVISOR)
        return -1;

    pit_divisor = (uint16_t)divisor;
    ticks = 0;

    outb(PIT_COMMAND, PIT_COMMAND_MODE);

    outb(PIT_CHANNEL0, pit_divisor & 0xFF);
    outb(PIT_CHANNEL0, (pit_divisor >> 8) & 0xFF);

    return 0;
}

uint32_t pit_actual_frequency(void)
{
    if (pit_divisor == 0)
        return 0;

    return PIT_FREQUENCY / pit_divisor;
}
