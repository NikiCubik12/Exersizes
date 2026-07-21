#include <iostream>
#include <string>
#include <fstream>
#include <vector>

union Data {int i; float f; char c; short s;};

struct Recording {char type; Data data;};

void Write(const Recording& rec)
{
    std::ofstream out;
    out.open("./test.bin", std::ios::binary);
    out.write((char*)&rec.type, sizeof(char));
    switch (rec.type)
    {
        case 'i':
            out.write((char*)&rec.data.i, sizeof(int));
            break;
        case 'f':
            out.write((char*)&rec.data.f, sizeof(float));
            break;
        case 'c':
            out.write((char*)&rec.data.c, sizeof(char));
            break;
        case 's':
            out.write((char*)&rec.data.c, sizeof(char));
            break;
    }
    out.close();
}

void Read(Recording& rec)
{
    std::ifstream in;
    in.open("./test.bin", std::ios::binary);
    if (!in.is_open()) return;
    in.read((char*)&rec.type, sizeof(char));
    switch (rec.type)
    {
        case 'i':
            in.read((char*)&rec.data.i, sizeof(int));
            break;
        case 'f':
            in.read((char*)&rec.data.f, sizeof(float));
            break;
        case 'c':
            in.read((char*)&rec.data.c, sizeof(char));
            break;
        case 's':
            in.read((char*)&rec.data.c, sizeof(char));
            break;
    }
    in.close();
}

int main()
{
    Recording record;
    record.type = 'i';
    record.data.i = 4;
    Write(record);
    record.data.i = 234;
    Read(record);
    std::cout << record.type << std::endl;
    std::cout << record.data.i << std::endl;
    return 0;
}