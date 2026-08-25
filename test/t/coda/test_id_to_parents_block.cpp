#include "catch.hpp"

#include <osmium/coda/detail/id_to_parents_block.hpp>

TEST_CASE("Set and read back entries in id_to_parents block") {
    osmium::coda::detail::id_to_parents_block block;

    REQUIRE(block.get(3).empty());

    REQUIRE(block.set(3, 5));
    REQUIRE_FALSE(block.set(3, 5));
    REQUIRE(block.set(3, 18));

    const auto parents = block.get(3);
    REQUIRE(std::is_sorted(parents.cbegin(), parents.cend()));
    REQUIRE(parents.size() == 2);
    REQUIRE(parents.at(0) == 5);
    REQUIRE(parents.at(1) == 18);

    int n = 0;
    block.get(3, [&](osmium::unsigned_object_id_type parent_id) {
        REQUIRE(((n == 0 && parent_id == 5) || (n == 1 && parent_id == 18)));
        ++n;
    });
    REQUIRE(n == 2);

    block.clear();
    REQUIRE(block.get(3).empty());
}

TEST_CASE("Set and read back many entries in id_to_parents block") {
    osmium::coda::detail::id_to_parents_block block;

    REQUIRE(block.get(3).empty());

    REQUIRE(block.set(1, 5));
    REQUIRE(block.set(3, 18));
    REQUIRE(block.set(2, 5));
    REQUIRE_FALSE(block.set(1, 5));
    REQUIRE(block.set(2, 6));
    REQUIRE(block.set(3, 1));

    const auto parents1 = block.get(1);
    REQUIRE(std::is_sorted(parents1.cbegin(), parents1.cend()));
    REQUIRE(parents1.size() == 1);
    REQUIRE(parents1.at(0) == 5);

    const auto parents2 = block.get(2);
    REQUIRE(std::is_sorted(parents2.cbegin(), parents2.cend()));
    REQUIRE(parents2.size() == 2);
    REQUIRE(parents2.at(0) == 5);
    REQUIRE(parents2.at(1) == 6);

    const auto parents3 = block.get(3);
    REQUIRE(std::is_sorted(parents3.cbegin(), parents3.cend()));
    REQUIRE(parents3.size() == 2);
    REQUIRE(parents3.at(0) == 1);
    REQUIRE(parents3.at(1) == 18);

    REQUIRE_FALSE(block.del(3, 7));
    REQUIRE(block.get(3).size() == 2);

    REQUIRE(block.del(2, 6));
    const auto parents2b = block.get(2);
    REQUIRE(std::is_sorted(parents2b.cbegin(), parents2b.cend()));
    REQUIRE(parents2b.size() == 1);
    REQUIRE(parents2b.at(0) == 5);

    REQUIRE(block.del(2, 5));
    REQUIRE(block.get(2).empty());
}

TEST_CASE("Set and read all entries in id_to_parents block") {
    const std::size_t BITS = 5;
    const std::size_t SIZE = osmium::coda::detail::block_helper<BITS>::size();

    osmium::coda::detail::id_to_parents_block block;

    for (std::size_t i = 0; i < SIZE; ++i) {
        REQUIRE(block.set(static_cast<std::uint8_t>(i), i * 2));
    }

    for (std::size_t i = 0; i < SIZE; ++i) {
        REQUIRE(block.get(static_cast<std::uint8_t>(i)).size() == 1);
        REQUIRE(block.get(static_cast<std::uint8_t>(i)).at(0) == i * 2);
    }

    std::uint64_t i = 1000;
    block.visit(i, [&](osmium::unsigned_object_id_type id, const std::vector<osmium::unsigned_object_id_type>& parents) {
        REQUIRE(id == i);
        REQUIRE(parents.size() == 1);
        REQUIRE(parents.at(0) == (i - 1000) * 2);
        i++;
    });
}

TEST_CASE("Encode/decode an empty id_to_parents block") {
    osmium::coda::detail::id_to_parents_block block;

    std::string block_buffer;
    block.encode(&block_buffer);
    REQUIRE(block_buffer.empty());

    osmium::coda::detail::id_to_parents_block block2;
    block2.decode(block_buffer);

    const std::uint64_t base_id = 0;
    block2.visit(base_id, [&](osmium::unsigned_object_id_type /*id*/, const std::vector<osmium::unsigned_object_id_type>& /*parents*/) {
        REQUIRE(false);
    });
}

TEST_CASE("Encode/decode an id_to_parents block with single element") {
    osmium::coda::detail::id_to_parents_block block;

    REQUIRE(block.set(0, 27));
    std::string block_buffer;
    block.encode(&block_buffer);
    REQUIRE_FALSE(block_buffer.empty());

    osmium::coda::detail::id_to_parents_block block2;
    block2.decode(block_buffer);
    REQUIRE(block.get(0).size() == 1);
    REQUIRE(block.get(0).at(0) == 27);

    const std::uint64_t base_id = 0;
    std::size_t counter = 0;
    block2.visit(base_id, [&](osmium::unsigned_object_id_type id, const std::vector<osmium::unsigned_object_id_type>& parents) {
        REQUIRE(id == 0);
        REQUIRE(parents.size() == 1);
        REQUIRE(parents.at(0) == 27);
        ++counter;
    });
    REQUIRE(counter == 1);
}

