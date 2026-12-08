> [!NOTE]
> Bash version. Originally wrote in, then translated to C.

> [!WARNING]
> Will not likely receive updates, unlike the C version.

# gtitlevlc

Saves title metadata from VLC into a text document.

### Dependancies
- `vlc`

## Description
I made this for my girlfriend. She needed an easy-to-use program that worked on Bazzite, and I needed some C practice.

This program is made to be used in addition to VLC + OBS for especially streamers. It grabs the title from what is currently playing in your VLC Media Player and saves it in a .txt file. You can then use the constantly updating text file for OBS (eg. Listing title's of currently playing music in streams.)

## How it works
The program does as follows, when running:
1. Opens the folder selection menu, to select a playlist folder.
2. Starts VLC in random(-Z) and loop(-L) mode, and transmits metadata over TCP localhost.
3. filters and cleans up metdata to extract the title, then saves it inside your `~/Music` folder as `vlc-title.txt`.
4. Watches VLC while updating, terminates itself if VLC closes.

