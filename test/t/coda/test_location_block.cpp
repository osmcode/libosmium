#include "catch.hpp"

#include <osmium/coda/detail/location_block.hpp>

TEST_CASE("Set and read back location in location block") {
    const std::size_t BITS = 5;
    osmium::coda::detail::location_block<BITS> block;

    REQUIRE(block.get(3) == osmium::Location{});

    REQUIRE(block.set(3, osmium::Location{1.0, 2.0}));
    REQUIRE_FALSE(block.set(3, osmium::Location{1.0, 2.0}));
    REQUIRE(block.set(3, osmium::Location{2.0, 1.0}));

    REQUIRE(block.get(3) == osmium::Location{2.0, 1.0});

    block.clear();
    REQUIRE(block.get(3) == osmium::Location{});
}

TEST_CASE("Set and read all locations in location block") {
    const std::size_t BITS = 3;
    const std::size_t SIZE = osmium::coda::detail::block_helper<BITS>::size();

    osmium::coda::detail::location_block<BITS> block;

    for (std::uint8_t i = 0; i < static_cast<std::uint8_t>(SIZE); ++i) {
        REQUIRE(block.set(i, osmium::Location{1.2, 3.4}));
    }

    for (std::uint8_t i = 0; i < static_cast<std::uint8_t>(SIZE); ++i) {
        REQUIRE(block.get(i) == osmium::Location{1.2, 3.4});
    }

    std::uint64_t i = 1000;
    block.visit(i, [&](osmium::unsigned_object_id_type id, osmium::Location location) {
        REQUIRE(id == i++);
        REQUIRE(location == osmium::Location{1.2, 3.4});
    });
}

TEST_CASE("Encode/decode an empty location block") {
    const std::size_t BITS = 5;
    const osmium::coda::detail::location_block<BITS> block;

    std::string block_buffer;
    block.encode(&block_buffer);
    REQUIRE(block_buffer.empty());

    osmium::coda::detail::location_block<BITS> block2;
    block2.decode(block_buffer);

    block2.visit(0, [&](osmium::unsigned_object_id_type /*id*/, osmium::Location /*location*/) {
        REQUIRE(false);
    });
}

TEST_CASE("Encode/decode a location block with single element") {
    const std::size_t BITS = 5;
    osmium::coda::detail::location_block<BITS> block;

    REQUIRE(block.set(0, osmium::Location{1.2, 3.4}));
    std::string block_buffer;
    block.encode(&block_buffer);
    REQUIRE_FALSE(block_buffer.empty());

    osmium::coda::detail::location_block<BITS> block2;
    block2.decode(block_buffer);
    REQUIRE(block.get(0) == osmium::Location{1.2, 3.4});

    const std::uint64_t base_id = 0;
    std::size_t counter = 0;
    block2.visit(base_id, [&](osmium::unsigned_object_id_type id, osmium::Location location) {
        REQUIRE(id == 0);
        REQUIRE(location == osmium::Location{1.2, 3.4});
        ++counter;
    });
    REQUIRE(counter == 1);
}

TEST_CASE("Encode/decode a full location block") {
    const std::size_t BITS = 3;
    const std::size_t SIZE = osmium::coda::detail::block_helper<BITS>::size();

    osmium::coda::detail::location_block<BITS> block;

    for (std::uint8_t i = 0; i < static_cast<std::uint8_t>(SIZE); ++i) {
        REQUIRE(block.set(i, osmium::Location{1.0 * i, 2.0 * i}));
    }

    std::string block_buffer;
    block.encode(&block_buffer);
    REQUIRE_FALSE(block_buffer.empty());
    REQUIRE(block_buffer.size() < SIZE * (1 + sizeof(osmium::Location)));

    osmium::coda::detail::location_block<BITS> block2;
    block2.decode(block_buffer);

    block2.visit(0, [&](osmium::unsigned_object_id_type id, osmium::Location location) {
        REQUIRE(location == osmium::Location{1.0 * id, 2.0 * id});
    });
}

TEST_CASE("Encode a location block with single element, then delete it") {
    const std::size_t BITS = 5;
    osmium::coda::detail::location_block<BITS> block;

    REQUIRE(block.set(0, osmium::Location{1.2, 3.4}));
    std::string block_buffer;
    block.encode(&block_buffer);
    REQUIRE_FALSE(block_buffer.empty());

    REQUIRE(block.set(0, osmium::Location{}));
    std::string block_buffer_empty;
    block.encode(&block_buffer_empty);
    REQUIRE(block_buffer_empty.empty());
}

TEST_CASE("Encode a location block with large coordinate differences") {
    const std::size_t BITS = 5;
    osmium::coda::detail::location_block<BITS> block;

    REQUIRE(block.set(0, osmium::Location{0.0, 0.0}));
    REQUIRE(block.set(1, osmium::Location{180.0, 90.0}));
    REQUIRE(block.set(2, osmium::Location{-180.0, -90.0}));
    REQUIRE(block.set(3, osmium::Location{180.0, 90.0}));
    REQUIRE(block.set(4, osmium::Location{1.1, 1.1}));
    REQUIRE(block.set(6, osmium::Location{-180.0, -90.0}));
    REQUIRE(block.set(8, osmium::Location{-180.0, 90.0}));
    REQUIRE(block.set(10, osmium::Location{180.0, 90.0}));
    REQUIRE(block.set(12, osmium::Location{180.0, -90.0}));
    std::string block_buffer;
    block.encode(&block_buffer);
    REQUIRE_FALSE(block_buffer.empty());

    osmium::coda::detail::location_block<BITS> block2;
    block2.decode(block_buffer);
    REQUIRE(block2.get(0) == osmium::Location{0.0, 0.0});
    REQUIRE(block2.get(1) == osmium::Location{180.0, 90.0});
    REQUIRE(block2.get(2) == osmium::Location{-180.0, -90.0});
    REQUIRE(block2.get(3) == osmium::Location{180.0, 90.0});
    REQUIRE(block2.get(4) == osmium::Location{1.1, 1.1});
    REQUIRE(block2.get(5) == osmium::Location{});
    REQUIRE(block2.get(6) == osmium::Location{-180.0, -90.0});
    REQUIRE(block2.get(7) == osmium::Location{});
    REQUIRE(block2.get(8) == osmium::Location{-180.0, 90.0});
    REQUIRE(block2.get(9) == osmium::Location{});
    REQUIRE(block2.get(10) == osmium::Location{180.0, 90.0});
    REQUIRE(block2.get(11) == osmium::Location{});
    REQUIRE(block2.get(12) == osmium::Location{180.0, -90.0});
    REQUIRE(block2.get(13) == osmium::Location{});
}
