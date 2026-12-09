// https://www.reddit.com/r/adventofcode/comments/1yek93t/2026_day_6_putting_it_all_together/

// Part 1 is tricky to talk about because if there were no part 2 then you don't need to reconstruct the grid.

// My algo is even simpler than BFS:

//     Scan all lights. Those connected to 2 or 3 other lights are the rounding box, remove them and clear the map of all references to them (like if those lights never existed)

//     repeat until you have only one entry. Left.

#include <string>
#include <string_view>
#include <ranges>
#include <charconv>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <cmath>

using namespace std::literals;

#include <iostream>
#include <iomanip>

namespace
{
    template <typename S>
    auto split_string(S const & text, bool skip_empty = true)
    {
        auto v = std::views::split(text, '\n')
               | std::views::filter([skip_empty] (auto && r) {return (skip_empty ? not r.empty() : true); })
               | std::views::transform([] (auto && r) {return std::string_view {r}; })
               ;
        return v;
    }

    auto get_connections(std::string const & puzzle)
    {
        // TODO: std::set is a bit overkill, maybe a dedicated struct?
        std::map<int, std::set<int>> connections {};

        for (auto i_ns: split_string(puzzle))
        {
            auto to_view = [] (auto && s) {return std::string_view {s};};
            auto s_to_i = [] (auto && s)
            {
                int i;
                std::string_view sv {s};
                auto d = sv.data();
                std::from_chars(d, d + s.size(), i);
                return i;
            };

            auto sid = i_ns.substr(0, i_ns.find('-'));
            auto sns = i_ns.substr(sid.size() + 1);
            int id = s_to_i(sid);
            for (auto nid: std::views::split(sns, ',') | std::views::transform(s_to_i))
            {
                connections[id].insert(nid);
                connections[nid].insert(id);
            }
        }

        return connections;
    }

    #if 0
    int part_1(std::string const & puzzle)
    {
        auto connections {get_connections(puzzle)};

        // Remove borders until one light is left.
        while (connections.size() > 1)
        {
            auto borders = connections
                         | std::views::filter([] (auto & kv) {return kv.second.size() < 4;})
                         | std::views::transform([] (auto & kv) {return kv.first;})
                         | std::ranges::to<std::set>();

            std::erase_if(connections, [&borders] (auto & kv) {return borders.contains(kv.first);});
            for (auto & kv: connections)
            {
                std::erase_if(kv.second, [&borders] (auto i) {return borders.contains(i);});
            }
        }

        return connections.begin()->first;
    }
    #endif

    template <typename T>
    struct Grid
    {
        std::size_t width, height;
        std::vector<T> buffer;

        Grid(std::size_t width, std::size_t height) : width(width), height(height), buffer(width * height)
        {
        }

        T & operator [] (std::size_t x, std::size_t y)
        {
            return buffer[y * width + x];
        }

        T operator [] (std::size_t x, std::size_t y) const
        {
            return buffer[y * width + x];
        }
    };

    int part_1(std::string const & puzzle)
    {
        auto connections = get_connections(puzzle);
        auto size = std::size_t(std::sqrt(connections.size()));
        Grid<int> grid {size, size};
        std::set<int> placed {};
        auto place = [&grid, &placed] (auto x, auto y, int i)
        {
            placed.insert(i);
            grid[x, y] = i;
        };

        // Place top left corner and one neighbor on the right (first row).
        {
            auto c = std::find_if(connections.begin(), connections.end(), [] (auto & kv) {return kv.second.size() == 2;})->first;
            auto e = *connections[c].begin();
            place(0, 0, c);
            place(1, 0, e);
        }
        // Continue to fill the first row.
        for (auto x = 2uz; x < size; ++x)
        {
            int p = grid[x - 1, 0];
            auto & ns = connections[p];
            int n = *std::find_if(ns.begin(), ns.end(), [&connections, &placed] (int n) {return connections[n].size() != 4 && !placed.contains(n);});
            place(x, 0, n);
        }
        // Fill the rest row by row.
        for (auto y = 1uz; y < size; ++y)
        {
            for (auto x = 0uz; x < size; ++x)
            {
                int t = grid[x, y - 1];
                auto & ns = connections[t];
                int n = *std::find_if(ns.begin(), ns.end(), [&placed] (int n) {return !placed.contains(n);});
                place(x, y, n);
            }
        }

        // {
        //     struct {std::size_t x, y;} light_123[3];
        //     for (auto y = 0uz; y < size; ++y)
        //     {
        //         for (auto x = 0uz; x < size; ++x)
        //         {
        //             int light = grid[x, y];
        //             if (light <= 3) {light_123[light - 1].x = x; light_123[light - 1].y = y;}
        //             std::cout << std::setw(4) << std::setfill('0') << light << ' ';
                    
        //         }
        //         std::cout << '\n';
        //     }
        //     std::cout << '\n';
        //     for (int i = 0; i < 3; ++i)
        //     {
        //         std::cout << "light #" << (i + 1) << ": " << light_123[i].x << ',' << light_123[i].y << '\n';
        //     }
        // }

        return grid[size / 2, size / 2];
    }
}

int main()
{
    std::string puzzle {(std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>()};

    std::cout << "part 1: " << part_1(puzzle) << '\n';

    return 0;
}
