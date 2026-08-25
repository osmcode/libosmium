#include "catch.hpp"

#include "utils.hpp"

#include <osmium/coda/detail/base_store.hpp>

TEST_CASE("Basic BaseStore functionality") {
    const test_directory dir{"test_base_store.coda"};

    osmium::coda::detail::BaseStore store;

    osmium::coda::detail::base_store_config config;
    config.mode = osmium::coda::database_mode::create;
    REQUIRE_FALSE(store.is_open());
    store.open(dir.path(), "test_base", config);
    REQUIRE(store.is_open());

    REQUIRE(store.get(99).empty());

    store.put(12345, "foo");
    store.put(54321, "bar");
    REQUIRE(store.get(12345) == "foo");
    REQUIRE(store.get(54321) == "bar");

    store.del(12345);
    REQUIRE(store.get(12345).empty());
    REQUIRE(store.get(54321) == "bar");

    store.close();
    REQUIRE_FALSE(store.is_open());
}

TEST_CASE("BaseStore is persistent") {
    const test_directory dir{"test_base_store.coda"};

    {
        osmium::coda::detail::BaseStore store;

        osmium::coda::detail::base_store_config config;
        config.mode = osmium::coda::database_mode::create;
        store.open(dir.path(), "test_base", config);
        store.put(22, "def");
        store.put(11, "abc");
        store.close();
    }

    osmium::coda::detail::BaseStore store2;

    osmium::coda::detail::base_store_config config;
    config.mode = osmium::coda::database_mode::update;
    store2.open(dir.path(), "test_base", config);
    REQUIRE(store2.get(11) == "abc");
    REQUIRE(store2.get(22) == "def");
    REQUIRE(store2.get(33).empty());

    { // in its own scope to make sure iterator is closed before the database
        std::uint64_t i = 1;
        osmium::coda::detail::BaseStoreIterator it{store2};
        for (it.seek_to_first(); it.valid(); it.next()) {
            REQUIRE(i <= 2);
            REQUIRE(it.key() == i * 11);
            REQUIRE((it.value() == "abc" || it.value() == "def"));
            ++i;
        }
    }

    store2.close();
}

TEST_CASE("BaseStore values are blobs") {
    const test_directory dir{"test_base_store.coda"};

    osmium::coda::detail::BaseStore store;

    osmium::coda::detail::base_store_config config;
    config.mode = osmium::coda::database_mode::create;
    store.open(dir.path(), "test_base", config);

    const std::string blob("a\0b\0c\0d", 7);
    store.put(1, blob);
    REQUIRE(store.get(1) == blob);

    store.close();
}

TEST_CASE("iterating over entries in BaseStore") {
    const test_directory dir{"test_base_store.coda"};

    osmium::coda::detail::BaseStore store;

    osmium::coda::detail::base_store_config config;
    config.mode = osmium::coda::database_mode::create;
    store.open(dir.path(), "test_base", config);

    store.put(141, "sqrt2");
    store.put(314, "pi");
    store.put(271, "e");
    store.put(161, "phi");

    osmium::coda::detail::BaseStoreIterator it{store};
    it.seek_to_first();

    REQUIRE(it.valid());
    REQUIRE(it.key() == 141);
    REQUIRE(it.value() == "sqrt2");
    it.next();

    REQUIRE(it.valid());
    REQUIRE(it.key() == 161);
    REQUIRE(it.value() == "phi");
    it.next();

    REQUIRE(it.valid());
    REQUIRE(it.key() == 271);
    REQUIRE(it.value() == "e");
    it.next();

    REQUIRE(it.valid());
    REQUIRE(it.key() == 314);
    REQUIRE(it.value() == "pi");
    it.next();

    REQUIRE_FALSE(it.valid());

    it.seek_to_last();
    REQUIRE(it.valid());
    REQUIRE(it.key() == 314);
    REQUIRE(it.value() == "pi");
    it.next();

    REQUIRE_FALSE(it.valid());
}

TEST_CASE("BaseStore can be opened and closed several times") {
    const test_directory dir{"test_base_store.coda"};

    osmium::coda::detail::BaseStore store;

    osmium::coda::detail::base_store_config config;
    config.mode = osmium::coda::database_mode::create;

    store.open(dir.path(), "test_base", config);
    store.put(111, "foo");
    store.close();

    config.mode = osmium::coda::database_mode::update;
    store.open(dir.path(), "test_base", config);
    REQUIRE(store.get(111) == "foo");
    store.del(111);
    store.close();

    store.open(dir.path(), "test_base", config);
    REQUIRE(store.get(111).empty());
    store.close();
}
