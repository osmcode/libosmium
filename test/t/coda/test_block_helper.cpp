#include "catch.hpp"

#include <osmium/coda/detail/block_helper.hpp>

TEST_CASE("block_helper basics") {
    REQUIRE(osmium::coda::detail::block_helper<5>::size() == 32);
    REQUIRE(osmium::coda::detail::block_helper<5>::block_id(100) == 3);
    REQUIRE(osmium::coda::detail::block_helper<5>::local_id(100) == 4);
    REQUIRE(osmium::coda::detail::block_helper<5>::id_base(3) == 96);

    REQUIRE(osmium::coda::detail::block_helper<3>::size() == 8);
    REQUIRE(osmium::coda::detail::block_helper<3>::block_id(100) == 12);
    REQUIRE(osmium::coda::detail::block_helper<3>::local_id(100) == 4);
    REQUIRE(osmium::coda::detail::block_helper<3>::id_base(12) == 96);
}
