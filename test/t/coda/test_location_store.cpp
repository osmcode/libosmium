#include "catch.hpp"

#include "utils.hpp"

#include <osmium/coda/location_store.hpp>

TEST_CASE("Basic LocationStore functionality") {
    const test_directory dir{"test_location_store.coda"};

    osmium::coda::LocationStore store;
    REQUIRE_FALSE(store.is_open());
    store.open(dir.path(), osmium::coda::database_mode::create);
    REQUIRE(store.is_open());

    store.put(5, osmium::Location{1, 2});
    store.put(7, osmium::Location{1, 3});
    store.put(8, osmium::Location{1, 4});
    store.put(9, osmium::Location{1, 5});
    store.put(55, osmium::Location{1, 6});

    store.unset_import_mode();

    REQUIRE(store.get(8) == osmium::Location{1, 4});
    REQUIRE(store.get(7) == osmium::Location{1, 3});
    REQUIRE(store.get(9) == osmium::Location{1, 5});
    REQUIRE(store.get(5) == osmium::Location{1, 2});
    REQUIRE(store.get(55) == osmium::Location{1, 6});
    REQUIRE(store.get(54) == osmium::Location{});

    store.put(54, osmium::Location{1, 7});
    store.put(7, osmium::Location{2, 3});
    store.del(9);

    REQUIRE(store.get(54) == osmium::Location{1, 7});
    REQUIRE(store.get(9) == osmium::Location{});

    int i = 0;
    store.visit([&](osmium::unsigned_object_id_type id, osmium::Location location) {
        switch (i++) {
            case 0:
                REQUIRE(id == 5);
                REQUIRE(location == osmium::Location{1, 2});
                break;
            case 1:
                REQUIRE(id == 7);
                REQUIRE(location == osmium::Location{2, 3});
                break;
            case 2:
                REQUIRE(id == 8);
                REQUIRE(location == osmium::Location{1, 4});
                break;
            case 3:
                REQUIRE(id == 54);
                REQUIRE(location == osmium::Location{1, 7});
                break;
            case 4:
                REQUIRE(id == 55);
                REQUIRE(location == osmium::Location{1, 6});
                break;
            default:
                REQUIRE(false);
        }
    });

    store.close();
    REQUIRE_FALSE(store.is_open());
}
