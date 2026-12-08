#include <string>
#include <string_view>
#include <ranges>
#include <regex>

using namespace std::literals;

#include <vector>
#include <map>
#include <variant>

#include <iostream>

namespace
{
    template <typename S>
    auto split_string(S const & text, bool skip_empty = true)
    {
        auto v = std::views::split(text, '\n')
               | std::views::filter([skip_empty] (auto r) {return (skip_empty ? not r.empty() : true); })
               | std::views::transform([] (auto r) {return std::string_view {r}; })
               ;
        return v;
    }

    struct A
    {
        int x, y;
    };

    struct R
    {
        std::string from;
        int dx, dy;
    };

    struct B
    {
        std::string n1, n2;
    };

    using L = std::variant<A, R, B>;

    auto parse_locs(std::string const & puzzle)
    {
        static std::regex const is_at {R"(([A-Z]+) is at (\d+),(\d+))"};
        static std::regex const is_from {R"(([A-Z]+) is ([+-]\d+),([+-]\d+) from ([A-Z]+))"};
        static std::regex const is_between {R"(([A-Z]+) is between ([A-Z]+) and ([A-Z]+))"};

        std::map<std::string, L> locs {};

        for (auto s: split_string(puzzle))
        {
            std::string loc {s};
            std::smatch match;

            if (std::regex_match(loc, match, is_at))
            {
                locs.emplace(match[1].str(), A {.x = std::stoi(match[2].str()), .y = std::stoi(match[3].str())});
            }
            else if (std::regex_match(loc, match, is_from))
            {
                locs.emplace(match[1].str(), R {.from = match[4].str(), .dx = std::stoi(match[2].str()), .dy = std::stoi(match[3].str())});
            }
            else if (std::regex_match(loc, match, is_between))
            {
                locs.emplace(match[1].str(), B {.n1 = match[2].str(), .n2 = match[3].str()});
            }
        }

        return locs;
    }

    // helper type for the visitor
    template<class... Ts>
    struct overloads : Ts... {using Ts::operator()...;};

    A part_1(std::string const & puzzle)
    {
        auto locs = parse_locs(puzzle);

        struct NL
        {
            std::string name;
            L loc;
        };

        std::vector<NL> solve {};

        solve.push_back({"SHOVEL", locs["SHOVEL"]});

        while (not solve.empty())
        {
            auto & [name, loc] = solve.back();

            const auto visit_b = [&name, &locs, &solve] (B & b)
            {
                auto n1 = std::get_if<A>(&locs[b.n1]);
                if (n1 == nullptr)
                {
                    solve.push_back({b.n1, locs[b.n1]});
                    return;
                }
                auto n2 = std::get_if<A>(&locs[b.n2]);
                if (n2 == nullptr)
                {
                    solve.push_back({b.n2, locs[b.n2]});
                    return;
                }
                locs[name] = A {(n1->x + n2->x) / 2, (n1->y + n2->y) / 2};
                solve.pop_back();
            };

            const auto visit_r = [&name, &locs, &solve] (R & r)
            {
                auto n = std::get_if<A>(&locs[r.from]);
                if (n == nullptr)
                {
                    solve.push_back({r.from, locs[r.from]});
                    return;
                }
                locs[name] = A {n->x + r.dx, n->y + r.dy};
                solve.pop_back();
            };

            const auto visitor = overloads
            {
                visit_b,
                visit_r,
                [&solve] (A & a) {solve.pop_back();}
            };

            std::visit(visitor, loc);
        }

        return std::get<A>(locs["SHOVEL"]);
    }
}

int main()
{
    std::string puzzle {(std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>()};

    {auto [x, y] = part_1(puzzle); std::cout << "part 1: " << x << ',' << y << '\n';}

    return 0;
}
