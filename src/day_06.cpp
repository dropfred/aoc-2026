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

    template <typename T>
    struct Grid
    {
        std::size_t width, height;
        std::vector<T> buffer;

        Grid(std::size_t width, std::size_t height, T value = T {}) : width(width), height(height), buffer(width * height, value)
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

        // Solve somewhat like an irl puzzle:
        // First row: pick a corner and place it in the top left.
        {
            auto c = std::find_if(connections.begin(), connections.end(), [] (auto & kv) {return kv.second.size() == 2;})->first;
            place(0, 0, c);
        }
        // Continue to fill the first row.
        for (auto x = 1uz; x < size; ++x)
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

        return grid[size / 2, size / 2];
    }
}

int main()
{
    std::string puzzle {(std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>()};

    std::cout << "part 1: " << part_1(puzzle) << '\n';

    return 0;
}