TEST_CASE("Encode/decode an id_to_parents block with single parent with several children") {
    osmium::coda::detail::id_to_parents_block block;

    REQUIRE(block.set(3, 27));
    REQUIRE(block.set(4, 27));
    REQUIRE(block.set(6, 27));
    REQUIRE(block.set(8, 27));
    REQUIRE(block.set(7, 27));
    std::string block_buffer;
    block.encode(&block_buffer);
    REQUIRE_FALSE(block_buffer.empty());

    osmium::coda::detail::id_to_parents_block block2;
    block2.decode(block_buffer);
    REQUIRE(block.get(0).empty());
    REQUIRE(block.get(1).empty());
    REQUIRE(block.get(2).empty());
    REQUIRE(block.get(3).size() == 1);
    REQUIRE(block.get(3).at(0) == 27);
    REQUIRE(block.get(4).size() == 1);
    REQUIRE(block.get(4).at(0) == 27);
    REQUIRE(block.get(5).empty());
    REQUIRE(block.get(6).size() == 1);
    REQUIRE(block.get(6).at(0) == 27);
    REQUIRE(block.get(7).size() == 1);
    REQUIRE(block.get(7).at(0) == 27);
    REQUIRE(block.get(8).size() == 1);
    REQUIRE(block.get(8).at(0) == 27);

    const std::uint64_t base_id = 0;
    std::size_t counter = 0;
    block2.visit(base_id, [&](osmium::unsigned_object_id_type id, const std::vector<osmium::unsigned_object_id_type>& parents) {
        REQUIRE(id >= 3);
        REQUIRE(id <= 8);
        REQUIRE(parents.size() == 1);
        REQUIRE(parents.at(0) == 27);
        ++counter;
    });
    REQUIRE(counter == 5);
}

TEST_CASE("Encode/decode an id_to_parents block with several parents and children") {
    osmium::coda::detail::id_to_parents_block block;

    REQUIRE(block.set(3, 29));
    REQUIRE(block.set(6, 49));
    REQUIRE(block.set(4, 19));
    REQUIRE(block.set(8, 19));
    REQUIRE(block.set(8, 39));
    REQUIRE(block.set(7, 39));
    std::string block_buffer;
    block.encode(&block_buffer);
    REQUIRE_FALSE(block_buffer.empty());

    osmium::coda::detail::id_to_parents_block block2;
    block2.decode(block_buffer);
    REQUIRE(block.get(0).empty());
    REQUIRE(block.get(1).empty());
    REQUIRE(block.get(2).empty());
    REQUIRE(block.get(3).size() == 1);
    REQUIRE(block.get(3).at(0) == 29);
    REQUIRE(block.get(4).size() == 1);
    REQUIRE(block.get(4).at(0) == 19);
    REQUIRE(block.get(5).empty());
    REQUIRE(block.get(6).size() == 1);
    REQUIRE(block.get(6).at(0) == 49);
    REQUIRE(block.get(7).size() == 1);
    REQUIRE(block.get(7).at(0) == 39);
    REQUIRE(block.get(8).size() == 2);
    REQUIRE(block.get(8).at(0) == 19);
    REQUIRE(block.get(8).at(1) == 39);

    const std::uint64_t base_id = 0;
    std::size_t counter = 0;
    block2.visit(base_id, [&](osmium::unsigned_object_id_type id, const std::vector<osmium::unsigned_object_id_type>& parents) {
        REQUIRE(id >= 3);
        REQUIRE(id <= 8);
        if (id == 8) {
            REQUIRE(parents.size() == 2);
        } else {
            REQUIRE(parents.size() == 1);
            REQUIRE(parents.at(0) % 10 == 9);
        }
        ++counter;
    });
    REQUIRE(counter == 5);
}

TEST_CASE("Encode/decode a full id_to_parents block") {
    const std::size_t BITS = 5;
    const std::size_t SIZE = osmium::coda::detail::block_helper<BITS>::size();

    osmium::coda::detail::id_to_parents_block block;

    for (std::size_t i = 0; i < SIZE; ++i) {
        REQUIRE(block.set(static_cast<std::int8_t>(i), 2 * i));
    }

    std::string block_buffer;
    block.encode(&block_buffer);
    REQUIRE_FALSE(block_buffer.empty());
    REQUIRE(block_buffer.size() < SIZE * 2 * sizeof(osmium::unsigned_object_id_type));

    osmium::coda::detail::id_to_parents_block block2;
    block2.decode(block_buffer);

    block2.visit(0, [&](osmium::unsigned_object_id_type id, const std::vector<osmium::unsigned_object_id_type>& parents) {
        REQUIRE(parents.size() == 1);
        REQUIRE(parents.at(0) == id * 2);
    });
}

TEST_CASE("Encode/decode a long run of children in a parent") {
    const std::size_t BITS = 5;
    const std::size_t SIZE = osmium::coda::detail::block_helper<BITS>::size();

    osmium::coda::detail::id_to_parents_block block;

    for (std::size_t i = 1; i <= 10; ++i) {
        REQUIRE(block.set(static_cast<std::int8_t>(i), 123456));
    }

    std::string block_buffer;
    block.encode(&block_buffer);
    REQUIRE_FALSE(block_buffer.empty());
    REQUIRE(block_buffer.size() < SIZE * 2 * sizeof(osmium::unsigned_object_id_type));

    osmium::coda::detail::id_to_parents_block block2;
    block2.decode(block_buffer);

    for (std::uint8_t i = 1; i <= 10; ++i) {
        REQUIRE(block2.get(i).size() == 1);
        REQUIRE(block2.get(i).at(0) == 123456);
    }
}
