#include "../../common_fast.h"

#include <termios.h>
#include <unistd.h>

int getch() {
    termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // no line buffering, no echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // restore
    return ch;
}

struct Context {

    using Coords = Map<StringView, Coord>;

    Coords coords;
    Map<StringView, bool> resolved;

    struct Rule {

        enum class Type { Relative, Between, Next };

        Coord getPosition(Coords &coords) const {

            Coord cache;

            switch (type) {
                case Type::Relative:
                    cache = value + coords[a];
                    break;
                case Type::Between:
                    cache = (coords[a] + coords[b]) / 2;
                    break;
                case Type::Next:
                    cache = coords[b] + (coords[b] - coords[a]);
                    break;
            }

            return cache;
        }

        bool canResolve(Map<StringView, bool> &resolved) const {
            switch (type) {
                case Type::Relative:
                    return resolved[a];
                case Type::Between:
                    return resolved[a] && resolved[b];
                    break;
                case Type::Next:
                    return resolved[a] && resolved[b];
                    break;
            }
        }

        Type type;
        Coord value;
        StringView loc;
        StringView a;
        StringView b;
    };

    Vector<Rule> rules;

    void mark(StringView name, Coord value) {
        coords[name] = value;
        resolved[name] = true;
    }

    void parse(auto lines) {

        for (auto line : lines) {
            auto parts = line | rv::split_string_view(' ');
            auto name = parts | rv::get0;
            auto part2 = parts | rv::get2;

            rules.push_back({});
            auto &rule = rules.back();

            if (part2 == "at") {
                mark(name, parts | rv::get3 | rv::to_coord);

            } else if (part2 == "between") {
                auto a = (parts | rv::get3);
                auto b = (parts | rv::get5);

                rule.type = Rule::Type::Between;
                rule.loc = name;
                rule.a = a;
                rule.b = b;

                rules.push_back({});
                auto &rule2 = rules.back();
                rule2.type = Rule::Type::Next;
                rule2.a = name;
                rule2.b = b;
                rule2.loc = a;

                rules.push_back({});
                auto &rule3 = rules.back();
                rule3.type = Rule::Type::Next;
                rule3.a = a;
                rule3.b = name;
                rule3.loc = b;

            } else {
                auto other = (parts | rv::get4);

                rule.loc = name;
                rule.type = Rule::Type::Relative;
                rule.a = other;
                rule.value = part2 | rv::to_coord;


                rules.push_back({});
                auto &rule2 = rules.back();
                rule2.type = Rule::Type::Relative;
                rule2.loc = other;
                rule2.a = name;
                rule2.value = rule.value * -1;
            }
        }
    }

    void finalize() {
    }

    void part1(auto lines) {

        // auto result = getLocation("SHOVEL")->getPosition();
        // log << "Part1: " << result << endl;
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
        context.parse(lines);
        context.part1(lines);
        context.part2(lines);
        context.finalize();
    }
}

int main() {
    // process("sample.txt");
    process("input.txt");
    return 0;
}
