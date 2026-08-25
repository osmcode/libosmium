#-----------------------------------------------------------------------------
#
#  CMake Config
#
#  Libosmium examples
#
#-----------------------------------------------------------------------------

message(STATUS "Configuring examples")

set(EXAMPLES
    amenity_list
    area_test
    change_tags
    convert
    count
    create_pois
    debug
    dump_internal
    filter_discussions
    index_lookup
    location_cache_create
    location_cache_use
    pub_names
    read
    read_with_progress
    road_length
    tags_filter
    tiles
    CACHE STRING "Example programs"
)

set(CODA_EXAMPLES
    compact
    create
    dump
    dump_index
    query
    update
)

#-----------------------------------------------------------------------------
#
#  Configure examples
#
#-----------------------------------------------------------------------------
message(STATUS "Configuring examples - Building these examples:")
foreach(example ${EXAMPLES})
    message(STATUS "  - osmium_${example}")
    add_executable(osmium_${example} "osmium_${example}.cpp")
    target_link_libraries(osmium_${example} ${OSMIUM_IO_LIBRARIES})
    add_test(NAME examples_usage_${example} COMMAND osmium_${example})
    set_tests_properties(examples_usage_${example} PROPERTIES
                         PASS_REGULAR_EXPRESSION "^Usage: "
    )
endforeach()

if(NOT CODA_LIB STREQUAL "none")
    foreach(example ${CODA_EXAMPLES})
        message(STATUS "  - osmium_coda_${example}")
        add_executable(osmium_coda_${example} "osmium_coda_${example}.cpp")
        target_link_libraries(osmium_coda_${example} ${OSMIUM_IO_LIBRARIES} ${CODA_BASE_LIBS})
        add_test(NAME examples_usage_coda_${example} COMMAND osmium_coda_${example})
        set_tests_properties(examples_usage_coda_${example} PROPERTIES
                            PASS_REGULAR_EXPRESSION "^Usage: "
        )
    endforeach()
endif()

#-----------------------------------------------------------------------------
message(STATUS "Configuring examples - done")


#-----------------------------------------------------------------------------
