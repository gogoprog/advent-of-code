#include "../../common_fast.h"

struct Context {

    using Range = Coord64;

    using Ranges = Vector<Range>;

    struct Instruction {

        enum class Type {
            Addition,
            Substraction,
        };

        enum class Condition { None, Greater, Lesser };

        Type type;
        Condition condition{Condition::None};
        Int64 a;
        Int64 b;

        Int64 process(Int64 acc) const {
            switch (condition) {
                case Condition::None:
                    break;
                case Condition::Greater:
                    if (acc <= b)
                        return acc;
                    break;
                case Condition::Lesser:
                    if (acc >= b)
                        return acc;
                    break;
            }

            switch (type) {
                case Type::Addition:
                    return acc + a;
                case Type::Substraction:
                    return a - acc;
            }

            assert(false);
            return 0;
        }

        void revert(Ranges &ranges) const {

            auto copy = ranges;

            switch (type) {
                case Type::Addition:
                    for (auto &range : ranges) {
                        range.x -= a;
                        range.y -= a;
                    }
                    break;
                case Type::Substraction:
                    for (auto &range : ranges) {
                        range.x = a - range.x;
                        range.y = a - range.y;
                    }
                    break;
            }

            return;

            int o = 0;

            switch (condition) {
                case Condition::None:
                    break;
                case Condition::Greater: {
                    for (auto &r : copy) {

                        if (b - 0 < r.y)
                            r.y = b - o;
                        ranges.push_back(r);
                    }
                } break;
                case Condition::Lesser: {
                    for (auto &r : copy) {

                        if (b + o > r.x)
                            r.x = b + o;
                        ranges.push_back(r);
                    }
                } break;
            }
        }
    };

    Vector<Instruction> instructions;
    Vector<Function<Int64(Int64)>> funcs;

    void parse(auto lines) {

        for (auto line : lines) {

            auto parts = line | rv::split_string_view(' ');

            auto part0 = parts | rv::get0;
            auto part1 = parts | rv::get1;
            auto part2 = parts | rv::get2;
            auto part3 = parts | rv::get3;
            auto part4 = parts | rv::get4;
            auto part5 = parts | rv::get5;
            auto part6 = parts | rv::get6;
            auto part7 = parts | rv::get7;
            auto part8 = parts | rv::get8;

            Instruction instr;

            if (part2 == "acc") {
                if (part3 == "+") {
                    auto p1 = part4 | rv::to_int;

                    instr.type = Instruction::Type::Addition;
                    instr.a = p1;

                    if (part5 == "if") {
                        auto p2 = part8 | rv::to_int;
                        instr.b = p2;

                        if (part7 == "<") {
                            instr.condition = Instruction::Condition::Lesser;
                            auto func = [=](auto acc) {
                                if (acc < p2)
                                    acc += p1;
                                return acc;
                            };
                            funcs.push_back(func);
                        } else {
                            instr.condition = Instruction::Condition::Greater;
                            auto func = [=](auto acc) {
                                if (acc > p2)
                                    acc += p1;
                                return acc;
                            };
                            funcs.push_back(func);
                        }

                    } else {
                        auto func = [=](auto acc) { return acc + p1; };
                        funcs.push_back(func);
                    }
                }
            } else {
                auto p1 = part2 | rv::to_int;

                instr.type = Instruction::Type::Substraction;
                instr.a = p1;

                if (part5 == "if") {
                    auto p2 = part8 | rv::to_int;

                    instr.b = p2;

                    if (part7 == "<") {

                        instr.condition = Instruction::Condition::Lesser;
                        auto func = [=](auto acc) {
                            if (acc < p2)
                                acc = p1 - acc;
                            return acc;
                        };
                        funcs.push_back(func);
                    } else {

                        instr.condition = Instruction::Condition::Greater;
                        auto func = [=](auto acc) {
                            if (acc > p2)
                                acc = p1 - acc;
                            return acc;
                        };
                        funcs.push_back(func);
                    }

                } else {
                    auto func = [=](auto acc) { return p1 - acc; };
                    funcs.push_back(func);
                }
            }

            instructions.push_back(instr);
        }
    }

    Int64 run(Int64 v) const {
        Int64 acc = v;

        // for (auto func : funcs) {
        //     acc = func(acc);
        // }

        for (auto &instr : instructions) {
            acc = instr.process(acc);
        }

        return acc;
    }

    void part1(auto lines) {
        auto result{0_int64};

        result = run(2026);

        log << "Part1: " << result << endl;
    }

    void part2(auto lines) {
        auto result{0_int64};

        Vector<Range> ranges;

        ranges.push_back({2026, 2026});

        int test = 2;

        for (int i = instructions.size() - 1; i >= 0; --i) {

            log << i << "-------------------" << endl;
            instructions[i].revert(ranges);
            log << ranges << endl;

            if (i <= instructions.size() - test)
                break;
        }

        for (auto &r : ranges) {

            for (int c = 0; c < 2; c++) {
                Int64 acc = r[c];
                for (int i = instructions.size() - test - 1; i < instructions.size(); ++i) {
                    acc = instructions[i].process(acc);
                }
                log << acc << endl;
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
    }
}

int main() {
    process("sample.txt");
    // process("input.txt");
    return 0;
}
