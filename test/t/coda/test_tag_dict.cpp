#include "catch.hpp"

#include <osmium/builder/attr.hpp>
#include <osmium/builder/osm_object_builder.hpp>
#include <osmium/coda/detail/tag_dict.hpp>
#include <osmium/memory/buffer.hpp>
#include <osmium/osm/tag.hpp>

#include <algorithm>

using namespace osmium::builder::attr; // NOLINT(google-build-using-namespace)

namespace {

std::size_t check_encode_decode(osmium::memory::Buffer const& input_buffer,
                                osmium::coda::detail::TagDict const &tag_dict) {
    auto const &input_taglist = input_buffer.get<osmium::TagList>(0);
    std::string data;
    tag_dict.encode_tags(&data, input_taglist);

    REQUIRE(data.size() <= input_buffer.committed());

    osmium::memory::Buffer output_buffer{1024};
    {
        osmium::builder::TagListBuilder builder{output_buffer};
        tag_dict.decode_tags(&builder, data);
    }
    output_buffer.commit();
    REQUIRE(input_buffer.committed() == output_buffer.committed());

    auto const &output_taglist = output_buffer.get<osmium::TagList>(0);
    REQUIRE(std::equal(input_taglist.cbegin(), input_taglist.cend(),
                       output_taglist.cbegin(), output_taglist.cend()));

    return data.size();
}

} // anonymous namespace

TEST_CASE("Empty TagDict encoding") {
    osmium::memory::Buffer input_buffer{1024};
    osmium::builder::add_tag_list(input_buffer,
        _tag("highway", "primary"),
        _tag("name", "Main Street"),
        _tag("", "value for empty key"),
        _tag("foo", "")
    );
    input_buffer.commit();

    const osmium::coda::detail::TagDict tag_dict;
    REQUIRE(check_encode_decode(input_buffer, tag_dict) == (1 + 8 + 8) + (1 + 5 + 12) + (1 + 1 + 20) + (1 + 4 + 1));
}

TEST_CASE("Mixed encoding in TagDict") {
    osmium::memory::Buffer input_buffer{1024};
    osmium::builder::add_tag_list(input_buffer,
        _tag("highway", "primary"),
        _tag("name", "Main Street"),
        _tag("oneway", "yes")
    );
    input_buffer.commit();

    osmium::coda::detail::TagDict tag_dict;
    const auto num = tag_dict.init_key_map({"name"});
    tag_dict.init_tag_map({{"highway", "primary"}}, num);

    REQUIRE(check_encode_decode(input_buffer, tag_dict) == (1) + (1 + 12) + (1 + 7 + 4));
}

TEST_CASE("Efficient encoding in TagDict") {
    osmium::memory::Buffer input_buffer{1024};
    osmium::builder::add_tag_list(input_buffer,
        _tag("highway", "primary"),
        _tag("oneway", "yes")
    );
    input_buffer.commit();

    osmium::coda::detail::TagDict tag_dict;
    const auto num = tag_dict.init_key_map({"name"});
    tag_dict.init_tag_map({{"highway", "primary"}, {"oneway", "yes"}}, num);

    REQUIRE(check_encode_decode(input_buffer, tag_dict) == 2);
}
