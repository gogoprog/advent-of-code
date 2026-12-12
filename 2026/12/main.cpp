#include "../../common_fast.h"

struct Context {

    struct Room {
        char name;
        Grid recursive;
        Grid mundane;
        int size;
    };

    Map<char, Room> rooms;

    void parse(auto content) {

        auto parts = content | rv::split_sv("\n\n\n");

        for (auto part : parts) {
            auto blocks = part | rv::split_sv("\n\n");

            auto title = blocks | rv::get0 | rv::split_sv('\n') | rv::get0 | rv::split_sv(" ") | rv::get1;

            auto rec = blocks | rv::get1 | rv::split_sv('\n');
            auto mun = blocks | rv::get2 | rv::split_sv('\n');

            Room room;
            room.name = title[1];
            room.recursive.parse(rec);
            room.mundane.parse(mun);
            room.size = room.recursive.width;

            rooms[room.name] = room;
        }
    }

    void part1(auto lines) {
        auto result{0_int64};

        log << "Part1: " << result << endl;
    }

    void part2(auto lines) {
        auto result{0_int64};

        log << "Part2: " << result << endl;
    }
};

void process(const char *filename) {
    log << "Processing " << filename << endl;
    auto content = getFileContent(filename);
    auto lines = rs::split_string_view(content, '\n');
    {
        Context context;
        context.parse(content);
        context.part1(lines);
        context.part2(lines);
    }
}

int main() {
    process("sample.txt");
    // process("input.txt");
    return 0;
}
