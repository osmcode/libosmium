/*

  EXAMPLE osmium_coda_dump

  Reads the contents of the database and dump all objects to the output file.

  DEMONSTRATES USE OF:
  * CODA database

  LICENSE
  The code in this example file is released into the Public Domain.

*/

#include <osmium/coda/database.hpp>
#include <osmium/io/any_output.hpp>

#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " DATABASE-DIR OSM-FILE\n";
        return 1;
    }

    const std::string database{argv[1]};

    try {
        osmium::coda::DatabaseConfig config;
        config.mode = osmium::coda::database_mode::read_only;

        osmium::coda::Database db{database, config};

        const osmium::io::File output_file{argv[2]};

        osmium::io::Header header;
        header.set("generator", "osmium_coda_dump");
        header.set("sorting", "Type_then_ID");

        osmium::io::Writer writer{output_file, header, osmium::io::overwrite::allow};

        db.open();

        db.dump(writer);

        db.close();

        writer.close();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 2;
    }

    return 0;
}

