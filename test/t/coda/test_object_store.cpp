#include "catch.hpp"

#include "utils.hpp"

#include <osmium/builder/osm_object_builder.hpp>
#include <osmium/coda/detail/tag_dict.hpp>
#include <osmium/coda/object_store.hpp>
#include <osmium/memory/buffer.hpp>
#include <osmium/osm/crc.hpp>
#include <osmium/osm/crc_zlib.hpp>

TEST_CASE("Write node to node store and read it back") {
    const test_directory dir{"test_object_store.coda"};

    const osmium::coda::detail::TagDict tag_dict;
    osmium::coda::NodeStore store{&tag_dict};

    store.open(dir.path(), osmium::coda::database_mode::create);

    osmium::memory::Buffer write_buffer{1024};
    osmium::builder::NodeBuilder builder{write_buffer};
    builder.set_id(123);
    builder.add_tags({
        { "amenity", "restaurant" },
        { "cuisine", "italian" }
    });

    const osmium::Node& written_node = write_buffer.get<osmium::Node>(0);
    store.put(written_node);

    osmium::memory::Buffer read_buffer{1024};
    REQUIRE(store.get(&read_buffer, 123));

    const osmium::Node& node = read_buffer.get<osmium::Node>(0);
    REQUIRE(node == written_node);

    store.del(123);
    REQUIRE_FALSE(store.get(&read_buffer, 123));

    store.close();
}

TEST_CASE("Write node to node store and later delete all tags") {
    const test_directory dir{"test_object_store.coda"};

    const osmium::coda::detail::TagDict tag_dict;
    osmium::coda::NodeStore store{&tag_dict};

    store.open(dir.path(), osmium::coda::database_mode::create);

    {
        osmium::memory::Buffer write_buffer{1024};
        osmium::builder::NodeBuilder builder{write_buffer};
        builder.set_id(123);
        builder.add_tags({
            { "amenity", "restaurant" },
            { "cuisine", "italian" }
        });

        const osmium::Node& written_node = write_buffer.get<osmium::Node>(0);
        store.put(written_node);
    }

    // now delete tags
    osmium::memory::Buffer write_buffer{1024};
    osmium::builder::NodeBuilder builder{write_buffer};
    builder.set_id(123);

    const osmium::Node& written_node = write_buffer.get<osmium::Node>(0);
    store.put(written_node);

    osmium::memory::Buffer read_buffer{1024};
    REQUIRE_FALSE(store.get(&read_buffer, 123));

    store.close();
}

TEST_CASE("Write way to way store and read it back") {
    const test_directory dir{"test_object_store.coda"};

    const osmium::coda::detail::TagDict tag_dict;
    osmium::coda::WayStore store{&tag_dict};

    store.open(dir.path(), osmium::coda::database_mode::create);

    osmium::memory::Buffer write_buffer{1024};
    osmium::builder::WayBuilder builder{write_buffer};
    builder.set_id(123);
    builder.add_node_refs({ 5, 3, 2 });
    builder.add_tags({
        { "highway", "primary" },
        { "name", "MyWay" }
    });

    const osmium::Way& written_way = write_buffer.get<osmium::Way>(0);
    store.put(written_way);

    osmium::memory::Buffer read_buffer{1024};
    REQUIRE(store.get(&read_buffer, 123));

    const osmium::Way& way = read_buffer.get<osmium::Way>(0);
    osmium::CRC<osmium::CRC_zlib> crc1;
    osmium::CRC<osmium::CRC_zlib> crc2;
    crc1.update(written_way);
    crc2.update(way);
    REQUIRE(crc1().checksum() == crc2().checksum());

    store.del(123);
    REQUIRE_FALSE(store.get(&read_buffer, 123));

    store.close();
}

TEST_CASE("Write relation to relation store and read it back") {
    const test_directory dir{"test_object_store.coda"};

    const osmium::coda::detail::TagDict tag_dict;
    osmium::coda::RelationStore store{&tag_dict};

    store.open(dir.path(), osmium::coda::database_mode::create);

    osmium::memory::Buffer write_buffer{1024};
    osmium::builder::RelationBuilder builder{write_buffer};
    builder.set_id(123);
    {
        osmium::builder::RelationMemberListBuilder rml_builder{builder};
        rml_builder.add_member(osmium::item_type::way, 100, "");
        rml_builder.add_member(osmium::item_type::way, 200, "");
        rml_builder.add_member(osmium::item_type::way, 300, "");
    }
    builder.add_tags({
        { "type", "multipolygon" },
        { "landuse", "forest" }
    });

    const osmium::Relation& written_relation = write_buffer.get<osmium::Relation>(0);
    store.put(written_relation);

    osmium::memory::Buffer read_buffer{1024};
    REQUIRE(store.get(&read_buffer, 123));

    const osmium::Relation& relation = read_buffer.get<osmium::Relation>(0);
    osmium::CRC<osmium::CRC_zlib> crc1;
    osmium::CRC<osmium::CRC_zlib> crc2;
    crc1.update(written_relation);
    crc2.update(relation);
    REQUIRE(crc1().checksum() == crc2().checksum());

    store.del(123);
    REQUIRE_FALSE(store.get(&read_buffer, 123));

    store.close();
}

TEST_CASE("Deleting non-existing object does not fail") {
    const test_directory dir{"test_object_store.coda"};

    const osmium::coda::detail::TagDict tag_dict;
    osmium::coda::WayStore store{&tag_dict};

    store.open(dir.path(), osmium::coda::database_mode::create);
    store.del(42);

    store.close();
}

TEST_CASE("Read all object store contents") {
    const test_directory dir{"test_object_store.coda"};

    const osmium::coda::detail::TagDict tag_dict;
    osmium::coda::WayStore store{&tag_dict};

    store.open(dir.path(), osmium::coda::database_mode::create);

    osmium::memory::Buffer write_buffer{1024};
    osmium::builder::WayBuilder builder{write_buffer};
    builder.set_id(123);
    builder.add_node_refs({ 5, 3, 2 });
    builder.add_tags({
        { "highway", "primary" },
        { "name", "MyWay" }
    });

    const osmium::Way& written_way = write_buffer.get<osmium::Way>(0);
    store.put(written_way);

    osmium::coda::WayStoreReader reader{&store};

    const auto buffer = reader.read();
    REQUIRE(buffer);

    const auto& way = buffer.get<osmium::Way>(0);
    REQUIRE(way.id() == 123);

    REQUIRE_FALSE(reader.read());
}
