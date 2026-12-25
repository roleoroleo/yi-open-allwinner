#!/bin/sh
#
# wifi.sh - Wi-Fi of the System page
#
#   wifi.sh?action=scan    the networks seen by wlan0: {"wifi":["ssid",...,""]}
#   wifi.sh?action=info    the saved configuration, never the password:
#                          {"ssid":"...","key":true|false,"file":true|false}
#                          ssid and key from mtdblock6 or mtdblock7 (offsets 28
#                          and 92, 64 bytes each); file: etc/wpa_supplicant.conf
#                          exists and wifi_start.sh uses it instead of mtdblock
#   wifi.sh?action=save    POST {"WIFI_ESSID","WIFI_PASSWORD","WIFI_PASSWORD2"}:
#                          writes SSID and key to mtdblock6 or mtdblock7
#                          (configure_wifi.sh), used at the next boot; with both
#                          passwords empty the saved key is kept. Not saved:
#                          {"error":"true","message":"reason"}

removedoublequotes(){
  echo "$(sed 's/^"//g;s/"$//g')"
}

YI_HACK_PREFIX="/tmp/sd/yi-hack"
MTD6=/dev/mtdblock6
MTD7=/dev/mtdblock7
MTD=/dev/mtdblock7

. $YI_HACK_PREFIX/www/cgi-bin/validate.sh

if ! $(validateQueryString $QUERY_STRING); then
    printf "Content-type: application/json\r\n\r\n"
    printf "{\n"
    printf "\"%s\":\"%s\"\\n" "error" "true"
    printf "}"
    exit
fi

ACTION="none"

PARAM="$(echo $QUERY_STRING | cut -d'=' -f1)"
VAL="$(echo $QUERY_STRING | cut -d'=' -f2)"
SSID=""
PWD=""
PWD2=""

if [ "$PARAM" == "action" ]; then
     ACTION=$VAL
fi

if [ "$(cat /proc/mtd | grep mtd6 | grep conf | grep -c ^)" == "1" ]; then
    MTD=$MTD6
else
    MTD=$MTD7
fi

# saved SSID and key (NUL padded)
saved_ssid() {
    dd bs=1 skip=28 count=64 if=$MTD 2>/dev/null | tr -d '\000'
}
saved_key() {
    dd bs=1 skip=92 count=64 if=$MTD 2>/dev/null | tr -d '\000'
}

if [ "$ACTION" == "scan" ]; then

    printf "Content-type: application/json\r\n\r\n"
    # iwlist writes the special bytes of the names as \xNN; jq writes the names
    # as JSON strings (quotes, backslashes, ...). Hidden networks are skipped.
    iwlist wlan0 scan | sed -n 's/^[ \t]*ESSID:"\(.*\)"[ \t]*$/\1/p' | \
        sed 's/\\/\\\\/g; s/\\\\x\([0-9A-Fa-f][0-9A-Fa-f]\)/\\x\1/g; s/\\x00//g; /^ *$/d' | \
        while IFS= read -r l; do printf '%b\n' "$l"; done | \
        jq -R -s -c '{wifi: (split("\n") | map(select(. != "")) + [""])}'

elif [ "$ACTION" == "info" ]; then

    CUR_SSID=$(saved_ssid)
    CUR_KEY=$(saved_key)
    if [ -n "$CUR_KEY" ]; then KEY_SET=true; else KEY_SET=false; fi
    if [ -f $YI_HACK_PREFIX/etc/wpa_supplicant.conf ]; then FILE=true; else FILE=false; fi

    printf "Content-type: application/json\r\n\r\n"
    jq -n -c --arg ssid "$CUR_SSID" --argjson key $KEY_SET --argjson file $FILE \
        '{ssid: $ssid, key: $key, file: $file}'

elif [ "$ACTION" == "save" ]; then

    read -r POST_DATA
    rm -f /tmp/configure_wifi.cfg

    # Validate json
    VALID=$(echo "$POST_DATA" | jq -e . >/dev/null 2>&1; echo $?)
    if [ "$VALID" != "0" ]; then
        printf "Content-type: application/json\r\n\r\n"
        printf "{\n"
        printf "\"%s\":\"%s\"\\n" "error" "true"
        printf "}"
        exit
    fi
    KEYS=$(echo "$POST_DATA" | jq keys_unsorted[])
    for KEY in $KEYS; do
        KEY=$(echo $KEY | removedoublequotes)
        VALUE=$(echo "$POST_DATA" | jq -r .$KEY)
        if [ $KEY == "WIFI_ESSID" ]; then
            SSID=$VALUE
        elif [ $KEY == "WIFI_PASSWORD" ]; then
            PWD=$VALUE
        elif [ $KEY == "WIFI_PASSWORD2" ]; then
            PWD2=$VALUE
        fi
    done

    # both passwords empty: keep the saved key
    if [ -z "$PWD" ] && [ -z "$PWD2" ]; then
        PWD=$(saved_key)
        PWD2=$PWD
    fi

    MESSAGE=""
    if [ "$PWD" != "$PWD2" ]; then
        MESSAGE="passwords don't match"
    else
        echo "wifi_ssid=$SSID" > /tmp/configure_wifi.cfg
        echo "wifi_psk=$PWD" >> /tmp/configure_wifi.cfg
        if ! OUT=$($YI_HACK_PREFIX/script/configure_wifi.sh 2> /dev/null); then
            MESSAGE=$(echo "$OUT" | sed -n 's/^error: //p')
            [ -n "$MESSAGE" ] || MESSAGE="generic error"
        fi
        sleep 1
        rm -f /tmp/configure_wifi.cfg
    fi

    if [ -z "$MESSAGE" ]; then
        printf "Content-type: application/json\r\n\r\n"
        printf "{\n"
        printf "\"%s\":\"%s\"\\n" "error" "false"
        printf "}"
    else
        printf "Content-type: application/json\r\n\r\n"
        printf "{\n"
        printf "\"%s\":\"%s\",\n" "error" "true"
        printf "\"%s\":\"%s\"\n" "message" "$MESSAGE"
        printf "}"
    fi

fi
