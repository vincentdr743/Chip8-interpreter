#include "Chip8.h"

Chip8::Chip8():randGen(std::chrono::system_clock::now().time_since_epoch().count())
{
    
    program_counter = START_ADDRESS;
    delay_timer = 0;
    sound_timer = 0;
    stack_pointer = 0;
    randByte = std::uniform_int_distribution<uint8_t>(0, 255U);
    for(long i = 0x050; i < 0x0A0; i++) //the font is stored in memory starting at 0x050 and ending at 0x0A0
    {
        memory[i] = font[i - 0x050];
    }
}

bool Chip8::LoadRom(const std::string &fileName)
{
    //opens the rom for reading in mode binary and moves to the end of the file to get the size of the file
    std::ifstream rom(fileName, std::ios::binary | std::ios::ate);

    if(rom.is_open())
    {
        std::streampos size = rom.tellg(); //getting the size of the file
        char* buffer = new char[size]; //a buffer to hold the lines in the file

        rom.seekg(0, std::ios::beg);
        rom.read(buffer, size); //reading the entire file into the buffer

        for(long i = 0; i < size; ++i)
        {
            memory[START_ADDRESS + i] = buffer[i];
        }
        delete[] buffer;
        return true;
    }
    return false;
}

void Chip8::op_00E0(void)
{
   video.fill(0);
}

void Chip8::op_00EE(void)
{
    stack_pointer--;
    program_counter = stack[stack_pointer];
}

void Chip8::op_1nnn(void)
{

	uint16_t address = opcode & 0x0FFFu; //we are basically clearing the opcode to get just the address (as the opcode is 0x1 and then
                                         //the address we want to jump to 0xnnn) so by using bitwise and we are able to set the first four bits
                                         //(the ones indicating it is a jump) to all 0 so we are left with just the address

	program_counter = address; //setting the program counter to the address specified by the jump inst.
}

void Chip8::op_2nnn(void)
{
    //pc + 2 is done within the Cycle() function (it will emulate a clock cycle)
    uint16_t address = opcode & 0x0FFFu;
    stack[stack_pointer] = program_counter; //storing the return address onto the stack
    ++stack_pointer; //incrementing the stack_pointer
    program_counter = address;//moving the specified address
}

void Chip8::op_3xkk(void)
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u; //get the x part of the op (so we have 0x0X00) then we need to right shift 8 bits so we have 0x000X (0x0X00 would be
                                           //way out of bounds for our register array so we need to right shift that way we are correctly indexing)
    uint8_t value = opcode & 0x00FFu;
    if(registers[Vx] == value)
    {
        program_counter += 2;
    }
}

void Chip8::op_4xkk(void)
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t value = opcode & 0x00FFu;
    if(registers[Vx] != value)
    {
        program_counter += 2;
    }
}

void Chip8::op_5xy0(void)
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;
    if(registers[Vx] == registers[Vy])
    {
        program_counter += 2;
    }
}

void Chip8::op_6xkk(void)
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t value = opcode& 0x00FFu;

    registers[Vx] = value;
}

void Chip8::op_7xkk(void) 
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t value = opcode & 0x00FF;

    registers[Vx] += value;
}

void Chip8::op_8xy0(void)
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    registers[Vx] = registers[Vy];
}

void Chip8::op_8xy1(void)
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    registers[Vx] |= registers[Vy];
}

void Chip8::op_8xy2(void)
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    registers[Vx] &= registers[Vy];
}

void Chip8::op_8xy3(void)
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    registers[Vx] ^= registers[Vy];
}

void Chip8::op_8xy4(void)
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    if(registers[Vx] > (std::numeric_limits<uint8_t>::max() - registers[Vy]))
    {
        registers[0xFu] = 1; //overflow will occur so set VF flag to 1
    }
    else
    {
        registers[0xFu] = 0; //overflow won't occur so set VF flag to 0
    }
    registers[Vx] += registers[Vy];
}

void Chip8::op_8xy5(void)
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;

    if(registers[Vx] > registers[Vy])
    {
        registers[0xFu] = 1;
    }
    else
    {
        registers[0xFu] = 0;
    }

    registers[Vx] -= registers[Vy];
}

void Chip8::op_8xy6(void)
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;

    if((registers[Vx] & 0x1u) == 1)
    {
        registers[0xFu] = 1;
    }
    else
    {
        registers[0xFu] = 0;
    }

    registers[Vx] >>= 1;
}

void Chip8::op_8xy7(void)
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;
    if(registers[Vy] > registers[Vx])
    {
        registers[0xFu] = 1;
    }
    else
    {
        registers[0xFu] = 0;
    }
    registers[Vx] = registers[Vy] - registers[Vx];
}

void Chip8::op_8xyE(void)
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;

    if ((registers[Vx] & 0x80u) >> 7u == 1)
    {
        registers[0xFu] = 1;
    }
    else
    {
        registers[0xFu] = 0;
    }
    registers[Vx] <<= 1;
}

void Chip8::op_9xy0(void)
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;
    if(registers[Vx] != registers[Vy])
    {
        program_counter += 2;
    }
}

void Chip8::op_Annn(void)
{
    uint8_t address = opcode & 0x0FFFu;
    index_register = address;
}

void Chip8::op_Bnnn(void)
{
    uint8_t address = opcode & 0x0FFFu;

    program_counter = address + registers[0x0];
}

void Chip8::op_Cxkk(void)
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t value = opcode & 0x00FFu;
    registers[Vx] = randByte(randGen) & value;
}

void Chip8::op_Dxyn(void)
{
    uint8_t Vx = (opcode & 0x0F00u) >> 8u;
    uint8_t Vy = (opcode & 0x00F0u) >> 4u;
    uint8_t height = opcode & 0x000Fu;

    uint8_t xPos = registers[Vx] % VIDEO_WIDTH;
    uint8_t yPos = registers[Vy] % VIDEO_HEIGHT;

    registers[0xFu] = 0;

    for(unsigned int row = 0; row < height; ++row)
    {
        uint8_t spriteByte = memory[index_register + row]; //getting a single byte of an n-byte sprite out of memory

        for(unsigned int col = 0; col < 8; ++col)
        {
            uint8_t spritePixel = spriteByte & (0x80 >> col);
            uint32_t* screenPixel = &video[(yPos + row) * VIDEO_WIDTH + (xPos + col)];
            //Each uint32_t element within in the video array represents a single pixel that will be displayed to the screen it will either be on or off
            //This function will basically edit a block of pixels, this block will start at row Vy and col Vx
            //so if we have a 3 byte spriteByte will be 3 different values of an 8 bit binary number (i.e. 0010 0000) for each loop
            //then we will check that 8 bit number bit by bit, if a bit is one we will set the corresponding pixel to 1 (or 0 if it already == 1)
            
            if(spritePixel) //the sprite pixel is on
            {
                if(*screenPixel == 0xFFFFFFFF)
                {
                    registers[0xF] = 1;
                }
                *screenPixel ^= 0xFFFFFFFF;
            }
        }
       
    }
}
