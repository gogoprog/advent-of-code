#include "../../common_fast.h"

struct Context {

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

            if (part2 == "acc") {
                if (part3 == "+") {
                    auto p1 = part4 | rv::to_int;

                    if (part5 == "if") {
                        auto p2 = part8 | rv::to_int;

                        if (part7 == "<") {
                            auto func = [=](auto acc) {
                                if (acc < p2)
                                    acc += p1;
                                return acc;
                            };
                            funcs.push_back(func);
                        } else {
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

                if (part5 == "if") {
                    auto p2 = part8 | rv::to_int;

                    if (part7 == "<") {
                        auto func = [=](auto acc) {
                            if (acc < p2)
                                acc = p1 - acc;
                            return acc;
                        };
                        funcs.push_back(func);
                    } else {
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
        }
    }

    Int64 run(Int64 v) const {
        Int64 acc = v;

        for (auto func : funcs) {
            acc = func(acc);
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

        for (Int64 i = -200000000; i < 200000000; ++i) {

            if(run(i) == 2026) {
                result++;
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
    process("input.txt");
    return 0;
}
