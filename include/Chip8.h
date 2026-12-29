#pragma once

#include <array>
#include <cstdint>
#include <iostream>
#include <fstream>
#include <string>
#include <random>
#include <chrono>
#include <cstring>
#include <limits>

constexpr uint32_t MEM_SIZE = 4096; //chip 8 has a 4 KiB memory
constexpr uint8_t NUM_REGS = 16;
constexpr uint8_t STACK_LEVELS = 16;
constexpr uint8_t VIDEO_WIDTH = 64;
constexpr uint8_t VIDEO_HEIGHT = 32;
const unsigned int START_ADDRESS = 0x200;
const unsigned int FONTSET_SIZE = 80;
const uint8_t font[FONTSET_SIZE] =
{
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
	0x20, 0x60, 0x20, 0x20, 0x70, // 1
	0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
	0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
	0x90, 0x90, 0xF0, 0x10, 0x10, // 4
	0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
	0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
	0xF0, 0x10, 0x20, 0x40, 0x40, // 7
	0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
	0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
	0xF0, 0x90, 0xF0, 0x90, 0x90, // A
	0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
	0xF0, 0x80, 0x80, 0x80, 0xF0, // C
	0xE0, 0x90, 0x90, 0x90, 0xE0, // D
	0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
	0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};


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
    std::default_random_engine randGen;
    std::uniform_int_distribution<uint8_t> randByte;

    public:

    Chip8();

    bool LoadRom(const std::string& fileName);

    void op_00E0(void); //CLS instruction
    
    void op_00EE(void); //RET instruction

    void op_1nnn(void); //JMP instruction

    void op_2nnn(void); //CALL instruction

    void op_3xkk(void); //SE (skip if Vx == kk) instruction

    void op_4xkk(void); //SNE (skip if Vx != kk) instuction

    void op_5xy0(void); //SE (skip if Vx == Vy) instruction

    void op_6xkk(void); //LD (Vx = kk) instuction

    void op_7xkk(void); //ADD (Vx += kk) instruction

    void op_8xy0(void); //LD (Vx = Vy) instruction

    void op_8xy1(void); //OR (Vx = Vx OR Vy) instruction

    void op_8xy2(void); //AND (Vx = Vx AND Vy) instruction

    void op_8xy3(void); //XOR (Vx = Vx XOR Vy) instruction

    void op_8xy4(void); //ADD (Vx += Vy) instruction

    void op_8xy5(void); //SUB (Vx -= Vy) instruciton

    void op_8xy6(void); //SHR (Vx = Vx SHR 1) instruction

    void op_8xy7(void); //SUBN (Vx = Vy - Vx) instruction
    
    void op_8xyE(void); //SHL (Vx = Vx SHL 1) instruction

    void op_9xy0(void); //SNE (skip if Vx != Vy) instruction

    void op_Annn(void); //LD (Set index_register = nnn) instruction

    void op_Bnnn(void); //JMP (jump to nnn + V0) instruction

    void op_Cxkk(void); //RND (set Vx = kk & randByte) instruction

    void op_Dxyn(void); //DRW instruction (Display n-byte sprite starting at memory location I at (Vx, Vy), set VF = collision)
};