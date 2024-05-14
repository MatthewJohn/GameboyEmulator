// Copyright (C) Dock Studios Ltd, Inc - All Rights Reserved
// Unauthorized copying of this file, via any medium is strictly prohibited
// Proprietary and confidential
// Written by Matt Comben <matthew@dockstudios.co.uk>, May 2019

#pragma once

#include <memory>
#include "helper.h"
#include "ram_subset.h"

// Video addresses
#define LCDC_CONTROL_ADDR 0xff40 // LCD Control
#define LCDC_STATUS_ADDR  0xff41 // LCD status
#define LCDC_SCY          0xff42 // Background Scroll Y
#define LCDC_SCX          0xff43 // Background Scroll X
#define LCDC_LY_ADDR      0xff44 // Current line draw iterator
#define LCDC_LYC_ADDR     0xff45 // Custom location for interrupt if LY equals this
#define LCDC_WY_ADDR      0xff4a // Window y position
#define LCDC_WX_ADDR      0xff4b // Window x position

// Interupts
#define INTERRUPT_IF_REGISTER_ADDRESS  0xff0f // Flags to determine that interrupt has occurred
#define INTERRUPT_IE_REGISTER_ADDRESS  0xffff // Interupt enable flags for different types of interrupts
#define VBLANK_INTERRUPT_PTR_ADDR      0x0040
#define LCDC_STATUS_INTERRUPT_PTR_ADDR 0x0048
#define TIMER_INTERRUPT_PTR_ADDR       0x0050
#define JOYPAD_INTERRUPT_PTR_ADDR      0x0060

// Timer
#define DIV_TIMER_DIVIDER_ADDRESS          0xff04
#define TIMA_TIMER_COUNTER_ADDRESS         0xff05
#define TMA_TIMER_INTERRUPT_MODULO_ADDRESS 0xff06
#define TAC_TIMER_CONTROL_MEM_ADDRESS      0xff07

#define IO_JOYPAD 0xFF00

class TestRunner;

// 0x10000
#define MAX_MEM_SIZE 65535

class RAM {
    friend TestRunner;
public:
    RAM();
    uint8_t get_val(uint16_t address);
    uint8_t* get_ref(uint16_t a);
    void set(uint16_t address, uint8_t val);
    void v_set(uint16_t address, uint8_t val);
    uint8_t dec(uint16_t address);
    uint8_t inc(uint16_t address);
    uint8_t v_inc(uint16_t address);
    void stack_push8(uint16_t &sp_val, uint8_t pc_val);
    void stack_push(uint16_t &sp_val, uint16_t pc_val);
    uint8_t stack_pop8(uint16_t &sp_val);
    uint16_t stack_pop(uint16_t &sp_val);

    enum JOYPAD_BUTTONS {
        A,
        B,
        START,
        SELECT,
        UP,
        DOWN,
        LEFT,
        RIGHT,
    };
    bool joypad_state[8];
    bool joypad_read_type;  // true == buttons, false == directions

    RamSubset get_character_ram();
    RamSubset get_bg_map_1();
    RamSubset get_bg_map_2();
    RamSubset get_internal_work_ram();
    RamSubset get_echo_ram();
    RamSubset get_oam();
    RamSubset get_io_registers();
    RamSubset get_high_ram();
    void load_bios(arguments_t *arguments);
    void load_rom(arguments_t *arguments);
    bool boot_rom_swapped;

    uint8_t get_ram_bit(uint16_t address, unsigned int bit_shift);
    uint8_t set_ram_bit(uint16_t address, uint8_t bit_shift, unsigned int val);

    uint16_t timer_itx;

private:
    // @TODO Reduce this to exclude mappings to other
    // periferals.
    uint8_t memory[MAX_MEM_SIZE] = {};
    uint16_t ROM_SWAP_ADDRESS = (uint16_t)0xff50;
    unsigned int BOOT_ROM_SIZE = 256;
    void swap_boot_rom();
    uint8_t memory_boot_swap[256];
    uint16_t memory_max = MAX_MEM_SIZE;
};
