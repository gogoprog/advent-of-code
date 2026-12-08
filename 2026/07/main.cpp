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
    Set<StringView> resolvedSet;

    struct Rule {

        enum class Type { Relative, Between, Next };

        Type type;
        Coord value;
        StringView loc{"================"};
        StringView a;
        StringView b;
    };

    Coord resolve(StringView name, const Set<StringView> done) {

        if (resolved[name]) {
            return coords[name];
        }

        if (done.find(name) != done.end())
            return {-1, -1};

        auto done2 = done;

        done2.insert(name);
        log << name << done << endl;

        for (auto rule : rules) {
            auto a = rule->a;
            auto b = rule->b;
            auto l = rule->loc;

            Coord result{-1, -1};

            if (l == name) {
                switch (rule->type) {
                    case Rule::Type::Relative: {
                        auto ra = resolve(a, done2);
                        if (ra != Coord{-1, -1}) {
                            result = rule->value + resolve(a, done2);
                        }
                    } break;
                    case Rule::Type::Between: {
                        auto ra = resolve(a, done2);
                        if (ra != Coord{-1, -1}) {
                            auto rb = resolve(b, done2);
                            if (rb != Coord{-1, -1}) {
                                result = (resolve(a, done2) + resolve(b, done2)) / 2;
                            }
                        }
                    } break;
                    case Rule::Type::Next: {
                        auto ra = resolve(a, done2);
                        if (ra != Coord{-1, -1}) {
                            auto rb = resolve(b, done2);
                            if (rb != Coord{-1, -1}) {
                                result = rb + (rb - ra);
                            }
                        }
                    } break;
                }

                if (result != Coord{-1, -1}) {
                    mark(name, result);
                    return result;
                }
            }
        }

        return {-1, -1};
    }

    Vector<Rule *> rules;

    void mark(StringView name, Coord value) {
        coords[name] = value;
        resolved[name] = true;
        resolvedSet.insert(name);

        if (value == Coord{0, 0}) {
            // log << "WOOOOT" << endl;
        }
    }

    void parse(auto lines) {

        for (auto line : lines) {
            auto parts = line | rv::split_string_view(' ');
            auto name = parts | rv::get0;
            auto part2 = parts | rv::get2;

            if (part2 == "at") {
                mark(name, parts | rv::get3 | rv::to_coord);

            } else if (part2 == "between") {
                Rule &rule = *new Rule();
                rules.push_back(&rule);

                auto a = (parts | rv::get3);
                auto b = (parts | rv::get5);

                rule.type = Rule::Type::Between;
                rule.loc = name;
                rule.a = a;
                rule.b = b;

                Rule &rule2 = *new Rule();
                rule2.type = Rule::Type::Next;
                rule2.loc = a;
                rule2.a = name;
                rule2.b = b;

                Rule &rule3 = *new Rule();
                rule3.type = Rule::Type::Next;
                rule3.loc = b;
                rule3.a = a;
                rule3.b = name;

                rules.push_back(&rule2);
                rules.push_back(&rule3);

            } else {
                Rule &rule = *new Rule();
                rules.push_back(&rule);
                auto other = (parts | rv::get4);

                rule.type = Rule::Type::Relative;
                rule.loc = name;
                rule.a = other;
                rule.value = part2 | rv::to_coord;

                Rule &rule2 = *new Rule();
                rule2.type = Rule::Type::Relative;
                rule2.loc = other;
                rule2.a = name;
                rule2.value = rule.value * -1;

                rules.push_back(&rule2);
            }
        }
    }

    void finalize() {
        for (auto rule : rules) {
            delete rule;
        }
    }

    void part1(auto lines) {
        auto r = resolve("SHOVEL", {});
        log << "Part1: " << r << endl;
    }

    void part2(auto lines) {
        auto r = resolve("X", {});
        log << "Part2: " << r << endl;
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
    process("sample.txt");
    process("input.txt");
    return 0;
}
