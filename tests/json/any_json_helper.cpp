/*
    Copyright 2005-2013 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

// stdc++
#include <any>
#include <array>
#include <cassert>
#include <iostream>
#include <iterator>
#include <string>
#include <typeinfo>
#include <unordered_map>
#include <utility>
#include <vector>

// boost
#include <doctest/doctest.h>

// asl
#include <adobe/algorithm/lower_bound.hpp>
#include <adobe/algorithm/sort.hpp>
#include <adobe/json.hpp>

/**************************************************************************************************/

using namespace std;
using namespace adobe;

/**************************************************************************************************/

struct any_json_helper_t {
    using value_type = any;
    using key_type = string;
    using string_type = string;
    using object_type = unordered_map<key_type, value_type>;
    using array_type = vector<value_type>;
    using pair_type = object_type::value_type;

    static auto type(const value_type& x) -> json_type {
        struct type_table_t {
            const std::type_info* type_info_;
            json_type type_;
        };

        struct projection_t {
            auto operator()(const type_table_t& x) const -> const std::type_info& {
                return *x.type_info_;
            }
        };

        static const auto table{[]() -> array<type_table_t, 6> {
            array<type_table_t, 6> result{
                {{.type_info_ = &typeid(object_type), .type_ = json_type::object},
                 {.type_info_ = &typeid(array_type), .type_ = json_type::array},
                 {.type_info_ = &typeid(string_type), .type_ = json_type::string},
                 {.type_info_ = &typeid(double), .type_ = json_type::number},
                 {.type_info_ = &typeid(bool), .type_ = json_type::boolean},
                 {.type_info_ = &typeid(void), .type_ = json_type::null}}};

            adobe::sort(result, adobe::less(), projection_t{});

            return result;
        }()};

        auto p = adobe::lower_bound(table, x.type(), adobe::less(), projection_t{});
        assert((p != end(table)) && (projection_t{}(*p) == x.type()) &&
               "invalid type for serialization");

        return p->type_;
    }

    template <typename T>
    static auto as(const value_type& x) -> const T& {
        return any_cast<const T&>(x);
    }

    static void move_append(object_type& obj, key_type& key, value_type& value) {
        obj.emplace(std::move(key), std::move(value));
    }
    static void append(string_type& str, const char* f, const char* l) { str.append(f, l); }
    static void move_append(array_type& array, value_type& value) {
        array.push_back(std::move(value));
    }
};

/**************************************************************************************************/

TEST_CASE("any_json_helper_smoke") {
    std::cout << "-=-=- any_json_helper_smoke -=-=-\n";
    any x = json_parser<any_json_helper_t>(reinterpret_cast<const char*>(u8R"raw(
        [
            42,
            12.536,
            -20.5,
            -1.375e+112,
            3.1415926535897932384626433832795028841971693993751058209,
            null,
            {
                "Country": "US",
                "State": "CA",
                "Address": "",
                "Longitude": -122.3959,
                "Zip": "94107",
                "City": "SAN FRANCISCO",
                "Latitude": 37.7668,
                "precision": "zip"
            },
            {
                "precision": "zip",
                "Latitude": 37.371991,
                "City": "SUNNYVALE",
                "Zip": "94085",
                "Longitude": -122.02602,
                "Address": "",
                "State": "CA",
                "Country": "US"
            }
        ]
    )raw"))
                .parse();

    json_generator<any_json_helper_t, ostream_iterator<char>>(ostream_iterator<char>(cout))
        .generate(x);

    cout << '\n';
}

/******************************************************************************/
