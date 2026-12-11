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
    using Resolved = Map<StringView, bool>;
    Resolved resolved;
    Set<StringView> resolvedSet;

    Map<StringView, StringView> aliases;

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

    struct Equation {
        Map<StringView, float> coeffs;
        Coord result;

        Set<StringView> terms;

        bool operator!=(const Equation &other) const {
            return coeffs != other.coeffs || result != other.result || terms != other.terms;
        }

        bool operator<(const Equation &other) const {
            return coeffs < other.coeffs;
        }

        void set(StringView name, float coeff) {
            assert(name != "");
            terms.insert(name);
            coeffs.erase(name);
            coeffs.insert({name, coeff});
        }

        float getCoeff(StringView name) const {
            if (terms.contains(name)) {
                return (*coeffs.find(name)).second;
            }
            return 0;
        }

        void print() const {
            for (auto kv : coeffs) {
                log << " + " << kv.second << " " << kv.first;
            }
            log << " = " << result << endl;
        }

        bool solvable() const {
            int diffzero = 0;
            for (auto kv : coeffs) {
                if (kv.second != 0)
                    diffzero++;
            }

            return diffzero == 1;
        }

        bool solvable2(Resolved &resolved) const {
            int r = 0;
            for (auto t : terms) {
                if (resolved[t])
                    r++;
            }

            return terms.size() - r == 1;
        }

        void clean() {
            auto copy = coeffs;
            for (auto kv : copy) {
                if (kv.second == 0) {
                    terms.erase(kv.first);
                    coeffs.erase(kv.first);
                }
            }

            float c = (*coeffs.begin()).second;

            for (auto &kv : coeffs) {
                if (std::abs(kv.second) != std::abs(c))
                    return;
            }

            for (auto &kv : coeffs) {
                kv.second /= c;
            }
        }

        Equation add(const Equation &other, const float fa, const float fb) const {
            Equation result = *this;

            for (auto kv : other.coeffs) {
                result.set(kv.first, getCoeff(kv.first) * fa + kv.second * fb);
            }

            result.result = this->result * fa + other.result * fb;

            result.clean();

            return result;
        }
    };

    bool solve(const Equation &eq) {
        if (eq.solvable()) {
            for (auto kv : eq.coeffs) {
                if (kv.second != 0) {
                    if (!resolved[kv.first]) {
                        eq.print();
                        mark(kv.first, eq.result / kv.second);
                        log << "solved " << kv.first << eq.result / kv.second << endl;
                    }
                    return true;
                }
            }
        } else if (eq.solvable2(resolved)) {
            Coord r = eq.result;
            StringView todo;
            for (auto t : eq.terms) {
                if (!resolved[t]) {
                    todo = t;
                } else {
                    r = r - coords[t] * eq.getCoeff(t);
                }
            }

            assert(todo != "");

            r = r / eq.getCoeff(todo);

            mark(todo, r);
            log << "solved " << todo << r << endl;
            return true;
        }

        return false;
    }

    using Rules = Vector<Rule *>;
    using Equations = Vector<Equation *>;

    Rules rules;
    Equations equations;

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
                    log << name << result << endl;
                    mark(name, result);
                    return result;
                }
            }
        }

        return {-1, -1};
    }

    void mark(StringView name, Coord value) {
        coords[name] = value;
        resolved[name] = true;
        resolvedSet.insert(name);
    }

    void addRelative(auto name, auto other, auto value) {

        Rule &rule = *new Rule();
        rules.push_back(&rule);

        rule.type = Rule::Type::Relative;
        rule.loc = name;
        rule.a = other;
        rule.value = value;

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

            auto &equation = *new Equation();

            if (part2 == "at") {
                auto coord = parts | rv::get3 | rv::to_coord;
                mark(name, parts | rv::get3 | rv::to_coord);

                equation.set(name, 1);
                equation.result = coord;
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

                // (a + b)/2 = c
                // a + b = 2c
                // a + b - 2c = 0

                equation.set(name, -2);
                equation.set(a, 1);
                equation.set(b, 1);

                equation.result = {0, 0};

            } else {
                auto other = (parts | rv::get4);
                auto value = part2 | rv::to_coord;
                addRelative(name, other, value);

                // a = b + x
                // a - b = - x

                equation.set(name, 1);
                equation.set(other, -1);
                equation.result = value;
            }

            equations.push_back(&equation);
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
        for (auto equation : equations) {
            delete equation;
        }
    }

    void part1(auto lines) {
        resolve("A", {});
        auto r = resolve("SHOVEL", {});
        log << "Part1: " << r << endl;
    }

    // d betwen e and b
    // (e+b)/2 = d
    // e + b = 2d
    // -2d + e + b = 0

    void resolve2(StringView from) {

        Set<Equation> allequations;

        Map<Pair<Equation, Equation>, bool> done;

        for (auto eq : equations) {
            allequations.insert(*eq);
        }

        Set<StringView> required;
        required.insert(from);

        while (!resolved[from]) {

            auto copy = allequations;
            log << copy.size() << endl;

            for (const auto &eq : copy) {

                // bool skip = true;

                // for (auto req : required) {
                //     if (eq.terms.contains(req)) {
                //         skip = false;
                //     }
                // }

                // if (skip)
                //     continue;

                // for (auto term : eq.terms) {
                //     required.insert(term);
                // }

                if (solve(eq)) {
                    allequations.erase(eq);
                    continue;
                }

                // if (eq.terms.size() <= 1) {
                //     continue;
                // }

                for (const auto &eq2 : copy) {
                    if (eq2.terms.size() > 0) {
                        if (eq != eq2 && !done[{eq, eq2}]) {
                            auto &terms1 = eq.terms;
                            auto &terms2 = eq2.terms;

                            done[{eq, eq2}] = true;

                            if (terms1.size() >= terms2.size()) {

                                // if (std::includes(terms1.begin(), terms1.end(), terms2.begin(), terms2.end())) {
                                for (const auto &t2 : terms2) {
                                    if (terms1.contains(t2)) {
                                        auto n = t2;
                                        auto a = eq2.getCoeff(n);
                                        auto b = eq.getCoeff(n);

                                        assert(a);
                                        assert(b);

                                        auto new_eq = eq.add(eq2, 1, -b / a);

                                        if (new_eq.terms.size() <= 3)
                                            if (!allequations.contains(new_eq)) {
                                                // eq.print();
                                                // log << " includes ";
                                                // eq2.print();
                                                // log << " \tnew: ";
                                                // new_eq.print();
                                                allequations.insert(new_eq);
                                                // log << allequations.size() << endl;
                                            }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        for (auto eq : allequations) {
            eq.print();
        }
    }

    void part2(auto lines) {

        resolved.clear();
        resolvedSet.clear();
        coords.clear();

        resolve2("X");
        Coord r = coords["X"];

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
