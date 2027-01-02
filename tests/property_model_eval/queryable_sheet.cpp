/*
    Copyright 2008 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

#include "queryable_sheet.hpp"
#include <adobe/adam_evaluate.hpp>
#include <adobe/any_regular.hpp>
#include <adobe/implementation/adam_parser_impl.hpp>
#include <adobe/name.hpp>

#include <cstddef>
#include <functional>
#include <vector>

/**************************************************************************************************/

using namespace std::placeholders;

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

queryable_sheet_t::queryable_sheet_t(adam_parser& p) : parser_m(p) {
    //  attach the VM to the sheet.
    sheet_m.machine_m.set_variable_lookup([ObjectPtr = &sheet_m](auto&& PH1) -> auto {
        return ObjectPtr->get(std::forward<decltype(PH1)>(PH1));
    });

    parser_m.adam_callback_suite_m = setup_callbacks();
    (void)parser_m.is_sheet_specifier(sheet_name_m);
    begin_monitoring();
}

/**************************************************************************************************/

void queryable_sheet_t::begin_monitoring() {
    name_t dummy("queryable_sheet_dummy_cell");
    sheet_m.add_interface(dummy, false, line_position_t(), array_t(), line_position_t(), array_t());

    update();

    for (queryable_sheet_t::index_t::iterator iter = interface_index_m.begin(),
                                              e = interface_index_m.end();
         iter != e; ++iter) {
        std::size_t i(iter->second);
        name_t& name(name_m[i]);
        sheet_m.monitor_enabled(name, nullptr, nullptr,
                                [&capture0 = active_m[i]](auto&& PH1) -> auto {
                                    adobe::assign()(std::forward<decltype(PH1)>(PH1), capture0);
                                });

        std::vector<name_t> v;
        v.push_back(name);
        sheet_m.monitor_enabled(dummy, &v[0], 1 + &v[0],
                                [&capture0 = priority_accessed_m[i]](auto&& PH1) -> auto {
                                    adobe::assign()(std::forward<decltype(PH1)>(PH1), capture0);
                                });

        /*
        binding to a reference to an any_regular_t is not working with Clang 14 and the gnu
        standard library. Using a lambda instead.

        sheet_m.monitor_value(name, std::bind(adobe::assign(), _1, std::ref(value_m[i])));
        */
        sheet_m.monitor_value(
            name, [i, this](const any_regular_t& value) -> void { value_m[i] = value; });

        sheet_m.monitor_contributing(
            name, dictionary_t(), [&capture0 = contributors_m[i]](auto&& PH1) -> auto {
                adobe::assign()(std::forward<decltype(PH1)>(PH1), capture0);
            });
    }

    for (queryable_sheet_t::index_t::iterator iter = output_index_m.begin(),
                                              e = output_index_m.end();
         iter != e; ++iter) {
        std::size_t i(iter->second);

        // sheet_m.monitor_value(name_m[i], std::bind(adobe::assign(), _1, std::ref(value_m[i])));
        sheet_m.monitor_value(
            name_m[i], [i, this](const any_regular_t& value) -> void { value_m[i] = value; });

        sheet_m.monitor_contributing(
            name_m[i], dictionary_t(), [&capture0 = contributors_m[i]](auto&& PH1) -> auto {
                adobe::assign()(std::forward<decltype(PH1)>(PH1), capture0);
            });
    }
    for (queryable_sheet_t::index_t::iterator iter = invariant_index_m.begin(),
                                              e = invariant_index_m.end();
         iter != e; ++iter) {
        std::size_t i(iter->second);
        // sheet_m.monitor_value(name_m[i], std::bind(adobe::assign(), _1, std::ref(value_m[i])));
        sheet_m.monitor_value(
            name_m[i], [i, this](const any_regular_t& value) -> void { value_m[i] = value; });
    }
}

/**************************************************************************************************/

void queryable_sheet_t::update() { sheet_m.update(); }

/**************************************************************************************************/

void queryable_sheet_t::reinitialize() { sheet_m.reinitialize(); }

/**************************************************************************************************/

auto queryable_sheet_t::contributing() -> dictionary_t { return sheet_m.contributing(); }

/**************************************************************************************************/

void queryable_sheet_t::set(const dictionary_t& d) {
    sheet_m.set(d);
    for (dictionary_t::const_iterator i = d.begin(), e = d.end(); i != e; ++i) {
        queryable_sheet_t::index_t::iterator in_iter(input_index_m.find(i->first));
        if (in_iter != input_index_m.end()) value_m[in_iter->second] = i->second;
    }
}

