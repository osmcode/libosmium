#include "catch.hpp"

#include "utils.hpp"

#include <osmium/coda/database.hpp>
#include <osmium/io/opl_input.hpp>

namespace {

void create_empty_db(const std::filesystem::path& directory) {
    osmium::coda::DatabaseConfig config;
    config.with_indexes = true;
    osmium::coda::Database db{directory, config};
    db.open();
    db.close();
}

} // anonymous namespace

TEST_CASE("Basic database function in create mode") {
    const test_directory dir{"test_dir"};
    const auto dbdir = dir.path() / "test.coda";

    osmium::coda::DatabaseConfig config;
    config.mode = osmium::coda::database_mode::create;
    config.with_indexes = true;

    osmium::coda::Database db{dbdir, config};
    db.open();

    const osmium::io::File file{with_data_dir("t/coda/data.osm.opl")};
    osmium::io::Reader reader{file};

    while (auto buffer = reader.read()) {
        for (const auto& object : buffer.select<osmium::OSMObject>()) {
            db.add_object(object);
        }
    }
    db.build_way_index();
    db.build_relation_indexes();

    osmium::memory::Buffer buffer{1024};

    auto* node = db.get_node(buffer, 11);
    REQUIRE(node);
    REQUIRE(node->id() == 11);
    REQUIRE(node->location() == osmium::Location{11.0, 11.0});
    REQUIRE(node->tags().empty());

    node = db.get_node(buffer, 12);
    REQUIRE(node);
    REQUIRE(node->id() == 12);
    REQUIRE(node->location() == osmium::Location{12.0, 12.0});
    REQUIRE(node->tags().size() == 1);
    REQUIRE(node->tags().get_value_by_key("foo") == std::string{"bar"});

    REQUIRE_FALSE(db.get_way(buffer, 10));

    auto *way = db.get_way(buffer, 20);
    REQUIRE(way);
    REQUIRE(way->id() == 20);
    REQUIRE(way->nodes().size() == 3);
    REQUIRE(way->tags().size() == 1);
    REQUIRE(way->tags().get_value_by_key("abc") == std::string{"def"});

    REQUIRE_FALSE(db.get_way(buffer, 29));

    auto *relation = db.get_relation(buffer, 30);
    REQUIRE(relation);
    REQUIRE(relation->id() == 30);
    REQUIRE(relation->members().size() == 1);
    REQUIRE(relation->tags().size() == 1);
    REQUIRE(relation->tags().get_value_by_key("type") == std::string{"test"});

    auto& n2w = db.n2w_store();

    auto nodes = n2w.get(11);
    REQUIRE(nodes.size() == 1);
    REQUIRE(nodes.at(0) == 20);

    nodes = n2w.get(12);
    REQUIRE(nodes.size() == 1);
    REQUIRE(nodes.at(0) == 20);

    auto& w2r = db.w2r_store();

    auto members = w2r.get(20);
    REQUIRE(members.size() == 1);
    REQUIRE(members.at(0) == 30);

}

TEST_CASE("Basic database function in update mode") {
    const test_directory dir{"test_dir"};
    const auto dbdir = dir.path() / "test.coda";

    create_empty_db(dbdir);

    osmium::coda::DatabaseConfig config;
    config.mode = osmium::coda::database_mode::update;
    config.with_indexes = true;

    osmium::coda::Database db{dbdir, config};
    db.open();

    const osmium::io::File file{with_data_dir("t/coda/data.osm.opl")};
    osmium::io::Reader reader{file};

    while (auto buffer = reader.read()) {
        for (const auto& object : buffer.select<osmium::OSMObject>()) {
            db.update_object(object);
        }
    }
    db.build_way_index();
    db.build_relation_indexes();

    osmium::memory::Buffer buffer{1024};

    auto* node = db.get_node(buffer, 11);
    REQUIRE(node);
    REQUIRE(node->id() == 11);
    REQUIRE(node->location() == osmium::Location{11.0, 11.0});
    REQUIRE(node->tags().empty());

    node = db.get_node(buffer, 12);
    REQUIRE(node);
    REQUIRE(node->id() == 12);
    REQUIRE(node->location() == osmium::Location{12.0, 12.0});
    REQUIRE(node->tags().size() == 1);
    REQUIRE(node->tags().get_value_by_key("foo") == std::string{"bar"});

    REQUIRE_FALSE(db.get_way(buffer, 10));

    auto *way = db.get_way(buffer, 20);
    REQUIRE(way);
    REQUIRE(way->id() == 20);
    REQUIRE(way->nodes().size() == 3);
    REQUIRE(way->tags().size() == 1);
    REQUIRE(way->tags().get_value_by_key("abc") == std::string{"def"});

    REQUIRE_FALSE(db.get_way(buffer, 29));

    auto *relation = db.get_relation(buffer, 30);
    REQUIRE(relation);
    REQUIRE(relation->id() == 30);
    REQUIRE(relation->members().size() == 1);
    REQUIRE(relation->tags().size() == 1);
    REQUIRE(relation->tags().get_value_by_key("type") == std::string{"test"});

    auto& n2w = db.n2w_store();

    auto nodes = n2w.get(11);
    REQUIRE(nodes.size() == 1);
    REQUIRE(nodes.at(0) == 20);

    nodes = n2w.get(12);
    REQUIRE(nodes.size() == 1);
    REQUIRE(nodes.at(0) == 20);

    auto& w2r = db.w2r_store();

    auto members = w2r.get(20);
    REQUIRE(members.size() == 1);
    REQUIRE(members.at(0) == 30);

}
