#!/usr/bin/bash

OUT="include/osmium/coda/detail/tag_dict_init.hpp"

{
    echo "#ifndef OSMIUM_CODA_DETAIL_TAG_DICT_INIT_HPP"
    echo "#define OSMIUM_CODA_DETAIL_TAG_DICT_INIT_HPP"
    echo
    echo "// generated with generate-cpp-code.sh"
    echo
    echo "#include <initializer_list>"
    echo "#include <string>"
    echo "#include <utility>"
    echo
    echo "namespace osmium::coda::detail {"
    echo

    echo "    const static std::initializer_list<const char*> keys_dictionary = {"

    jq <coda/frequent-keys.json '.[].key' | sed -e 's/^/        /' -e 's/$/,/'

    echo "    };"

    echo

    echo "    const static std::initializer_list<std::pair<const char*, const char*>> tags_dictionary = {"

    jq <coda/frequent-tags.json -c '.[] | {(.key): .value}' | sed -e 's/":"/","/' -e 's/}$/},/' -e 's/^/        /'

    echo "    };"

    echo
    echo "} // namespace osmium::coda::detail"
    echo
    echo "#endif // OSMIUM_CODA_DETAIL_TAG_DICT_INIT_HPP"
} >$OUT

