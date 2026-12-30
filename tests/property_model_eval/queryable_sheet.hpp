/*
    Copyright 2008 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

#ifndef ADOBE_QUERUABLE_SHEET_HPP
#define ADOBE_QUERUABLE_SHEET_HPP

#include <adobe/config.hpp>

#include <deque>

#include <adobe/adam.hpp>
#include <adobe/adam_evaluate.hpp>
#include <adobe/any_regular.hpp>
#include <adobe/dictionary.hpp>
#include <adobe/implementation/adam_parser_impl.hpp>
#include <adobe/name.hpp>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

struct queryable_sheet_t {
    using index_t = closed_hash_map<name_t, std::size_t>;

    queryable_sheet_t(adam_parser& p);

    void reinitialize();

    void update();

    auto contributing() -> dictionary_t;

    auto inspect(const array_t& expression) -> any_regular_t;

    void set(const dictionary_t& dict);

    [[nodiscard]] auto name() const -> name_t { return sheet_name_m; }

    [[nodiscard]] auto cell_value() const -> const std::deque<any_regular_t>& { return value_m; }

    [[nodiscard]] auto cell_name() const -> const std::deque<name_t>& { return name_m; }

    [[nodiscard]] auto cell_active() const -> const std::deque<bool>& { return active_m; }

    [[nodiscard]] auto cell_contributors() const -> const std::deque<dictionary_t>& {
        return contributors_m;
    }

    [[nodiscard]] auto cell_priority_accessed() const -> const std::deque<bool>& {
        return priority_accessed_m;
    }

    [[nodiscard]] auto input_index() const -> const closed_hash_map<name_t, std::size_t>& {
        return input_index_m;
    }

    [[nodiscard]] auto interface_index() const -> const closed_hash_map<name_t, std::size_t>& {
        return interface_index_m;
    }

    [[nodiscard]] auto output_index() const -> const closed_hash_map<name_t, std::size_t>& {
        return output_index_m;
    }

    [[nodiscard]] auto invariant_index() const -> const closed_hash_map<name_t, std::size_t>& {
        return invariant_index_m;
    }

private:
    void begin_monitoring();

    auto setup_callbacks() -> adam_callback_suite_t;

    void add_interface_trap(const adam_callback_suite_t::add_interface_proc_t& original,
                            name_t cell_name,
                            bool linked,
                            const line_position_t& position1,
                            const array_t& initializer,
                            const line_position_t& position2,
                            const array_t& expression);

    void add_cell_trap(const adam_callback_suite_t::add_cell_proc_t& original,
                       adam_callback_suite_t::cell_type_t type,
                       name_t cell_name,
                       const line_position_t& position,
                       const array_t& expr_or_init);

    bool no_pure_outputs_m = true;
    sheet_t sheet_m;
    name_t sheet_name_m;

    index_t input_index_m;
    index_t interface_index_m;
    index_t output_index_m;
    index_t invariant_index_m;

    std::deque<any_regular_t> value_m;
    std::deque<name_t> name_m;
    std::deque<bool> active_m;
    std::deque<dictionary_t> contributors_m;
    std::deque<bool> priority_accessed_m;

    adam_parser& parser_m;
};

/**************************************************************************************************/
} // namespace adobe

/**************************************************************************************************/

#endif
