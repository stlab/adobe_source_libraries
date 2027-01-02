/*
    Copyright 2008 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

#include <boost/program_options/value_semantic.hpp>
#include <cstdio>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

#include <boost/program_options/options_description.hpp>
#include <boost/program_options/parsers.hpp>
#include <boost/program_options/positional_options.hpp>
#include <boost/program_options/variables_map.hpp>

#include <adobe/istream.hpp>
#include <adobe/unicode.hpp>

#include "adam_test_parser.hpp"
#include <adobe/config.hpp>

/**************************************************************************************************/

namespace {

constexpr auto grammar = "translation_unit       = interaction_list .         \n\
interaction_list        = interaction [ \";\" ] [ interaction_list ].             \n\
interaction             = update_decl | reinitialize_decl               \n\
                                      | dump_decl | check_decl | print_decl | assert_decl \n\
                                      | contributing_decl | trailing_comment | sheet . \n\
update_decl             = \"update\" \"(\" identifier \",\" dictionary \")\".\n\
reinitialize_decl       = \"reinitialize\" \"(\" identifier \",\" dictionary \")\".\n\
dump_decl               = \"dump\" \"(\" identifier \")\"\n\
check_decl              = \"check\" \"(\" identifier \",\" dictionary \")\".\n\
print_decl              = \"print\" \"(\" identifier \",\" expression \")\".\n\
assert_decl             = \"assert\" \"(\" identifier \",\" expression \")\".\n\
contributing_decl       = \"contributing\" \"(\" identifier \")\".\n\
                                                                        \n\
keywords                += \"update\" | \"reinitialize\" | \"check\" | \"dump\" | \"print\" \n\
                           | \"assert\" | \"contributing\" .";
}
/**************************************************************************************************/

namespace po = boost::program_options;

auto main(int argc, char* argv[]) -> int try {
    bool success = true;
    try {
        po::options_description cmd_only("Command line only options");
        cmd_only.add_options()("help", "produce help message")("version,v", "print version string");

        po::options_description hidden("Hidden options");
        hidden.add_options()("input-file", po::value<std::vector<std::string>>(), "input file");

        po::positional_options_description positional;
        positional.add("input-file", -1);

        po::options_description cmdline_options;
        cmdline_options.add(cmd_only).add(hidden);

        //        po::options_description visible("Allowed options");
        //        visible.add(cmd_only).add(config);

        po::variables_map vm;
        po::store(po::command_line_parser(argc, argv)
                      .options(cmdline_options)
                      .positional(positional)
                      .run(),
                  vm);
        po::notify(vm);

        if (vm.count("help")) {
            std::cout << "Usage: pmeval [option]... [file]...\n";
            std::cout << cmd_only;
            std::cout << "\n\nGrammar:\n" << grammar << '\n';
        }

        if (vm.count("version")) {
            std::cout << "Property model evaluator, version " << ADOBE_VERSION << '\n';
        }

        if (0 == vm.count("input-file")) {
            if (!adobe::parse(std::cin, adobe::line_position_t("standard input"), std::cout))
                success = false;
            return success == true ? 0 : 1;
        }
        std::vector<std::string> input_files(vm["input-file"].as<std::vector<std::string>>());

        for (const auto& input_file : input_files) {
            std::filesystem::path in_path(input_file);
            const auto& native_path{in_path.native()};
            std::ifstream in_stream(native_path.c_str());

            std::string path;
            adobe::copy_utf<char>(native_path.begin(), native_path.end(), std::back_inserter(path));

            if (!in_stream.is_open()) std::cerr << "Could not open \"" << path << "\"!\n";
            if (!adobe::parse(in_stream, adobe::line_position_t(path.c_str()), std::cout))
                success = false;
        }
    }

    catch (adobe::stream_error_t& e) {
        std::cout << adobe::format_stream_error(e) << '\n';
        success = false;
    }

    return success == true ? 0 : 1;
} catch (const std::exception& error) {
    (void)std::fprintf(stderr, "Exception: %s\n", error.what());
    return 1;
} catch (...) {
    (void)std::fputs("Unknown exception\n", stderr);
    return 1;
}

/**************************************************************************************************/
