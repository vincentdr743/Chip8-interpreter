#pragma once

#include <array>
#include <cstdint>
#include <iostream>
#include <fstream>

constexpr uint32_t MEM_SIZE = 4096; //chip 8 has a 4 KiB memory
constexpr uint8_t NUM_REGS = 16;
constexpr uint8_t STACK_LEVELS = 16;


class Chip8{

    private:

    std::array<uint8_t, 4096> memory;
    std::array<uint8_t, NUM_REGS> registers; //16 8-bit regiters from V0-VF (VF is a flag reg (like the zero flag))
    uint16_t index_register;
    uint16_t program_counter;
    std::array<uint16_t, STACK_LEVELS> stack; //this is the call stack (storing instruction addresses for function calls)
    uint8_t stack_pointer; //just an index into the stack array
    uint8_t delay_timer; //if this timer is 0 it will stay 0, if it is loaded with a value then it will decrement at a rate of 60Hz (or the clock period)
    uint8_t sound_timer; //I am guessing that this dictates when sounds will be played (like for music and shyte)
    std::array<uint8_t, 16> keypad;
    std::array<uint32_t, 64 * 32> video; //this dictates whether or not a pixel should be on or off
    uint16_t opcode; 


    public:

        

};