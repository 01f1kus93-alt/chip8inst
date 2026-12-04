#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <iostream>
#include <fstream>
#include <raylib.h>

class CPU {
    private:
    uint8_t RAM[4096] = {};
    uint8_t display[64][32] = {};
    uint8_t V[16] = {};
    uint8_t soundTimer = 0;
    uint8_t delayTimer = 0;
    uint8_t SP = 0;
    uint16_t I = 0;
    uint16_t opcode;
    uint16_t stack[16] = {};
    int PC = 0x200;

    uint8_t fontset[80] = {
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

    

    public:
    CPU() {memcpy(&RAM[0x050], fontset, sizeof(fontset));};

    uint8_t keypad[16] = {};
    uint8_t getPixel(int x, int y) { return display[x][y]; }

    void loadROM(const char* filename) {
        std::ifstream file(filename, std::ios::binary | std::ios::ate);
        std::streamsize fileSize = file.tellg();
        file.seekg(0, std::ios::beg);
        file.read(reinterpret_cast<char*>(&RAM[0x200]), fileSize);
        file.close();
    }

    void updateTimers() {
        if(delayTimer > 0) {delayTimer--;};
        if(soundTimer > 0) {soundTimer--;};
    }

    void cycle() {
        opcode = (RAM[PC] << 8) | RAM[PC + 1];
        PC+=2;
        switch(opcode & 0xF000) {
            //
            case 0x0000:
                switch (opcode)
                {
                case 0x00E0:
                    memset(display, 0, sizeof(display));
                    break;

                case 0x00EE:
                    SP--;
                    PC = stack[SP];
                break;
                
                default:
                    break;
                }
                break;
            //
            
            //
            case 0x1000:
                PC = opcode & 0x0FFF;
            break;
            //

            //
            case 0x6000:
                V[(opcode & 0x0F00) >> 8] = opcode & 0x00FF;
            break;
            //

            //
            case 0x7000:
                V[(opcode & 0x0F00) >> 8] += opcode & 0x00FF;
            break;
            //

            //
            case 0xA000:
                I = opcode & 0x0FFF;
            break;
            //

            //
            case 0xD000:
            {
                int X = (opcode & 0x0F00) >> 8;
                int Y = (opcode & 0x00F0) >> 4;
                int H = opcode & 0x000F;

                int startX = V[X] % 64;
                int startY = V[Y] % 32;
                V[0xF] = 0;

                for(int row = 0; row<H; row++) {
                    uint8_t spriteByte = RAM[I + row];
                    for(int col = 0; col<8; col++) {
                        uint8_t res = spriteByte & (0x80 >> col);
                        if(res != 0) {
                            int px = (startX + col) % 64;
                            int py = (startY + row) % 32;
                            if (display[px][py] == 1) {
                                V[0xF] = 1;
                            }
                        display[px][py] ^= 1;
                        }
                    }
                }

                break;
            }
            //

            //
            case 0x3000:
            {
                int X = (opcode & 0x0F00) >> 8;
                int NN = (opcode & 0x00FF);

                if(V[X] == NN) {
                    PC += 2;
                }
            break;
            }
            //

            //
            case 0xC000:
                V[(opcode & 0x0F00) >> 8] = (rand() % 256) & (opcode & 0x00FF);
            break;
            //

            //
            case 0x2000:
                stack[SP] = PC;
                SP++;
                PC = (opcode & 0x0FFF);
            break;
            //

            //
            case 0x4000:
                if (V[(opcode & 0x0F00) >> 8] != (opcode & 0x00FF)) {
                    PC += 2;
                }
            break;
            //

            //
            case 0x5000:
                if (V[(opcode & 0x0F00) >> 8] == V[(opcode & 0x00F0) >> 4]) {
                    PC += 2;
                }
            break;
            //

            //
            case 0x9000:
                if (V[(opcode & 0x0F00) >> 8] != V[(opcode & 0x00F0) >> 4]) {
                    PC += 2;
                }
            break;
            //

            //
            case 0x8000:
            {
                uint8_t X = (opcode & 0x0F00) >> 8;
                uint8_t Y = (opcode & 0x00F0) >> 4;

                switch (opcode & 0x000F)
                {
                case 0x0:
                    V[X] = V[Y];
                    break;

                case 0x1:
                    V[X] |= V[Y];
                    break;

                case 0x2:
                    V[X] &= V[Y];
                    break;

                case 0x3:
                    V[X] ^= V[Y];
                    break;

                case 0x4: 
                {
                    uint16_t sum = V[X] + V[Y];
                    V[X] = sum & 0xFF;
                    V[0xF] = (sum > 255) ? 1 : 0;
                    break;
                }

                case 0x5:
                {
                    uint8_t flag = (V[X] >= V[Y]) ? 1 : 0;
                    V[X] -= V[Y];
                    V[0xF] = flag;
                    break;
                }
                case 0x6:
                {
                    uint16_t bitt = V[X] & 0x1;
                    V[X] >>= 1;
                    V[0xF] = bitt;
                    break;
                }

                case 0x7:
                {
                    uint8_t flag = (V[Y] >= V[X]) ? 1 : 0;
                    V[X] = V[Y] - V[X];
                    V[0xF] = flag;
                    break;
                }

                case 0xE:
                {
                    uint8_t flag = (V[X] & 0x80) >> 7;
                    V[X] <<= 1;
                    V[0xF] = flag;
                    break;
                }

                

                default:
                    break;
                }

                
            }
            break;
            //

                        case 0xE000:
            {
                uint8_t X = (opcode & 0x0F00) >> 8;
                switch (opcode & 0x00FF)
                {
                case 0x9E:
                    if (keypad[V[X]] != 0) {
                        PC += 2;
                    }
                    break;

                case 0xA1:
                    if (keypad[V[X]] == 0) {
                        PC += 2;
                    }
                    break;

                default:
                    break;
                }
                break;
            }

            case 0xF000:
            {
                uint8_t X = (opcode & 0x0F00) >> 8;
                switch (opcode & 0x00FF)
                {
                case 0x07:
                    V[X] = delayTimer;
                    break;

                case 0x0A:
                {
                    bool keyPressed = false;
                    for (int i = 0; i < 16; i++) {
                        if (keypad[i] != 0) {
                            V[X] = i;
                            keyPressed = true;
                            break;
                        }
                    }
                    if (!keyPressed) {
                        PC -= 2;
                    }
                    break;
                }

                case 0x15:
                    delayTimer = V[X];
                    break;

                case 0x18:
                    soundTimer = V[X];
                    break;

                case 0x1E:
                    I += V[X];
                    break;

                case 0x29:
                    I = 0x050 + (V[X] * 5);
                    break;

                case 0x33:
                    RAM[I] = V[X] / 100;
                    RAM[I + 1] = (V[X] / 10) % 10;
                    RAM[I + 2] = V[X] % 10;
                    break;

                case 0x55:
                    for (int i = 0; i <= X; i++) {
                        RAM[I + i] = V[i];
                    }
                    break;

                case 0x65:
                    for (int i = 0; i <= X; i++) {
                        V[i] = RAM[I + i];
                    }
                    break;

                default:
                    break;
                }
                break;
            }

            case 0xB000:
                PC = (opcode & 0x0FFF) + V[0];
                break;



            //
            default:
                std::cout<<"err: " << opcode << "\n";
        }
    }
};



int main() {
    srand(time(nullptr));
    CPU cpu;
    int cpuHz = 700;
    int opForFrame = cpuHz/60;

    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_MSAA_4X_HINT);
    InitWindow(640, 320, "emu");

