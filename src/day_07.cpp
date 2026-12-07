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

    std::map<std::string, L> parse_locs(std::string const & puzzle)
    {
        std::map<std::string, L> locs {};

        // TODO: ugly parsing :(
        // for (auto loc: split_string(puzzle))
        // {
        //     auto name = loc.substr(0, loc.find(' '));
        //     static auto SB = " is between "sv;
        //     static auto SA = " is at "sv;
        //     static auto SR = " is "sv;
        //     if (loc.substr(name.size()).find(SB) != std::string_view::npos)
        //     {
        //         auto n1n2 = loc.substr(name.size() + SB.size());
        //         auto n1 = n1n2.substr(0, n1n2.find(' '));
        //         auto n2 = n1n2.substr(n1.size() + 5);
        //         // std::cout << "B: " << name << " / " << n1 << " / " << n2 << '\n';
        //         locs.emplace(std::string {name}, B {std::string {n1}, std::string {n2}});
        //     }
        //     else if (loc.substr(name.size()).find(SA) != std::string_view::npos)
        //     {
        //         auto xy = loc.substr(name.size() + SA.size());
        //         int x = std::stoi(std::string {xy.substr(0, xy.find(','))});
        //         int y = std::stoi(std::string {xy.substr(xy.find(',') + 1)});
        //         // std::cout << "A: " << name << " / " << x << " / " << y << '\n';
        //         locs.emplace(std::string {name}, A {x, y});
        //     }
        //     else
        //     {
        //         auto xyn = loc.substr(name.size() + SR.size());
        //         auto xy = xyn.substr(0, xyn.find(' '));
        //         auto n = xyn.substr(xyn.find('m') + 2);
        //         int x = std::stoi(std::string {xy.substr(0, xy.find(','))});
        //         int y = std::stoi(std::string {xy.substr(xy.find(',') + 1)});
        //         // std::cout << "R: " << name << " / " << n << " / " << x << " / " << y << '\n';
        //         locs.emplace(std::string {name}, R {std::string {n}, x, y});
        //     }
        // }

        static std::regex const is_at {R"(([A-Z]+) is at (\d+),(\d+))"};
        static std::regex const is_from {R"(([A-Z]+) is ([+-]\d+),([+-]\d+) from ([A-Z]+))"};
        static std::regex const is_between {R"(([A-Z]+) is between ([A-Z]+) and ([A-Z]+))"};

        for (auto loc: split_string(puzzle) | std::views::transform([] (auto && s) {return std::string {s};}))
        {
            std::smatch match;

            if (std::regex_search(loc, match, is_at))
            {
                locs.emplace(match[1].str(), A {.x = std::stoi(match[2].str()), .y = std::stoi(match[3].str())});
            }
            else if (std::regex_search(loc, match, is_from))
            {
                locs.emplace(match[1].str(), R {.from = match[4].str(), .dx = std::stoi(match[2].str()), .dy = std::stoi(match[3].str())});
            }
            else if (std::regex_search(loc, match, is_between))
            {
                locs.emplace(match[1].str(), B {.n1 = match[2].str(), .n2 = match[3].str()});
            }
        }
        for (auto & [name, loc]: locs)
        {
            std::cout << name << '\n';
        }

        return locs;
    }

    A part_1(std::string const & puzzle)
    {
        auto locs = parse_locs(puzzle);
        //std::vector<L> solve {};
        struct NL
        {
            std::string name;
            L loc;
        };

        // std::vector<NL> solve {};

        // solve.push_back({"SHOVEL", locs["SHOVEL"]});

        #if 0
        while (not solve.empty())
        {
            // auto [name, loc] = solve.back();
            // solve.pop_back();
            auto & [name, loc] = solve.back();
            
            std::visit(
                [] (auto && loc)
                {
                    using T = std::decay_t<decltype(loc)>;
                    if constexpr (std::is_same_v<T, B>)
                    {

                    }
                    else if constexpr (std::is_same_v<T, R>)
                    {

                    }
                    else
                    {

                    }
                    
                },
                loc
            );
        }
        #endif

        // return std::get<A>(locs["SHOVEL"]);
        return {0, 0};
    }

    void part_2(std::string const & puzzle)
    {
    }
}

int main()
{
    std::string puzzle {(std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>()};

    {auto [x, y] = part_1(puzzle); std::cout << "part 1: (" << x << ", " << y << ")\n";}
    // std::cout << "part 2: " << part_2(puzzle) << '\n';

    return 0;
}
