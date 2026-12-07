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

    struct Location {

        enum class Type { Unknown, Absolute, Relative, Between, Next };

        Coord getPosition() const {

            if (!cached) {
                switch (type) {
                    case Type::Absolute:
                        cache = value;
                        break;
                    case Type::Relative:
                        cache = value + a->getPosition();
                        break;
                    case Type::Between:
                        cache = (a->getPosition() + b->getPosition()) / 2;
                        break;
                    case Type::Next:
                        cache = b->getPosition() + (b->getPosition() - a->getPosition());
                        break;
                    case Type::Unknown:
                        return {-666, -666};
                        break;
                }

                cached = true;
            }
            return cache;
        }

        StringView name;
        Type type{Type::Unknown};
        Coord value;
        Location *a{nullptr};
        Location *b{nullptr};

        mutable Coord cache;
        mutable bool cached{false};
    };

    Map<StringView, Location *> locations;

    Location *getLocation(StringView name) {

        if (locations[name] == nullptr) {
            locations[name] = new Location(name);
        }

        return locations[name];
    }

    void parse(auto lines) {

        for (auto line : lines) {
            auto parts = line | rv::split_string_view(' ');
            auto name = parts | rv::get0;
            auto part2 = parts | rv::get2;
            auto location = getLocation(name);

            if (part2 == "at") {
                location->type = Location::Type::Absolute;
                location->value = parts | rv::get3 | rv::to_coord;
            } else if (part2 == "between") {
                auto a = getLocation(parts | rv::get3);
                auto b = getLocation(parts | rv::get5);

                location->type = Location::Type::Between;
                location->a = a;
                location->b = b;

                a->type = Location::Type::Next;
                a->a = location;
                a->b = b;

                b->type = Location::Type::Next;
                b->a = a;
                b->b = location;

            } else {
                auto other = getLocation(parts | rv::get4);
                location->type = Location::Type::Relative;
                location->a = other;
                location->value = part2 | rv::to_coord;
                other->type = Location::Type::Relative;
                other->a = location;
                other->value = location->value * -1;
            }
        }
    }

    void finalize() {
        for (auto kv : locations) {
            delete kv.second;
        }
    }

    void part1(auto lines) {

        auto result = getLocation("SHOVEL")->getPosition();
        log << "Part1: " << result << endl;
    }

    void part2(auto lines) {
        auto result{0_int64};

        Coord o{-100, -100};

        int z = 1000;

        log << locations["X"]->getPosition() << endl;

        return;

        while (true) {

            Map<Coord, bool> grid;
            system("clear");

            for (auto kv : locations) {

                if (!kv.second->cached) {
                    auto c = kv.second->getPosition();
                    grid[(c - o) / z] = true;

                    kv.second->cached = false;
                }

                // if (c.x && c.y) {
                //     for (auto kv2 : locations) {
                //         auto c2 = kv2.second->getPosition();

                //         if (c2.x && c2.y) {
                //             if (kv.first != kv2.first) {
                //                 auto delta = kv2.second->getPosition() - kv.second->getPosition();

                //                 if (delta.manhattan() == 2 && std::abs(delta.x) == 1 ) {
                //                     // log << kv.first << " vs " << kv2.first << " = " << delta << endl;
                //                     // log << kv.first << " = " << kv.second->getPosition() << endl;
                //                     // log << kv2.first << " = " << kv2.second->getPosition() << endl;
                //                 }
                //             }
                //         }
                //     }

                //     // log << kv.first << " = " << kv.second->getPosition() << endl;
                // }
            }

            for (int j = 0; j < 150; j++) {
                for (int i = 0; i < 500; i++) {
                    if (grid[{i, j}]) {
                        log << '#';
                    } else {
                        log << ' ';
                    }
                }

                log << endl;
            }

            log << "z=" << z << endl;
            char key = getch();

            switch (key) {
                case 'a':
                    o.x -= 10 * z;
                    break;
                case 'd':
                    o.x += 10 * z;
                    break;
                case 'w':
                    o.y -= 10 * z;
                    break;
                case 's':
                    o.y += 10 * z;
                    break;
                case '*':
                    z /= 1.1;
                    break;
                case '+':
                    if (z > 1)
                        z -= 1;
                    break;
                case '-':
                    z += 1;
                    break;
            }
        }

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
