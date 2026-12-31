#include <iostream>
#include <string>
#include <Windows.h>
//#undef max
#include <random>
//#include <limits>
#include <fstream>
struct worldElement
{
    int red;
    int green;
    int blue;
    int lightFarness;
    int brightness;
    bool isSolid;
    bool isLiquid = false;
    char symb;
};
worldElement* elements = new worldElement[3600]{};
byte* saveWorld(worldElement elements[]) {
    byte* ret = new byte[32768];
    for (int i = 0; i < 3600; i++) {
        worldElement w = elements[i];
        byte* obj = new byte[8]{(byte)w.red, (byte)w.green, (byte)w.blue, (byte)w.lightFarness, (byte)w.brightness, (byte)w.isSolid, (byte)w.isLiquid, (byte)w.symb};
        for (int i2 = 0; i2 < 8; i2++)ret[i * 8 + i2] = obj[i2];
    }
    ret[32767] = '\0';
    return ret;
}
worldElement* loadWorld(byte bytes[]) {
    worldElement* elements = new worldElement[3600];
    for (int b = 0; b < 3600; b++) {
        elements[b].red = bytes[b * 8];
        elements[b].green = bytes[b * 8 + 1];
        elements[b].blue = bytes[b * 8 + 2];
        elements[b].lightFarness = bytes[b * 8 + 3];
        elements[b].brightness = bytes[b * 8 + 4];
        elements[b].isSolid = bytes[b * 8 + 5];
        elements[b].isLiquid = bytes[b * 8 + 6];
        elements[b].symb = bytes[b * 8 + 7];
    }
    return elements;
}
worldElement* tick(worldElement elements[]) {
    worldElement* ret = elements;
    for (int x = 0; x < 120; x++) {
        for (int y = 0; y < 30; y++) {
            int pos = y * 120 + x;
            ret[pos].brightness = 0;
            if (ret[pos].isLiquid) {
                try {
                    if (!ret[pos + 120].isSolid) ret[pos + 120] = ret[pos];
                    else {
                        if (!ret[pos - 1].isSolid && x != 0) ret[pos - 1] = ret[pos];
                        if (!ret[pos + 1].isSolid && x != 119) ret[pos + 1] = ret[pos];
                    }
                }
                catch (std::exception) { continue; }
            }
            /*if (ret[pos].lightFarness > 0) {
                for (int lx = 0; lx < ret[pos].lightFarness; lx++) {
                    for (int ly = 0; ly < ret[pos].lightFarness; ly++) {
                        int fness = std::sqrt(lx * lx + ly * ly);
                        try { int p2 = pos - (120 * ly) - x; int nbg = 20 * (fness / ret[pos].lightFarness); if (ret[p2].brightness < nbg) ret[p2].brightness = nbg; }
                        catch(std::exception){}
                        try { int p2 = pos + (120 * ly) + x; int nbg = 20 * (fness / ret[pos].lightFarness); if (ret[p2].brightness < nbg) ret[p2].brightness = nbg; }
                        catch (std::exception) {}
                        try { int p2 = pos - (120 * ly) + x; int nbg = 20 * (fness / ret[pos].lightFarness); if (ret[p2].brightness < nbg) ret[p2].brightness = nbg; }
                        catch (std::exception) {}
                        try { int p2 = pos + (120 * ly) - x; int nbg = 20 * (fness / ret[pos].lightFarness); if (ret[p2].brightness < nbg) ret[p2].brightness = nbg; }
                        catch (std::exception) {}
                    }
                }
            }*/
        }
    }
    return ret;
}
std::string render(worldElement elements[], int px, int py) {
    std::string ret = "";
    for (int y = 0; y < 30; y++) {
        for (int x = 0; x < 120; x++) {
            if (x == px && y == py) {
                ret += "\x1b[38;2;0;0;0;48;2;255;255;255mP\x1b[0m";
                continue;
            }
            else {
                int elementPos = y * 120 + x;
                int r = elements[elementPos].red + elements[elementPos].brightness;
                int g = elements[elementPos].green + elements[elementPos].brightness;
                int b = elements[elementPos].blue + elements[elementPos].brightness;
                std::string red = (r < 255) ? std::to_string(r) : "255";
                std::string green = (g < 255) ? std::to_string(g) : "255";
                std::string blue = (b < 255) ? std::to_string(b) : "255";
                char symb = (elements[elementPos].symb == NULL) ? ' ' : elements[elementPos].symb;
                if (elements[elementPos].lightFarness > 3 && symb == ' ') symb = '@';
                ret += "\x1b[48;2;" + red + ";" + green + ";" + blue + "m\x1b[38;2;0;0;0m" + symb + "\x1b[0m";
            }
        }
        ret += "\n";
    }
    ret += "\n";
    return ret;
}
worldElement* genWorld(long seed) {
    worldElement* ret = new worldElement[3600]{};
    std::mt19937 gen(seed);
    std::uniform_int_distribution<int> dist(0, 10);
    worldElement air;
    air.red = 100;
    air.green = 200;
    air.blue = 255;
    air.isSolid = false;
    air.brightness = 0;
    air.lightFarness = 0;
    worldElement grass;
    grass.red = 100;
    grass.green = 255;
    grass.blue = 110;
    grass.isSolid = true;
    grass.brightness = 0;
    grass.lightFarness = 0;
    worldElement dirt;
    dirt.red = 100;
    dirt.green = 55;
    dirt.blue = 45;
    dirt.isSolid = true;
    dirt.brightness = 0;
    dirt.lightFarness = 0;
    worldElement stone;
    stone.red = 100;
    stone.green = 100;
    stone.blue = 100;
    stone.isSolid = true;
    stone.brightness = 0;
    stone.lightFarness = 0;
    int* heightMap = new int[120]{};
    for (int x = 0; x < 120; x++) {
        try {
            heightMap[x] = dist(gen);
            if (!(x + 3 > 119) && !(x - 3 < 0)) {
                heightMap[std::abs(x - 1)] += (heightMap[x] / 1.25);
                heightMap[std::abs(x + 1)] += (heightMap[x] / 1.25);
                heightMap[std::abs(x - 2)] += (heightMap[x] / 1.5);
                heightMap[std::abs(x + 2)] += (heightMap[x] / 1.5);
                heightMap[std::abs(x - 3)] += heightMap[x] / 2;
                heightMap[std::abs(x + 3)] += heightMap[x] / 2;
            }
        }
        catch (std::exception e) {
            continue; 
        }
    }
    for (int x = 0; x < 120; x++) {
        for (int y = 0; y < 30; y++) {
            try {
                int pos = y * 120 + x;
                if (30 - y < heightMap[x] - 6) ret[pos] = stone;
                if (30 - y < heightMap[x] - 3) ret[pos] = dirt;
                else if (30 - y < heightMap[x]) ret[pos] = grass;
                else ret[pos] = air;
            }
            catch (std::exception e) { continue; }
        }
    }
    /*for (int x = 0; x < 120; x++) {
        for (int y = 0; y < 30; y++) {
            int pos = y * 120 + x;
            if (y < 20) {
                ret[pos].red = 100;
                ret[pos].green = 200;
                ret[pos].blue = 255;
                ret[pos].isSolid = false;
                ret[pos].brightness = 0;
                ret[pos].lightFarness = 0;
            }
            else {
                ret[pos].red = 100;
                ret[pos].green = 255;
                ret[pos].blue = 110;
                ret[pos].isSolid = true;
                ret[pos].brightness = 0;
                ret[pos].lightFarness = 0;
            }
        }
    }*/
    return ret;
}
int px = 0;
int py = 0;
int pa = 0;
worldElement selectedBlock;
int main()
{
    selectedBlock.red = 100;
    selectedBlock.green = 255;
    selectedBlock.blue = 110;
    selectedBlock.isSolid = true;
    selectedBlock.brightness = 0;
    selectedBlock.lightFarness = 0;
    std::string seed;
    std::cout << "type seed: ";
    std::cin >> seed;
    elements = genWorld(std::stol(seed));
    DWORD dwordMode = 0;
    GetConsoleMode(GetStdHandle(STD_OUTPUT_HANDLE), &dwordMode);
    dwordMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(GetStdHandle(STD_OUTPUT_HANDLE), dwordMode);
    while (true) {
        elements = tick(elements);
        std::cout << "\x1b[?25l";
        std::cout << "\x1b[H" << render(elements, px, py);
        if (!elements[(py + 1) * 120 + px].isSolid) py++;
        if ((GetAsyncKeyState('D')) & 0x8000) px++;
        if ((GetAsyncKeyState('A')) & 0x8000) px--;
        if ((GetAsyncKeyState(VK_SPACE)) && 0x8000) py -= 2;
        if ((GetAsyncKeyState(VK_RIGHT)) && 0x8000) pa = 0;
        else if ((GetAsyncKeyState(VK_UP)) && 0x8000) pa = 1;
        else if ((GetAsyncKeyState(VK_LEFT)) && 0x8000) pa = 2;
        else if ((GetAsyncKeyState(VK_DOWN)) && 0x8000) pa = 3;
        if ((GetAsyncKeyState('E')) && 0x8000) {
            try {
                switch (pa) {
                case 0: {
                    elements[py * 120 + px + 1] = selectedBlock;
                    break;
                }
                case 1: {
                    elements[(py - 1) * 120 + px] = selectedBlock;
                    break;
                }
                case 2: {
                    elements[py * 120 + px - 1] = selectedBlock;
                    break;
                }
                case 3: {
                    elements[(py + 1) * 120 + px] = selectedBlock;
                    break;
                }
                }
            }
            catch(std::exception e) {

            }
        }
        if ((GetAsyncKeyState('I')) && 0x8000) {
            FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
            std::cin.clear();
            //std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "red: ";
            std::string red;
            std::cin >> red;
            selectedBlock.red = std::stoi(red);
            std::cout << "green: ";
            std::string green;
            std::cin >> green;
            selectedBlock.green = std::stoi(green);
            std::cout << "blue: ";
            std::string blue;
            std::cin >> blue;
            selectedBlock.blue = std::stoi(blue);
            std::string l;
            /*std::cout << "light power";
            std::cin >> l;
            selectedBlock.lightFarness = std::stoi(l);*/
            std::cout << "is solid?(y/n)";
            std::string a;
            std::cin >> a;
            selectedBlock.isSolid = a == "y";
            std::cout << "is liquid?(y/n)";
            std::string a2;
            std::cin >> a2;
            selectedBlock.isLiquid = a2 == "y";
            std::cout << "symbol(optional)";
            char symb;
            std::cin >> symb;
            selectedBlock.symb = symb;
            //selectedBlock.lightFarness = 0;
        }
        if ((GetAsyncKeyState('C')) && 0x8000) {
            switch (pa) {
            case 0: {
                selectedBlock = elements[py * 120 + px + 1];
                break;
            }
            case 1: {
                selectedBlock = elements[(py - 1) * 120 + px];
                break;
            }
            case 2: {
                selectedBlock = elements[py * 120 + px - 1];
                break;
            }
            case 3: {
                selectedBlock = elements[(py + 1) * 120 + px];
                break;
            }
            }
        }
        if ((GetAsyncKeyState('S') && 0x8000) && (GetAsyncKeyState(VK_CONTROL) && 0x8000)) {
            FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
            std::cin.clear();
            std::cout << "type name of save: ";
            std::string sn;
            std::cin >> sn;
            std::ofstream sf;
            sf.open(sn + ".lss", std::ios::binary);
            sf.write(reinterpret_cast<const char*>(saveWorld(elements)), 32768);
        }
        if ((GetAsyncKeyState('L') && 0x8000) && (GetAsyncKeyState(VK_CONTROL) && 0x8000)) {
            FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
            std::cin.clear();
            std::cout << "type name of save: ";
            std::string sn;
            std::cin >> sn;
            std::ifstream sf;
            sf.open(sn + ".lss", std::ios::binary);
            byte* bytes = new byte[32768];
            sf.read(reinterpret_cast<char*>(bytes), 32768);
            elements = loadWorld(bytes);
        }
        Sleep(33);
    }
}