/*

  EXAMPLE osmium_coda_query

  Look up an OSM object, location or index entry in the CODA database.

  DEMONSTRATES USE OF:
  * CODA database

  LICENSE
  The code in this example file is released into the Public Domain.

*/

#include <osmium/coda/database.hpp>
#include <osmium/io/debug_output.hpp>
#include <osmium/osm/types.hpp>
#include <osmium/util/misc.hpp>
#include <osmium/version.hpp>

#include <iostream> // for std::cerr
#include <stdexcept>

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " DATABASE-DIR INDEX ID\n";
        return 2;
    }

    const std::string database{argv[1]};
    const std::string index{argv[2]};
    const auto id = osmium::detail::str_to_int<osmium::object_id_type>(argv[3]);
    if (id == 0) {
        std::cerr << "Invalid id: " << argv[3] << '\n';
        return 2;
    }

    const osmium::io::File output_file{"-", "debug,add_metadata=false"};
    bool found = false;

    try {
        osmium::coda::DatabaseConfig config;
        config.mode = osmium::coda::database_mode::read_only;

        osmium::coda::Database db{database, config};
        db.open();

        osmium::memory::Buffer buffer{1024};

        if (index == "node") {
            found = db.get_node(buffer, id);
        } else if (index == "way") {
            found = db.get_way(buffer, id);
        } else if (index == "relation") {
            found = db.get_relation(buffer, id);
        } else if (index == "location") {
            const auto location = db.get_location(id);
            found = location.is_defined();
            if (found) {
                std::cout << location << '\n';
            }
        } else if (index == "n2w") {
            const auto& pids = db.get_n2w(id);
            found = !pids.empty();
            if (found) {
                for (auto const id : pids) {
                    std::cout << id << '\n';
                }
            }
        } else if (index == "n2r") {
            const auto& pids = db.get_n2r(id);
            found = !pids.empty();
            if (found) {
                for (auto const id : pids) {
                    std::cout << id << '\n';
                }
            }
        } else if (index == "w2r") {
            const auto& pids = db.get_w2r(id);
            found = !pids.empty();
            if (found) {
                for (auto const id : pids) {
                    std::cout << id << '\n';
                }
            }
        } else {
            throw std::runtime_error{"Unknown index: " + index};
        }
        db.close();

        if (found && buffer.committed() > 0) {
            osmium::io::Writer writer{output_file};
            writer(std::move(buffer));
            writer.close();
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 2;
    }

    return found ? 0 : 1;
}

