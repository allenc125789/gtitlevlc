> [!IMPORTANT]
> **Tested on: Debian, Bazzite**
>
> <sub>Other distributions MAY work, but not tested yet.</sub>

# gtitlevlc

Extracts title metadata from VLC and writes it to file.

## Dependancies
- `vlc`

## Description
I made this for my girlfriend. She needed an easy-to-use program that worked on Bazzite, and I needed some C practice. Should run on any/most Linux distros.

This program is made to be used in addition to VLC+OBS, especially for live-streamers, but can be used for other programs that need VLC title metadata. It grabs the title from what is currently playing in your VLC Media Player and saves it in a .txt file. You can then use the constantly updating text file for OBS (eg. Listing title's of currently playing music in streams.)

## How it works
The program does as follows when running:
1. Opens the folder selection menu, to select a playlist folder. 
2. Starts VLC in random(-Z) and loop(-L) mode, then transmits metadata over TCP localhost.
3. Filters and cleans up metdata to extract the title, then saves it inside your `~/Music` folder as `vlc-title.txt`.
4. Watches VLC while updating, terminates itself if VLC closes.

## Install
**Debian / Ubuntu / etc.**

1. Download the latest [release](https://github.com/allenc125789/gtitlevlc/releases/latest) binary file, `gtitlevlc`
2. Mark as executable (Right click->Properties->Permission-> ☑ Executable as program) OR (`chmod +x ./gtitlevlc`)
3. Run it.

## Build
`gcc -o gtitlevlc gtitlevlc.c`
