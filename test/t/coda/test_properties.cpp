#include "catch.hpp"

#include "utils.hpp"

#include <osmium/coda/properties.hpp>

TEST_CASE("Read valid set of Properties") {
    const auto props = osmium::coda::detail::read_properties(with_data_dir("t/coda"), "valid-properties.json");

    REQUIRE(props.get("libosmium_version") == LIBOSMIUM_VERSION_STRING);
    REQUIRE(props.get("format_version") == std::to_string(osmium::coda::DATABASE_FORMAT_VERSION));
    REQUIRE(props.get("does_not_exist", "default") == "default");
}

TEST_CASE("Try to read non-existent set of Properties") {
    REQUIRE_THROWS(osmium::coda::detail::read_properties(with_data_dir("t/coda"), "nothing-here.json"));
}

TEST_CASE("Write Properties") {
    const test_directory dir{"test-props"};

    osmium::coda::Properties props;
    props.set("foo", "bar");
    osmium::coda::detail::write_properties(dir.path(), props);

    const auto props_readback = osmium::coda::detail::read_properties(dir.path());
    REQUIRE(props_readback.get("foo") == "bar");
}
