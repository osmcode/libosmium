#include "catch.hpp"

#include "utils.hpp"

#include <osmium/coda/detail/index_cache.hpp>

TEST_CASE("Load IndexCache and fill into store") {
    const test_directory dir{"test_index_cache.coda"};

    osmium::coda::detail::IndexCache cache{dir.path(), "cache"};
    cache.add(4, 3);
    cache.add(5, 4);
    cache.add(9, 5);
    cache.add(1, 5);
    cache.add(9, 6);
    cache.check();

    osmium::coda::IdToParentsStore store;
    store.open(dir.path(), "index", osmium::coda::database_mode::create);

    cache.fill_store(&store);
    cache.close();

    const auto parents1 = store.get(1);
    REQUIRE(parents1.size() == 1);
    REQUIRE(parents1.at(0) == 5);

    const auto parents4 = store.get(4);
    REQUIRE(parents4.size() == 1);
    REQUIRE(parents4.at(0) == 3);

    const auto parents5 = store.get(5);
    REQUIRE(parents5.size() == 1);
    REQUIRE(parents5.at(0) == 4);

    const auto parents9 = store.get(9);
    REQUIRE(parents9.size() == 2);
    REQUIRE(parents9.at(0) == 5);
    REQUIRE(parents9.at(1) == 6);
}
