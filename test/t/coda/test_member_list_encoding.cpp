#include "catch.hpp"

#include <osmium/builder/attr.hpp>
#include <osmium/builder/osm_object_builder.hpp>
#include <osmium/coda/detail/member_list_encoding.hpp>

using namespace osmium::builder::attr; // NOLINT(google-build-using-namespace)

TEST_CASE("Decode empty buffer as member list") {
    const std::string data;
    osmium::memory::Buffer write_buffer{1024};
    {
        osmium::builder::RelationMemberListBuilder builder{write_buffer};
        const auto d = osmium::coda::detail::decode_members(&builder, data);
        REQUIRE(d.empty());
    }
    write_buffer.commit();
    REQUIRE(write_buffer.committed() > 0);

    const auto &written_members = write_buffer.get<osmium::RelationMemberList>(0);
    REQUIRE(written_members.empty());
}

TEST_CASE("Encode and decode member list with no members") {
    osmium::memory::Buffer buffer{1024};
    {
        const osmium::builder::RelationMemberListBuilder builder{buffer};
    }
    buffer.commit();
    REQUIRE(buffer.committed() > 0);

    std::string data;
    const auto &members = buffer.get<osmium::RelationMemberList>(0);
    osmium::coda::detail::encode_members(&data, members);
    REQUIRE(data.size() == 1);
    REQUIRE(data.at(0) == char(0));

    osmium::memory::Buffer write_buffer{1024};
    {
        osmium::builder::RelationMemberListBuilder builder{write_buffer};
        const auto d = osmium::coda::detail::decode_members(&builder, data);
        REQUIRE(d.empty());
    }
    write_buffer.commit();
    REQUIRE(write_buffer.committed() > 0);

    const auto &written_members = write_buffer.get<osmium::RelationMemberList>(0);
    REQUIRE(written_members.empty());
}

TEST_CASE("Encode and decode member list with one member") {
    osmium::memory::Buffer buffer{1024};
    osmium::builder::add_relation(buffer,
        _id(123),
        _members({
            {osmium::item_type::way, 42, "outer"}
        })
    );

    std::string data;
    const auto &members = buffer.get<osmium::Relation>(0).members();
    osmium::coda::detail::encode_members(&data, members);
    REQUIRE(!data.empty());
    REQUIRE(data.at(0) == char(1));

    osmium::memory::Buffer write_buffer{1024};
    {
        osmium::builder::RelationMemberListBuilder builder{write_buffer};
        const auto d = osmium::coda::detail::decode_members(&builder, data);
        REQUIRE(d.empty());
    }
    write_buffer.commit();
    REQUIRE(write_buffer.committed() > 0);

    const auto &written_members = write_buffer.get<osmium::RelationMemberList>(0);
    REQUIRE(written_members.size() == 1);
    const auto &member = *written_members.begin();
    REQUIRE(member.type() == osmium::item_type::way);
    REQUIRE(member.ref() == 42);
    REQUIRE(member.role() == std::string{"outer"});
}

TEST_CASE("Encode and decode member list with one member and extra byte at the end") {
    osmium::memory::Buffer buffer{1024};
    osmium::builder::add_relation(buffer,
        _id(123),
        _members({
            {osmium::item_type::way, 42, "outer"}
        })
    );

    std::string data;
    const auto &members = buffer.get<osmium::Relation>(0).members();
    osmium::coda::detail::encode_members(&data, members);
    REQUIRE(!data.empty());
    REQUIRE(data.at(0) == char(1));
    data += '@';

    osmium::memory::Buffer write_buffer{1024};
    {
        osmium::builder::RelationMemberListBuilder builder{write_buffer};
        const auto d = osmium::coda::detail::decode_members(&builder, data);
        REQUIRE(d.size() == 1);
        REQUIRE(d.at(0) == '@');
    }
    write_buffer.commit();
    REQUIRE(write_buffer.committed() > 0);

    const auto &written_members = write_buffer.get<osmium::RelationMemberList>(0);
    REQUIRE(written_members.size() == 1);
    const auto &member = *written_members.begin();
    REQUIRE(member.type() == osmium::item_type::way);
    REQUIRE(member.ref() == 42);
    REQUIRE(member.role() == std::string{"outer"});
}

