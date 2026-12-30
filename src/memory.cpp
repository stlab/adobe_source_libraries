/*
    Copyright 2008 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

#include <cstddef>
#include <new>

#include <adobe/memory.hpp>

namespace {

auto new_s(std::size_t n) -> void* { return ::operator new(n, std::nothrow); }

void delete_s(void* p) { return ::operator delete(p, std::nothrow); }

} // namespace

namespace adobe::inline version_1 {

const new_delete_t local_new_delete_g = {.new_ = new_s, .delete_ = delete_s};

} // namespace adobe::inline version_1
