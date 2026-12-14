#pragma once

#include <iostream>
#include <string>
#include <format>
#include <list>
#include <exception>
#include <limits>
#include <algorithm>

using std::string, std::list, std::endl, std::format, std::stoul, std::stoi, std::stod;
using std::invalid_argument, std::out_of_range, std::cout, std::to_string, std::numeric_limits, std::size_t;

const string ERROR_MSG = "\nНеверный аргумент";

namespace valid
{
    class Validator
    {
        static bool falseout(string value)
        {
            cout << format("{}: {}", ERROR_MSG, value) << endl;
            return false;
        }

    public:
        // Можно ли привести string к double
        static bool is_double(string value)
        {
            if (value.empty())
            {
                return falseout(value);
            }

            size_t pos;
            try
            {
                stod(value, &pos);
            }
            catch (const invalid_argument& e)
            {
                return falseout(value);
            }
            catch (const out_of_range& e)
            {
                return falseout(value);
            }

            if (pos != value.size())
            {
                return falseout(value);
            }

            return true;
        }

        // Можно ли привести string к unsigned
        static bool is_unsigned(string value)
        {
            if (value.empty() || value.find('-') != string::npos)
            {
                return falseout(value);
            }

            size_t pos;
            unsigned long parsed{};
            try
            {
                parsed = stoul(value, &pos);
            }
            catch (const invalid_argument& e)
            {
                return falseout(value);
            }
            catch (const out_of_range& e)
            {
                return falseout(value);
            }

            if (pos != value.size() || parsed > numeric_limits<unsigned>::max())
            {
                return falseout(value);
            }

            return true;
        }

        // Можно ли привести string к int
        static bool is_int(string value)
        {
            if (value.empty())
            {
                return falseout(value);
            }

            size_t pos;
            try
            {
                stoi(value, &pos);
            }
            catch (const invalid_argument& e)
            {
                return falseout(value);
            }
            catch (const out_of_range& e)
            {
                return falseout(value);
            }

            if (pos != value.size())
            {
                return falseout(value);
            }

            return true;
        }

        // Можно ли привести string к bool
        static bool is_bool(string value)
        {
            list<string> example = {"1", "0"};
            if (std::ranges::find(example, value) != example.end())
            {
                return true;
            }
            return falseout(value);
        }

        // Входит ли число в диапазон [min, max]
        static bool is_in_range(unsigned value, unsigned min, unsigned max)
        {
            if (value >= min and value <= max)
            {
                return true;
            }
            return falseout(to_string(value));
        }
    };
}
