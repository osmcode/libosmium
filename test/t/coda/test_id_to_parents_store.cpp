#include "catch.hpp"

#include "utils.hpp"

#include <osmium/coda/id_to_parents_store.hpp>

TEST_CASE("Basic IdToParentsStore functionality") {
    const test_directory dir{"test_id_to_parents_store.coda"};

    osmium::coda::IdToParentsStore store;
    REQUIRE_FALSE(store.is_open());
    store.open(dir.path(), "c2p", osmium::coda::database_mode::create);
    REQUIRE(store.is_open());

    store.put(17, 35);
    store.put(18, 33);
    store.put(18, 35);
    store.put(121, 17);
    store.put(123, 35);

    store.unset_import_mode();

    const auto parents17 = store.get(17);
    REQUIRE(parents17.size() == 1);
    REQUIRE(parents17.at(0) == 35);

    const auto parents18 = store.get(18);
    REQUIRE(parents18.size() == 2);
    REQUIRE(parents18.at(0) == 33);
    REQUIRE(parents18.at(1) == 35);

    const auto parents123 = store.get(123);
    REQUIRE(parents123.size() == 1);
    REQUIRE(parents123.at(0) == 35);

    const auto parents121 = store.get(121);
    REQUIRE(parents121.size() == 1);
    REQUIRE(parents121.at(0) == 17);

    store.del(18, 33);
    const auto parents18a = store.get(18);
    REQUIRE(parents18a.size() == 1);
    REQUIRE(parents18a.at(0) == 35);

    store.put(18, 99);
    store.put(18, 88);
    store.put(18, 98);
    store.del(18, 88);
    const auto parents18c = store.get(18);
    REQUIRE(parents18c.size() == 3);
    REQUIRE(parents18c.at(0) == 35);
    REQUIRE(parents18c.at(1) == 98);
    REQUIRE(parents18c.at(2) == 99);

    int i = 0;
    store.get(18, [&](osmium::unsigned_object_id_type id) {
        switch (i++) {
            case 0:
                REQUIRE(id == 35);
                break;
            case 1:
                REQUIRE(id == 98);
                break;
            case 2:
                REQUIRE(id == 99);
                break;
            default:
                REQUIRE(false);
        }
    });

    store.close();
    REQUIRE_FALSE(store.is_open());
}

TEST_CASE("Test IdToParentsStore::put_block()") {
    const test_directory dir{"test_id_to_parents_store.coda"};

    osmium::coda::IdToParentsStore store;
    store.open(dir.path(), "c2p", osmium::coda::database_mode::create);

    const std::vector<osmium::coda::detail::id_pair_type> data{
        {30, 7}, {30, 8}, {31, 5}, {32, 3}, {32, 8}, {32, 9}, {33, 9}
    };

    auto it = store.put_block(data.cbegin(), data.cend());
    REQUIRE(it != data.cend());
    it = store.put_block(it, data.cend());
    REQUIRE(it == data.cend());

    store.unset_import_mode();

    const auto parents30 = store.get(30);
    REQUIRE(parents30.size() == 2);
    REQUIRE(parents30.at(0) == 7);
    REQUIRE(parents30.at(1) == 8);

    const auto parents31 = store.get(31);
    REQUIRE(parents31.size() == 1);
    REQUIRE(parents31.at(0) == 5);

    const auto parents32 = store.get(32);
    REQUIRE(parents32.size() == 3);
    REQUIRE(parents32.at(0) == 3);
    REQUIRE(parents32.at(1) == 8);
    REQUIRE(parents32.at(2) == 9);

    const auto parents33 = store.get(33);
    REQUIRE(parents33.size() == 1);
    REQUIRE(parents33.at(0) == 9);

    std::size_t sum_cids = 0;
    std::size_t sum_pids = 0;
    store.visit([&](osmium::unsigned_object_id_type cid, std::vector<osmium::unsigned_object_id_type> pids) {
        sum_cids += cid;
        sum_pids += pids.at(0);
    });

    REQUIRE(sum_cids == 30 + 31 + 32 + 33);
    REQUIRE(sum_pids == 7 + 5 + 3 + 9);
}
