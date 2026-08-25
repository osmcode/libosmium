#include "catch.hpp"

#include <osmium/builder/attr.hpp>
#include <osmium/builder/osm_object_builder.hpp>
#include <osmium/coda/detail/node_list_encoding.hpp>

using namespace osmium::builder::attr; // NOLINT(google-build-using-namespace)

TEST_CASE("Decode empty buffer as node list") {
    const std::string data;
    osmium::memory::Buffer write_buffer{1024};
    {
        osmium::builder::WayNodeListBuilder builder{write_buffer};
        const auto d = osmium::coda::detail::decode_nodes(&builder, data);
        REQUIRE(d.empty());
    }
    write_buffer.commit();
    REQUIRE(write_buffer.committed() > 0);

    const auto &written_nodes = write_buffer.get<osmium::WayNodeList>(0);
    REQUIRE(written_nodes.empty());
}

TEST_CASE("Encode and decode node list with no nodes") {
    osmium::memory::Buffer buffer{1024};
    {
        const osmium::builder::WayNodeListBuilder builder{buffer};
    }
    buffer.commit();

    std::string data;
    const auto &nodes = buffer.get<osmium::WayNodeList>(0);
    osmium::coda::detail::encode_nodes(&data, nodes);
    REQUIRE(data.size() == 1);
    REQUIRE(data.at(0) == static_cast<char>(0));

    osmium::memory::Buffer write_buffer{1024};
    {
        osmium::builder::WayNodeListBuilder builder{write_buffer};
        const auto d = osmium::coda::detail::decode_nodes(&builder, data);
        REQUIRE(d.empty());
    }
    write_buffer.commit();
    REQUIRE(write_buffer.committed() > 0);

    const auto &written_nodes = write_buffer.get<osmium::WayNodeList>(0);
    REQUIRE(written_nodes.empty());
}

TEST_CASE("Encode and decode node list with one node") {
    osmium::memory::Buffer buffer{1024};
    osmium::builder::add_way_node_list(buffer, _nodes({42}));

    std::string data;
    const auto &nodes = buffer.get<osmium::WayNodeList>(0);
    osmium::coda::detail::encode_nodes(&data, nodes);
    REQUIRE(data.size() == 2);
    REQUIRE(data.at(0) == static_cast<char>(1));

    osmium::memory::Buffer write_buffer{1024};
    {
        osmium::builder::WayNodeListBuilder builder{write_buffer};
        const auto d = osmium::coda::detail::decode_nodes(&builder, data);
        REQUIRE(d.empty());
    }
    write_buffer.commit();
    REQUIRE(write_buffer.committed() > 0);

    const auto &written_nodes = write_buffer.get<osmium::WayNodeList>(0);
    REQUIRE(written_nodes.size() == nodes.size());
    REQUIRE(written_nodes.begin()->positive_ref() == 42);
}

TEST_CASE("Encode and decode node list with one node and extra bytes at the end") {
    osmium::memory::Buffer buffer{1024};
    osmium::builder::add_way_node_list(buffer, _nodes({42}));

    std::string data;
    const auto &nodes = buffer.get<osmium::WayNodeList>(0);
    osmium::coda::detail::encode_nodes(&data, nodes);
    REQUIRE(data.size() == 2);
    REQUIRE(data.at(0) == static_cast<char>(1));
    data += 'x';

    osmium::memory::Buffer write_buffer{1024};
    {
        osmium::builder::WayNodeListBuilder builder{write_buffer};
        const auto d = osmium::coda::detail::decode_nodes(&builder, data);
        REQUIRE(d.size() == 1);
        REQUIRE(d.at(0) == 'x');
    }
    write_buffer.commit();
    REQUIRE(write_buffer.committed() > 0);

    const auto &written_nodes = write_buffer.get<osmium::WayNodeList>(0);
    REQUIRE(written_nodes.size() == nodes.size());
    REQUIRE(written_nodes.begin()->positive_ref() == 42);
}

TEST_CASE("Encode and decode node list with many nodes") {
    osmium::memory::Buffer buffer{1024};
    osmium::builder::add_way_node_list(buffer, osmium::builder::attr::_nodes({
        7, 5, 13, 23
    }));

    std::string data;
    const auto &nodes = buffer.get<osmium::WayNodeList>(0);
    osmium::coda::detail::encode_nodes(&data, nodes);
    REQUIRE(data.size() == 5);
    REQUIRE(data.at(0) == static_cast<char>(4));

    osmium::memory::Buffer write_buffer{1024};
    {
        osmium::builder::WayNodeListBuilder builder{write_buffer};
        const auto d = osmium::coda::detail::decode_nodes(&builder, data);
        REQUIRE(d.empty());
    }
    write_buffer.commit();
    REQUIRE(write_buffer.committed() > 0);

    const auto &written_nodes = write_buffer.get<osmium::WayNodeList>(0);
    REQUIRE(written_nodes.size() == nodes.size());
    auto it = written_nodes.cbegin();
    REQUIRE(it++->positive_ref() == 7);
    REQUIRE(it++->positive_ref() == 5);
    REQUIRE(it++->positive_ref() == 13);
    REQUIRE(it++->positive_ref() == 23);
    REQUIRE(it == written_nodes.cend());
}

TEST_CASE("Decode incomplete buffer as node list fails") {
    std::string data;

    SECTION("count too large") {
        data += static_cast<char>(1);
    }

    SECTION("varint too short") {
        data += static_cast<char>(1);
        data += static_cast<char>(255);
    }

    osmium::memory::Buffer write_buffer{1024};
    osmium::builder::WayNodeListBuilder builder{write_buffer};
    REQUIRE_THROWS(osmium::coda::detail::decode_nodes(&builder, data));
}
