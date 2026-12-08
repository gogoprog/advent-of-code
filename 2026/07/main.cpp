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

static bool showX = false;

struct Context {

    using Coords = Map<StringView, Coord>;

    Coords coords;
    Map<StringView, bool> resolved;
    Set<StringView> resolvedSet;

    Map<Coord, Set<StringView>> grid;

    Map<StringView, Map<StringView, Coord>> relations;

    Map<StringView, StringView> aliases;

    void addRelation(StringView a, StringView b, Coord c) {
        relations[a][b] = c;
        relations[b][a] = c * -1;
        // log << "relation " << a << " & " << b << endl;
    }

    bool hasRelation(StringView a, StringView b) {
        if (relations.find(a) != relations.end()) {
            return relations[a].find(b) != relations[a].end();
        }
        return false;
    }

    StringView unalias(auto name) {
        auto r = aliases[name];
        if (r != "")
            return r;
        return name;
    }

    struct Rule {

        enum class Type { Relative, Between, Next };

        Type type;
        Coord value;
        StringView loc{"================"};
        StringView a;
        StringView b;

        void print() {
            log << loc << " ";
            switch (type) {
                case Type::Relative:
                    log << "relative to " << a;
                    break;
                case Type::Between:
                    log << "between " << a << " and " << b;
                    break;
                case Type::Next:
                    log << "next to " << a << " and " << b;
                    break;
            }

            log << endl;
        }
    };

    using Rules = Vector<Rule *>;

