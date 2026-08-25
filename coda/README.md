
# CODA

This directory contains some support scripts and data for the CODA database.
This is only interesting for libosmium developers who want to change the CODA
data format.

The files `frequent-keys.json` and `frequent-tags.json` contain the most often
used keys and tags. These are used to create dictionaries for storing those
keys and tags more efficiently in the CODA database.

Use the `update-frequent-keys.sh` and `update-frequent-tags.sh` scripts to
update the `frequent-keys.json` and `frequent-tags.json` files.

Use the `generate-cpp-code.sh` script to generate the C++ code used in
libosmium to initialize the dictionaries from the JSON files.

Consider using a new CODA database version number when changing these!