    cpu.loadROM("Pong.ch8");
    while(!WindowShouldClose()){
        for(int i = 0; i<opForFrame; i++) {
            cpu.cycle();
        }
                // Ряд 1 (1 2 3 C)
        cpu.keypad[0x1] = IsKeyDown(KEY_ONE);
        cpu.keypad[0x2] = IsKeyDown(KEY_TWO);
        cpu.keypad[0x3] = IsKeyDown(KEY_THREE);
        cpu.keypad[0xC] = IsKeyDown(KEY_FOUR);

        // Ряд 2 (4 5 6 D)
        cpu.keypad[0x4] = IsKeyDown(KEY_Q);
        cpu.keypad[0x5] = IsKeyDown(KEY_W);
        cpu.keypad[0x6] = IsKeyDown(KEY_E);
        cpu.keypad[0xD] = IsKeyDown(KEY_R);

        // Ряд 3 (7 8 9 E)
        cpu.keypad[0x7] = IsKeyDown(KEY_A);
        cpu.keypad[0x8] = IsKeyDown(KEY_S);
        cpu.keypad[0x9] = IsKeyDown(KEY_D);
        cpu.keypad[0xE] = IsKeyDown(KEY_F);

        // Ряд 4 (A 0 B F)
        cpu.keypad[0xA] = IsKeyDown(KEY_Z);
        cpu.keypad[0x0] = IsKeyDown(KEY_X);
        cpu.keypad[0xB] = IsKeyDown(KEY_C);
        cpu.keypad[0xF] = IsKeyDown(KEY_V);

        cpu.updateTimers();
        BeginDrawing();
            ClearBackground(BLACK);
            DrawFPS(10, 10);
            for(int x = 0; x<64; x++){
                for(int y = 0; y<32; y++){
                    if(cpu.getPixel(x,y) == 1) {
                        DrawRectangle(x * 10, y * 10, 10, 10, WHITE);
                    }
                }
            }
        EndDrawing();
    }

    CloseWindow();
    return 0;
}