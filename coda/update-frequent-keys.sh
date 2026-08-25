#!/usr/bin/bash
#
#  Create a list of keys and their frequency using the taginfo API.
#  Updates the data in `frequent-keys.json`.
#

MIN_COUNT=10000    # minimum number of objects with this key
MAX_ENTRIES=100000 # maximum number of entries in resulting list

curl --silent 'https://taginfo.openstreetmap.org/api/4/keys/all?sortname=count_all&sortorder=desc' \
    | jq --argjson min_count $MIN_COUNT \
         --argjson max_entries $MAX_ENTRIES \
         '.data[0:$max_entries] | map({key: .key, count_all: .count_all}) | map(select(.count_all >= $min_count))' >frequent-keys.json

