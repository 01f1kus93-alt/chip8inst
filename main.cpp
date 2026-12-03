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
    uint16_t I = 0;
    uint16_t opcode;
    int PC = 0x200;

    public:

    uint8_t getPixel(int x, int y) { return display[x][y]; }

    void loadROM(const char* filename) {
        std::ifstream file(filename, std::ios::binary | std::ios::ate);
        std::streamsize fileSize = file.tellg();
        file.seekg(0, std::ios::beg);
        file.read(reinterpret_cast<char*>(&RAM[0x200]), fileSize);
        file.close();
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
            default:
                std::cout<<"err";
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

    cpu.loadROM("maze.ch8");
    while(!WindowShouldClose()){
        for(int i = 0; i<opForFrame; i++) {
            cpu.cycle();
        }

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