TEST_CASE("Encode and decode member list with many members") {
    osmium::memory::Buffer buffer{1024};
    osmium::builder::add_relation(buffer,
        _id(123),
        _members({
            {osmium::item_type::way, 42, "outer"},
            {osmium::item_type::node, 1, "foo"},
            {osmium::item_type::node, 2, ""},
            {osmium::item_type::relation, 100, "subrel"},
            {osmium::item_type::way, 42, "again"},
            {osmium::item_type::way, 7, "inner"}
        })
    );

    std::string data;
    const auto &members = buffer.get<osmium::Relation>(0).members();
    osmium::coda::detail::encode_members(&data, members);
    REQUIRE(!data.empty());
    REQUIRE(data.at(0) == char(6));

    osmium::memory::Buffer write_buffer{1024};
    {
        osmium::builder::RelationMemberListBuilder builder{write_buffer};
        const auto d = osmium::coda::detail::decode_members(&builder, data);
        REQUIRE(d.empty());
    }
    write_buffer.commit();
    REQUIRE(write_buffer.committed() > 0);

    const auto &written_members = write_buffer.get<osmium::RelationMemberList>(0);
    REQUIRE(written_members.size() == 6);
    auto it = written_members.cbegin();
    REQUIRE(it->type() == osmium::item_type::way);
    REQUIRE(it->ref() == 42);
    REQUIRE(it->role() == std::string{"outer"});
    ++it;
    REQUIRE(it->type() == osmium::item_type::node);
    REQUIRE(it->ref() == 1);
    REQUIRE(it->role() == std::string{"foo"});
    ++it;
    REQUIRE(it->type() == osmium::item_type::node);
    REQUIRE(it->ref() == 2);
    REQUIRE(it->role() == std::string{""});
    ++it;
    REQUIRE(it->type() == osmium::item_type::relation);
    REQUIRE(it->ref() == 100);
    REQUIRE(it->role() == std::string{"subrel"});
    ++it;
    REQUIRE(it->type() == osmium::item_type::way);
    REQUIRE(it->ref() == 42);
    REQUIRE(it->role() == std::string{"again"});
    ++it;
    REQUIRE(it->type() == osmium::item_type::way);
    REQUIRE(it->ref() == 7);
    REQUIRE(it->role() == std::string{"inner"});
    ++it;
    REQUIRE(it == written_members.cend());
}

TEST_CASE("Decode incomplete buffer as member list fails") {
    std::string data;

    SECTION("count too large") {
        data += static_cast<char>(1); // count
    }

    SECTION("missing type field") {
        data += static_cast<char>(2); // count
        data += static_cast<char>(1); // type
    }

    SECTION("invalid type field") {
        data += static_cast<char>(2); // count
        data += static_cast<char>(4); // type
    }

    SECTION("varint too short") {
        data += static_cast<char>(1); // count
        data += static_cast<char>(1); // type
        data += static_cast<char>(255); // varint for id with topmost bit set, should continue
    }

    SECTION("missing role length") {
        data += static_cast<char>(1); // count
        data += static_cast<char>(1); // type
        data += static_cast<char>(1); // id
    }

    SECTION("missing role") {
        data += static_cast<char>(1); // count
        data += static_cast<char>(1); // type
        data += static_cast<char>(1); // id
        data += static_cast<char>(1); // length
    }

    osmium::memory::Buffer write_buffer{1024};
    osmium::builder::RelationMemberListBuilder builder{write_buffer};
    REQUIRE_THROWS(osmium::coda::detail::decode_members(&builder, data));
}