    Coord resolve(StringView name, const Set<StringView> done, const int depth = 0) {

        name = unalias(name);

        if (resolved[name]) {
            return coords[name];
        }

        if (done.find(name) != done.end())
            return {-1, -1};

        // if(depth > 16) {
        //     return {-1, -1};
        // }

        auto done2 = done;

        done2.insert(name);
        // log << name << " " << depth << endl;

        for (auto rule : rules) {
            auto a = unalias(rule->a);
            auto b = unalias(rule->b);
            auto l = unalias(rule->loc);

            Coord result{-1, -1};

            if (l == name) {
                switch (rule->type) {
                    case Rule::Type::Relative: {
                        auto ra = resolve(a, done2, depth + 1);
                        if (ra != Coord{-1, -1}) {
                            result = rule->value + resolve(a, done2, depth + 1);
                        }
                    } break;
                    case Rule::Type::Between: {
                        auto ra = resolve(a, done2, depth + 1);
                        if (ra != Coord{-1, -1}) {
                            auto rb = resolve(b, done2, depth + 1);
                            if (rb != Coord{-1, -1}) {
                                result = (ra + rb) / 2;
                            }
                        }
                    } break;
                    case Rule::Type::Next: {
                        auto ra = resolve(a, done2, depth + 1);
                        if (ra != Coord{-1, -1}) {
                            auto rb = resolve(b, done2, depth + 1);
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
        if (grid[value].size() > 0) {
            log << "WHAT ? " << grid[value] << " vs " << name << value << endl;

            for (auto other : grid[value]) {
                {
                    Rule &rule = *new Rule();
                    rules.push_back(&rule);
                    rule.type = Rule::Type::Relative;
                    rule.loc = name;
                    rule.a = other;
                    rule.value = {0, 0};
                }
                {
                    Rule &rule = *new Rule();
                    rules.push_back(&rule);
                    rule.type = Rule::Type::Relative;
                    rule.loc = other;
                    rule.a = name;
                    rule.value = {0, 0};
                }
            }
        }
        grid[value].insert(name);
        coords[name] = value;
        resolved[name] = true;
        resolvedSet.insert(name);

        if (value == Coord{0, 0}) {
            // log << "WOOOOT" << endl;
        }
    }

    void addRelative(auto name, auto other, auto value) {

        Rule &rule = *new Rule();
        rules.push_back(&rule);

        rule.type = Rule::Type::Relative;
        rule.loc = name;
        rule.a = other;
        rule.value = value;

        addRelation(name, other, rule.value);

        Rule &rule2 = *new Rule();
        rule2.type = Rule::Type::Relative;
        rule2.loc = other;
        rule2.a = name;
        rule2.value = rule.value * -1;
        rules.push_back(&rule2);
    }

    void parse(auto lines) {
        Map<Set<StringView>, Set<StringView>> betweens;
        Map<StringViews, Set<StringView>> nexts;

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

                betweens[{a, b}].insert(name);
                nexts[{name, a}].insert(b);
                nexts[{a, name}].insert(b);
                nexts[{b, a}].insert(name);

            } else {
                auto other = (parts | rv::get4);
                auto value = part2 | rv::to_coord;
                addRelative(name, other, part2 | rv::to_coord);
            }
        }

        for (auto kv : betweens) {
            auto name = *kv.second.begin();
            for (auto name2 : kv.second) {
                if (name != name2) {
                    aliases[name2] = name;
                }
            }
        }
        for (auto kv : nexts) {
            auto name = *kv.second.begin();
            for (auto name2 : kv.second) {
                if (name != name2) {
                    aliases[name2] = name;
                }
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

    Rules compute(auto start, auto end) {

        struct Node {
            StringView current;
            Set<StringView> path;
            Rules rules;
        };

        Queue<Node> q;
        q.push({{start}, {start}});

        Map<StringView, bool> visited;

        while (!q.empty()) {
            const auto node = q.front();
            q.pop();

            if (node.current == end) {
                return node.rules;
            }

            if (visited[node.current]) {
                continue;
            }

            visited[node.current] = true;

            for (auto rule : rules) {

                auto l = rule->loc;
                auto a = rule->a;
                auto b = rule->b;

                auto check_add = [&](auto a) {
                    if (a != node.current) {
                        if (a != "") {
                            if (node.path.find(a) == node.path.end()) {
                                auto copy = node;
                                copy.current = a;
                                copy.path.insert(a);
                                copy.rules.push_back(rule);
                                q.push(copy);
                            }
                        }
                    }
                };

                if (l == node.current) {
                    check_add(a);
                    check_add(b);
                }
            }
        }

        return {};
    }

    void part2(auto lines) {

        auto copyrules = rules;

        log << resolvedSet.size() << endl;

        // auto rr = compute("KSHV", "STGTN");
        // log << rr.size() << endl;

        // for (auto rule : rules) {
        //     resolve(rule->loc, {});
        //     resolve(rule->a, {});
        //     resolve(rule->b, {});
        // }

        for (int i = 0; i < 2; ++i) {
            auto r = resolve("X", {});
            log << resolvedSet.size() << r << endl;
        }

        // return;

        for (auto start : resolvedSet) {
            // log << "======================= testing " << start << endl;

            auto rules = compute(start, "X");
            if (rules.size() > 0) {
                // log << "OK! " << coords[start] << endl;

                int invalid = 0;

                for (auto rule : rules) {
                    // rule->print();

                    auto test = [&](auto a) {
                        if (a != "") {
                            auto r = resolve(a, {});
                            if (r == Coord{-1, -1}) {
                                invalid++;
                                // log << "because of " << a << endl;
                            }
                        }
                    };

                    test(rule->a);
                    test(rule->b);

                    // log << (valid ? "valid" : "invalid") << endl;

                    // if (!valid) {
                    // break;
                    // }
                    if (invalid)
                        break;
                }

                if (invalid != 0) {
                    // log << start << " invalid because of " << invalid << endl;
                }
                if (!invalid) {
                    log << start << " VALID " << endl;
                }
            }
        }

        for (int i = 0; i < 2; ++i) {
            auto r = resolve("X", {});
            log << resolvedSet.size() << r << endl;
        }

        // q.push_back({{X}}

        // for (auto rule : rules) {

        //     auto r = resolve(rule->loc, {});
        //     if (r != Coord{-1, -1}) {

        //     }
        // }
        Coord r;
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
    // process("sample.txt");
    process("input.txt");
    return 0;
}
