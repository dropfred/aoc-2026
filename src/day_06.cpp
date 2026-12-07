// https://www.reddit.com/r/adventofcode/comments/1yek93t/2026_day_6_putting_it_all_together/

// Part 1 is tricky to talk about because if there were no part 2 then you don't need to reconstruct the grid.

// My algo is even simpler than BFS:

//     Scan all lights. Those connected to 2 or 3 other lights are the rounding box, remove them and clear the map of all references to them (like if those lights never existed)

//     repeat until you have only one entry. Left.

#include <string>
#include <string_view>
#include <ranges>
// #include <utility>
#include <charconv>
#include <vector>
#include <algorithm>

using namespace std::literals;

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

    // struct Light
    // {
    //     int id;
    //     int neighbors[4] = {0};
    // };

    // int part_1(std::string const & puzzle)
    // {
    //     auto to_view = [] (auto && s) {return std::string_view {s};};
    //     // auto s_to_i = [] (auto && s) {return std::stoi(std::string {s});};
    //     auto s_to_i = [] (auto && s) {int i; auto d = s.data(); std::from_chars(d, d + s.size(), i); return i;};
    //     auto num_ns = [] (Light const & light)
    //     {
    //         return int(light.neighbors[0] != 0) + int(light.neighbors[1] != 0) + int(light.neighbors[2] != 0) + int(light.neighbors[3] != 0);
    //     };

    //     std::vector<Light> lights {0};
    //     for (auto i_ns: split_string(puzzle))
    //     {
    //         Light light {};
    //         auto id = i_ns.substr(0, i_ns.find('-'));
    //         light.id = s_to_i(id);
    //         std::cout << light.id << '\n';
    //         auto ns = i_ns.substr(id.size() + 1);
    //         for (auto [i, id]: std::views::enumerate(std::views::split(ns, ',') | std::views::transform(to_view)))
    //         {
    //             // std::cout << "    " << id << '\n';
    //             light.neighbors[i] = s_to_i(id);
    //             std::cout << "  " << light.neighbors[i] << '\n';
    //         }
    //         lights.push_back(light);
    //     }

    //     // std::sort(lights.begin(), lights.end(), [num_ns] (auto && a, auto && b) {return num_ns(a) < num_ns(b);});
    //     // for (auto & light: lights)
    //     // {
    //     //     std::cout << light.id << '\n';
    //     // }
    //     auto m = std::partition(lights.begin(), lights.end(), [num_ns] (auto && light) {return num_ns(light) == 4;});
    //     std::cout << "<<<<\n";
    //     for (auto i = std::begin(lights), ie = m; i != ie; ++i)
    //     {
    //         std::cout << i->id << ": " << num_ns(*i) << '\n';
    //     }
    //     std::cout << "----\n";
    //     for (auto i = m, ie = std::end(lights); i != ie; ++i)
    //     {
    //         std::cout << i->id << ": " << num_ns(*i) << '\n';
    //     }


    //     return 0;
    // }

    int part_1(std::string const & puzzle)
    {
        std::map<int, std::set<int>> connections {};
        for (auto i_ns: split_string(puzzle))
        {
            auto s_to_i = [] (auto && s) {int i; auto d = s.data(); std::from_chars(d, d + s.size(), i); return i;};

            auto sid = i_ns.substr(0, i_ns.find('-'));
            // int id = s_to_i(id);
            auto sns = i_ns.substr(sid.size() + 1);
            // std::set<int>> cs {};
            int id = s_to_i(sid);
            int ns[4] = 0;
            int nns = 0;
            // for (auto [i, id]: std::views::enumerate(std::views::split(ns, ',') | std::views::transform(to_view)))
            for (auto sid: std::views::split(ns, ',') | std::views::transform(to_view))
            {
                // cs.insert(s_to_i(id));
                auto nid = s_to_i(sid);
                connections[id].insert(nid);
                connections[nid].insert(id);
            }
            

        }

        return 0;
    }

    int part_2(std::string const & puzzle)
    {
        return 0;
    }
}

int main()
{
    std::string puzzle {(std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>()};

    std::cout << "part 1: " << part_1(puzzle) << '\n';
    std::cout << "part 2: " << part_2(puzzle) << '\n';

    return 0;
}
