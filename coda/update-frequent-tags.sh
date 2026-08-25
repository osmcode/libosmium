#!/usr/bin/bash
#
#  Create a list of tags and their frequency using the taginfo API.
#  Updates the data in `frequent-tags.json`.
#
#  NOTE: The taginfo API for the popular tags only returns the most popular
#        tags, currently only tags appearing at least 10,001 times.
#

MIN_COUNT=10000    # minimum number of objects with this tag
MAX_ENTRIES=100000 # maximum number of entries in resulting list

curl --silent 'https://taginfo.openstreetmap.org/api/4/tags/popular?sortname=count_all&sortorder=desc' \
    | jq --argjson min_count $MIN_COUNT \
         --argjson max_entries $MAX_ENTRIES \
         '.data[0:$max_entries] | map({key: .key, value: .value, count_all: .count_all}) | map(select(.count_all >= $min_count))' >frequent-tags.json

