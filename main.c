#include <stdint.h>

#define RCC_BASE    0x40021000
#define GPIOA_BASE  0x50000000

#define GPIO_MODER      0x00
#define GPIO_OTYPER     0x04
#define GPIO_OSPEEDR    0x08
#define GPIO_BSRR       0x18

#define GPIO_PORT3_MASK_2B      0xc0
#define GPIO_PORT3_MASK_1B      0x8

#define GPIO_MODER_GPIO_OUT     0x01 // 2 bit wide
#define GPIO_OTYPER_OPEN_DRAIN  0x01 // 1 bit wide
#define GPIO_OSPEEDR_HI_SPEED   0x02 // 2 bit wide
#define GPIO_OSPEEDR_LO_SPEED   0x01 // 2 bit wide

#define GPIO_BSRR_SET_3         0x08
#define GPIO_BSRR_RESET_3       0x80000

uint32_t *RCC_IOPENR = (void*)(RCC_BASE + 0x34);

uint32_t *GPIOA_MODER = (void*)(GPIOA_BASE + GPIO_MODER);
uint32_t *GPIOA_OTYPER = (void*)(GPIOA_BASE + GPIO_OTYPER);
uint32_t *GPIOA_OSPEEDR = (void*)(GPIOA_BASE + GPIO_OSPEEDR);
uint32_t *GPIOA_BSRR = (void*)(GPIOA_BASE + GPIO_BSRR);

extern uint32_t _stack_end;
void _reset();
int main();

__attribute__((used, section(".vectors"))) 
void *const vectors[16 + 91] = {
    &_stack_end,
    _reset
};

__attribute__((naked, noreturn))
void _reset() {
        
    extern uint32_t _data_start, _data_end, _data_load;
    extern uint32_t _bss_start, _bss_end;
    
    // copy .data from flash to SRAM
    uint32_t *src = &_data_load;
    for(uint32_t *dst = &_data_start; dst < &_data_end; dst++) {
        *dst = *src;
        src++;
    }

    // zero out BSS 
    for(uint32_t *dst = &_bss_start; dst < &_bss_end; dst++) {
        *dst = 0;
    }

    main();

    // loop in case main exits
    while(1) {}

}

#define DELAY 1000000

int main() {

    // sanity check: indefinitely toggle PA3 at low speed

    // enable RCC for GPIO bank A
    *RCC_IOPENR = 1;

    // set PA3 to output
    *GPIOA_MODER = (*GPIOA_MODER & (~GPIO_PORT3_MASK_2B)) | (GPIO_MODER_GPIO_OUT << 3*2);

    // leave them in push-pull

    // set to low-speed
    *GPIOA_OSPEEDR = (*GPIOA_OSPEEDR & (~GPIO_PORT3_MASK_2B)) | (GPIO_OSPEEDR_HI_SPEED << 3*2);

    while(1) {

        *GPIOA_BSRR = GPIO_BSRR_RESET_3;

        for(int i = 0; i < DELAY; i++);

        *GPIOA_BSRR = GPIO_BSRR_SET_3;

        for(int i = 0; i < DELAY; i++);

    }

}