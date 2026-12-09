#include <string>
#include <string_view>
#include <ranges>
#include <regex>

#include <variant>
#include <vector>
#include <map>

using namespace std::literals;

#include <iostream>
#include <cassert>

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

    using Loc = std::variant<A, R, B>;

    auto parse_locs(std::string const & puzzle)
    {
        static std::regex const is_at {R"(([A-Z]+) is at (\d+),(\d+))"};
        static std::regex const is_from {R"(([A-Z]+) is ([+-]\d+),([+-]\d+) from ([A-Z]+))"};
        static std::regex const is_between {R"(([A-Z]+) is between ([A-Z]+) and ([A-Z]+))"};

        std::map<std::string, Loc> locs {};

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

    template<class... Ts>
    struct Visit : Ts... {using Ts::operator ()...;};

    #if 0
    void find_light(std::map<std::string, Loc> & locs, std::string const & id)
    {
        struct Light
        {
            std::string id;
            Loc loc;
        };

        std::vector<Light> lights {};

        lights.push_back({id, locs[id]});

        // Assume that queried locs are always satisfied (would create a zero'ed A otherwise).
        while (not lights.empty())
        {
            auto & [id, loc] = lights.back();

            // A's are not expected.
            const auto visit_a = [] (A &) {throw;};
        
            const auto visit_b = [&id, &locs, &lights] (B & b)
            {
                assert(locs.contains(b.n1) and locs.contains(b.n2));
                auto n1 = std::get_if<A>(&locs[b.n1]);
                if (n1 == nullptr)
                {
                    lights.push_back({b.n1, locs[b.n1]});
                    return;
                }
                auto n2 = std::get_if<A>(&locs[b.n2]);
                if (n2 == nullptr)
                {
                    lights.push_back({b.n2, locs[b.n2]});
                    return;
                }
                locs[id] = A {(n1->x + n2->x) / 2, (n1->y + n2->y) / 2};
                lights.pop_back();
            };

            const auto visit_r = [&id, &locs, &lights] (R & r)
            {
                assert(locs.contains(r.from));
                auto n = std::get_if<A>(&locs[r.from]);
                if (n == nullptr)
                {
                    lights.push_back({r.from, locs[r.from]});
                    return;
                }
                locs[id] = A {n->x + r.dx, n->y + r.dy};
                lights.pop_back();
            };

            std::visit(Visit {visit_a, visit_b, visit_r}, loc);
        }
    }
#endif

    A part_1(std::string const & puzzle)
    {
        auto locs = parse_locs(puzzle);

        struct Light
        {
            std::string id;
            Loc loc;
        };

        std::vector<Light> lights {};

        lights.push_back({"SHOVEL", locs["SHOVEL"]});

        // Assume that queried locs are always satisfied (would create a zero'ed A otherwise).
        while (not lights.empty())
        {
            auto & [id, loc] = lights.back();

            // A's are not expected.
            const auto visit_a = [] (A &) {/*throw;*/};
        
            const auto visit_b = [&id, &locs, &lights] (B & b)
            {
                // assert(locs.contains(b.n1) and locs.contains(b.n2));
                auto n1 = std::get_if<A>(&locs[b.n1]);
                if (n1 == nullptr)
                {
                    lights.push_back({b.n1, locs[b.n1]});
                    return;
                }
                auto n2 = std::get_if<A>(&locs[b.n2]);
                if (n2 == nullptr)
                {
                    lights.push_back({b.n2, locs[b.n2]});
                    return;
                }
                locs[id] = A {(n1->x + n2->x) / 2, (n1->y + n2->y) / 2};
                lights.pop_back();
            };

            const auto visit_r = [&id, &locs, &lights] (R & r)
            {
                assert(locs.contains(r.from));
                auto n = std::get_if<A>(&locs[r.from]);
                if (n == nullptr)
                {
                    lights.push_back({r.from, locs[r.from]});
                    return;
                }
                locs[id] = A {n->x + r.dx, n->y + r.dy};
                lights.pop_back();
            };

            std::visit(Visit {visit_a, visit_b, visit_r}, loc);
        }

        return std::get<A>(locs["SHOVEL"]);
    }

    A part_2(std::string const & puzzle)
    {
        // auto locs = parse_locs(puzzle);

        // const auto print = Visit
        // {
        //     [] (A & a) {std::cout << "A -> " << a.x << ',' << a.y << '\n';},
        //     [] (B & b) {std::cout << "B -> " << b.n1 << '/' << b.n2 << '\n';},
        //     [] (R & r) {std::cout << "R -> " << r.from << '\n';}
        // };

        // for (auto & [id, loc]: locs)
        // {
        //     std::cout << id << ": ";
        //     std::visit(print, loc);
        //     std::cout << '\n';
        // }

        // HF is between WQGKGN and X
        // find_light(locs, "WQGKGN");
        // std::visit(print, locs["WQGKGN"]);
        // std::visit(print, locs["HF"]);

        // return std::get<A>(locs["X"]);
        return {-1, -1};
    }
}

int main()
{
    std::string puzzle {(std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>()};

    {auto [x, y] = part_1(puzzle); std::cout << "part 1: " << x << ',' << y << '\n';}
    {auto [x, y] = part_2(puzzle); std::cout << "part 2: " << x << ',' << y << '\n';}

    return 0;
}
