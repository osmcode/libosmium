/*

  EXAMPLE osmium_coda_compact

  Runs a compaction of the database.

  DEMONSTRATES USE OF:
  * CODA database

  LICENSE
  The code in this example file is released into the Public Domain.

*/

#include <osmium/coda/database.hpp>

#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " DATABASE-DIR\n";
        return 1;
    }

    const std::string database{argv[1]};

    try {
        osmium::coda::DatabaseConfig config;
        config.mode = osmium::coda::database_mode::update;

        osmium::coda::Database db{database, config};

        db.open();

        std::cerr << "Running compaction...\n";
        if (db.has_locations()) {
            std::cerr << "  locations...\n";
            db.location_store().compact();
        }

        if (db.has_indexes()) {
            std::cerr << "  n2w...\n";
            db.n2w_store().compact();
            std::cerr << "  n2r...\n";
            db.n2r_store().compact();
            std::cerr << "  w2r...\n";
            db.w2r_store().compact();
            std::cerr << "  r2r...\n";
            db.r2r_store().compact();
        }

        if (db.has_nodes()) {
            std::cerr << "  nodes...\n";
            db.node_store().compact();
        }
        std::cerr << "  ways...\n";
        db.way_store().compact();
        std::cerr << "  relations...\n";
        db.relation_store().compact();

        db.close();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 2;
    }

    return 0;
}

