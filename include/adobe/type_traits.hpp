/*
    Copyright 2008 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/


#ifndef ADOBE_TYPE_TRAITS_HPP
#define ADOBE_TYPE_TRAITS_HPP

#include <adobe/config.hpp>

#include <type_traits>

/**************************************************************************************************/

namespace adobe {

template <class F, class... Args>
using invoke_result_t = std::invoke_result_t<F, Args...>;

} // namespace adobe

/**************************************************************************************************/

#endif // include guard
