/*

  EXAMPLE osmium_coda_dump_index

  Dump the contents of a database index.

  DEMONSTRATES USE OF:
  * CODA database

  LICENSE
  The code in this example file is released into the Public Domain.

*/

#include <osmium/coda/database.hpp>

#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " DATABASE-DIR INDEX\n";
        return 1;
    }

    const std::string database{argv[1]};
    const std::string index{argv[2]};

    try {
        osmium::coda::DatabaseConfig config;
        config.mode = osmium::coda::database_mode::read_only;

        osmium::coda::Database db{database, config};

        db.open();

        if (!db.has_indexes()) {
            throw std::runtime_error{"Database was created without indexes"};
        }

        db.index_store(index).dump(1);

        db.close();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 2;
    }

    return 0;
}

