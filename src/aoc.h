#include <string>
#include <string_view>

// #include <sstream>

// std::string result;

// std::istringstream iss(input);

// for (std::string line; std::getline(iss, line); )
// {
//     result += ">> " + line + "\n";
// }

// struct Lines
// {
//     std::string txt;
//     std::string::size_type pos = 0;

//     std::string_view next()
//     {
//         auto p = txt.find_first_of('\n', pos);
//         if (p != std::string::npos)
//         {
//             auto cs = txt.c_str();
//             auto sv = std::string_view {cs + pos, p - pos};
//             return sv;
//         }
//     }
// };

