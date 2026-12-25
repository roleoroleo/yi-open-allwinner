#!/bin/sh

printf "Content-type: application/json\r\n\r\n"
printf "{\"records\":[\n"

# folders named in local time (record); the other names are skipped
ls -r /tmp/sd/record | awk '
/^[0-9][0-9][0-9][0-9]Y[0-9][0-9]M[0-9][0-9]D[0-9][0-9]H$/ {
    if (n++)
        printf "},\n"
    printf "{\n\"datetime\":\"Date: %s-%s-%s Time: %s:00\",\n\"dirname\":\"%s\"\n",
        substr($0, 1, 4), substr($0, 6, 2), substr($0, 9, 2), substr($0, 12, 2), $0
}
END {
    if (n)
        printf "}\n"
}'

printf "]}\n"
