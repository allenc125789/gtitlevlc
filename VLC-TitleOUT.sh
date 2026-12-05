#!/bin/bash

# Folder select
mediaDIR="$(zenity --file-selection --directory)"
if [ "$mediaDIR" == "" ]; then
    exit
fi

#Set program path
path="$( cd -- "$(dirname "$0")" >/dev/null 2>&1 ; pwd -P )"

#Start VLC w stream to localhost
startVLC="vlc --extraintf rc --rc-host localhost:4212 $mediaDIR"
$startVLC &

#Main Loop, updates 'title.txt', and exits when VLC closes.
while true; do
    title="$(echo get_title | nc -w 1 localhost 4212 | sed '3q;d')"
    title=${title:1}
    echo $title > "$path/title.txt"
    pid="$(pidof vlc)"
    if [[ -z $pid ]]; then
        exit
    fi
done
