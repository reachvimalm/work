#include <iostream>
#include <cstring>
#include <vector>
#include <unordered_map>
#include <stdint.h>
#include <optional>
#include <list>
#include <iterator>
#include <algorithm>
#include <memory>
#include <atomic>
#include <assert.h>
#include <ranges>
#include <fstream>
#include <type_traits>
#include <spanstream>
using namespace std;

#include <charconv>
#include <cstdint>
#include <iostream>
#include <iterator>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>

using FieldT = std::variant<uint64_t, std::string_view, double>;

struct IntT    { using TypeT = uint64_t; };
struct StringT { using TypeT = std::string_view; };
struct DoubleT { using TypeT = double; };

using TypeVariant = std::variant<IntT, StringT, DoubleT>;

std::unordered_map<std::string_view, TypeVariant> TypeStorage = {
    {"F1", IntT{}},
    {"F2", StringT{}},
    {"F3", DoubleT{}},
    {"F4", StringT{}},
};

// Helper to parse a string_view into the compile-time target type T
template <typename T>
T parseValue(std::string_view sv)
{
    if constexpr (std::is_same_v<T, std::string_view>) {
        return sv;
    } else {
        T result{};
        std::from_chars(sv.data(), sv.data() + sv.size(), result);
        return result;
    }
}

struct FixParser
{
    std::unordered_map<std::string_view, FieldT> myMap;

    void parseIt(const std::string& val)
    {
        for (auto entry : val | std::views::split('|'))
        {
            std::string_view oneField(entry.begin(), entry.end());
            auto fieldSubRanges = oneField | std::views::split('=');

            auto first1 = fieldSubRanges.begin();
            if (first1 == fieldSubRanges.end()) continue;

            auto second1 = std::next(first1);
            if (second1 == fieldSubRanges.end()) continue;

            std::string_view key((*first1).begin(), (*first1).end());
            std::string_view rawVal((*second1).begin(), (*second1).end());

            auto typeIt = TypeStorage.find(key);
            if (typeIt == TypeStorage.end()) continue;

            // std::visit bridges the runtime variant to compile-time Tag::TypeT
            std::visit([&](auto tag) {
                using TargetType = typename decltype(tag)::TypeT;
                myMap.emplace(key, parseValue<TargetType>(rawVal));
            }, typeIt->second);
        }
    }
};

int main()
{
    std::string str1 = "F1=56|F2=efefe|F3=78.0|F4=fg45";
    FixParser parser;
    parser.parseIt(str1);

    // Verify stored variant types and values
    for (const auto& [k, v] : parser.myMap) {
        std::cout << k << " -> ";
        std::visit([](const auto& x) { std::cout << x << '\n'; }, v);
    }

    return 0;
}
