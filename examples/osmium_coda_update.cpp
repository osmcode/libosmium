/*

  EXAMPLE osmium_coda_update

  Reads the contents of the OSM change file and updates the CODA database.

  DEMONSTRATES USE OF:
  * CODA database

  LICENSE
  The code in this example file is released into the Public Domain.

*/

#include <osmium/coda/database.hpp>
#include <osmium/io/any_input.hpp>

#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " DATABASE-DIR OSM-CHANGE-FILE\n";
        return 1;
    }

    const std::string database{argv[1]};
    const osmium::io::File input_file{argv[2]};

    try {
        osmium::coda::DatabaseConfig config;
        config.mode = osmium::coda::database_mode::update;

        osmium::coda::Database db{database, config};

        osmium::io::Reader reader{input_file};

        db.open();

        while (const osmium::memory::Buffer buffer = reader.read()) {
            for (const auto& object : buffer.select<osmium::OSMObject>()) {
                db.update_object(object);
            }
        }

        db.close();

        reader.close();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 2;
    }

    return 0;
}

