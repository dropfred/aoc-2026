#include <string>
#include <string_view>
#include <ranges>
#include <vector>
#include <deque>
#include <set>
#include <array>
#include <numeric>

using namespace std::literals;
using namespace std::string_literals;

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

    template <typename S>
    auto split_map(S const & text)
    {
        auto v = std::views::split(text, "\n\n"sv)
               | std::views::transform([] (auto r) {return std::string_view {r}; })
               ;
        return v;
    }

    template <typename T>
    struct Grid
    {
        std::size_t width, height;
        std::vector<T> buffer;

        Grid(std::size_t width, std::size_t height, T value = T {}) : width(width), height(height), buffer(width * height, value)
        {
        }

        std::size_t get_width() const {return width;}
        std::size_t get_height() const {return height;}

        T & operator [] (std::size_t x, std::size_t y)
        {
            return buffer[y * width + x];
        }

        T operator [] (std::size_t x, std::size_t y) const
        {
            return buffer[y * width + x];
        }

        T * data() {return buffer.data();}
        T const * data() const {return buffer.data();}
    };

    using Maze = Grid<char>;

    struct P
    {
        int x, y;
        bool operator < (P const & p) const
        {
            return std::array {x, y} < std::array {p.x, p.y};
        }
    };

    std::size_t distance(Maze const & maze, std::size_t start_x, std::size_t start_y)
    {
        struct PD
        {
            P p;
            std::size_t d;
        };

        std::deque<PD> distance {};
        std::set<P> visited {};

        distance.emplace_back(P {int(start_x), int(start_y)}, 0uz);
        visited.emplace(int(start_x), int(start_y));

        while (not distance.empty())
        {
            auto [p, d] = distance.front();
            distance.pop_front();

            if (maze[p.x, p.y] == 'S')
            {
                return d;
            }

            std::array<int, 2> dxy[] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
            for (auto [dx, dy]: dxy) // ko
            {
                int nx = p.x + dx, ny = p.y + dy;
                if ((nx >= 0) && (nx < maze.get_width()) && (ny >= 0) && (ny < maze.get_height()) && (maze[nx, ny] != '#'))
                {
                    P n {nx, ny};
                    if (not visited.contains(n))
                    {
                        visited.insert(n);
                        distance.emplace_back(n, d + 1);
                    }
                }
            }
        }

        return 0;
    }

    std::size_t part_1(std::string const & puzzle)
    {
        std::vector<std::size_t> distances {};

        for (auto map: split_map(puzzle))
        {
            std::size_t total = 0;
            auto rs = split_string(map) | std::ranges::to<std::vector>();
            Maze maze {rs[0].size(), rs.size()};

            std::vector<P> robots;
            for (auto y = 0uz; y < rs.size(); ++y)
            {
                for (auto x = 0uz; x < rs[0].size(); ++x)
                {
                    auto c = rs[y][x];
                    if (c == '@') robots.push_back(P {int(x), int(y)});
                    maze[x, y] = c;
                }
            }
            
            for (auto [x, y]: robots)
            {
                total += distance(maze, x, y);
            }

            distances.push_back(total);
        }

        return std::reduce(distances.begin(), distances.end(), 1uz, std::multiplies<std::size_t>{});
    }
}

int main()
{
    std::string puzzle {(std::istreambuf_iterator<char>(std::cin)), std::istreambuf_iterator<char>()};

    std::cout << "part 1: " << part_1(puzzle) << '\n';

    return 0;
}
