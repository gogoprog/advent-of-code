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
                case Type::Next:
                    return resolved[a] && resolved[b];
            }

            assert(false);
            return false;
        }

        void filleRequired(Set<StringView> &required) {
            switch (type) {
                case Type::Relative:
                    required.insert(a);
                    break;
                case Type::Between:
                    required.insert(a);
                    required.insert(b);
                    break;
                case Type::Next:
                    required.insert(a);
                    required.insert(b);
                    break;
            }
        }

        Type type;
        Coord value;
        StringView loc{"PORRRRRUT"};
        StringView a;
        StringView b;
    };

    Vector<Rule *> rules;

    void mark(StringView name, Coord value) {
        coords[name] = value;
        resolved[name] = true;
        resolvedSet.insert(name);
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

    Coord resolve(auto target) {

        Set<StringView> required;

        required.insert(target);

        while (true) {
            auto before = required;
            for (auto name : before) {
                for (auto rule : rules) {
                    if (rule->loc == name) {
                        // log << name << endl;
                        rule->filleRequired(required);
                    }
                }
            }

            if (required == before) {
                break;
            }
        }

        log << required << endl;

        while (!required.empty()) {

            for (auto name : required) {
                if (resolved[name]) {
                    required.erase(name);
                    break;
                }

                int count = 0;
                bool skip = false;
                for (auto rule : rules) {

                    if (!resolved[rule->loc] && rule->canResolve(resolved)) {
                        mark(rule->loc, rule->getPosition(coords));
                        // log << "resolved : " << rule->loc << endl;
                        required.erase(rule->loc);
                        skip = true;
                        break;
                    }

                    if (rule->loc == name) {
                        count++;
                        // break;
                    }
                }

                if (skip)
                    break;

                // if (count > 1)
                //     log << name << " -> " << count << endl;
            }
        }

        // log << required << endl;

        // log << coords << endl;

        return coords[target];
    }

    void resolveAll() {

        Set<Rule *> rules_left;

        for (auto rule : rules) {
            rules_left.insert(rule);
        }

        while (true) {

            log << resolvedSet.size() << endl;
            int before = resolvedSet.size();

            for (auto rule : rules_left) {
                if (!resolved[rule->loc] && rule->canResolve(resolved)) {
                    mark(rule->loc, rule->getPosition(coords));
                    log << "resolved : " << rule->loc << endl;
                    rules_left.erase(rule);
                    break;
                }
            }

            if (resolvedSet.size() == before)
                break;
        }

        for (auto rule : rules_left) {
            log << rule->loc << " " << int(rule->type) << " " << rule->a << " " << rule->b << endl;
        }

        // log << coords << endl;
    }

    void part1(auto lines) {
        auto r = resolve("SHOVEL");
        log << "Part1: " << r << endl;
    }

    void part2(auto lines) {

        // mark("X", {0,0});
        // mark("SDQV", {0,0});
        resolveAll();
        // auto r = resolve("X");
        // log << "Part2: " << r << endl;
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