/**************************************************************************************************/

auto queryable_sheet_t::inspect(const array_t& expression) -> any_regular_t {
    return sheet_m.inspect(expression);
}

/**************************************************************************************************/

auto queryable_sheet_t::setup_callbacks() -> adam_callback_suite_t {
    adam_callback_suite_t callbacks(adobe::bind_to_sheet(sheet_m));
    callbacks.add_cell_proc_m = [this, capture0 = callbacks.add_cell_proc_m](auto&& PH1, auto&& PH2,
                                                                             auto&& PH3, auto&& PH4,
                                                                             auto&&...) -> auto {
        add_cell_trap(capture0, std::forward<decltype(PH1)>(PH1), std::forward<decltype(PH2)>(PH2),
                      std::forward<decltype(PH3)>(PH3), std::forward<decltype(PH4)>(PH4));
    };
    callbacks.add_interface_proc_m = [this, capture0 = callbacks.add_interface_proc_m](
                                         auto&& PH1, auto&& PH2, auto&& PH3, auto&& PH4, auto&& PH5,
                                         auto&& PH6, auto&&...) -> auto {
        add_interface_trap(capture0, std::forward<decltype(PH1)>(PH1),
                           std::forward<decltype(PH2)>(PH2), std::forward<decltype(PH3)>(PH3),
                           std::forward<decltype(PH4)>(PH4), std::forward<decltype(PH5)>(PH5),
                           std::forward<decltype(PH6)>(PH6));
    };
    return callbacks;
}

/**************************************************************************************************/

/*
   Place interface cells in the cache, as they are being added to the sheet.
*/

void queryable_sheet_t::add_interface_trap(
    const adam_callback_suite_t::add_interface_proc_t& original,
    name_t cell_name,
    bool linked,
    const line_position_t& position1,
    const array_t& initializer,
    const line_position_t& position2,
    const array_t& expression) {
    original(cell_name, linked, position1, initializer, position2, expression, std::string(),
             std::string());

    if (interface_index_m.end() != interface_index_m.find(cell_name))
        throw stream_error_t("Duplicate interface cell name", position1);
    name_m.push_back(cell_name);
    interface_index_m[cell_name] = name_m.size() - 1;

    active_m.push_back(false);
    priority_accessed_m.push_back(false);
    value_m.emplace_back();
    contributors_m.emplace_back();
}

/**************************************************************************************************/

/*
   Place output cells in the cache, as they are being added to the sheet.
*/

void queryable_sheet_t::add_cell_trap(const adam_callback_suite_t::add_cell_proc_t& original,
                                      adam_callback_suite_t::cell_type_t type,
                                      name_t cell_name,
                                      const line_position_t& position,
                                      const array_t& expr_or_init) {
    original(type, cell_name, position, expr_or_init, std::string(), std::string());

    if (adam_callback_suite_t::input_k == type) {
        if (input_index_m.end() != input_index_m.find(cell_name))
            throw stream_error_t("Duplicate pure input cell name", position);
        name_m.push_back(cell_name);
        input_index_m[cell_name] = name_m.size() - 1;
        active_m.push_back(false);
        priority_accessed_m.push_back(false);
        if (expr_or_init.size()) {
            sheet_m.machine_m.evaluate(expr_or_init);
            value_m.push_back(sheet_m.machine_m.back());
            sheet_m.machine_m.pop_back();
        } else {
            value_m.emplace_back();
        }
        contributors_m.emplace_back();

    } else if (adam_callback_suite_t::output_k == type) {
        no_pure_outputs_m = false;
        if (output_index_m.end() != output_index_m.find(cell_name))
            throw stream_error_t("Duplicate output cell name", position);
        name_m.push_back(cell_name);
        output_index_m[cell_name] = name_m.size() - 1;
        active_m.push_back(false);
        priority_accessed_m.push_back(false);
        value_m.emplace_back();
        contributors_m.emplace_back();
    } else if (adam_callback_suite_t::invariant_k == type) {
        if (invariant_index_m.end() != invariant_index_m.find(cell_name))
            throw stream_error_t("Duplicate invariant cell name", position);
        name_m.push_back(cell_name);
        invariant_index_m[cell_name] = name_m.size() - 1;

        active_m.push_back(false);
        priority_accessed_m.push_back(false);
        value_m.emplace_back();
        contributors_m.emplace_back();
    }
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/
