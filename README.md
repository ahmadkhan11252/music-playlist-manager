# Music Playlist Manager

A Data Structures and Algorithms project built in C++ with a web interface.
The C++ program is the brain: it stores songs, manages the playlist, queue,
history, search, sorting, favourites, shuffle, repeat, and file save/load.
It also runs a small local web server and sends a beautiful HTML/CSS/JavaScript
page to the browser.

**University of Swabi — BS Software Engineering**

## Live Demo

Try the web version here: https://ahmadkhan11252.github.io/music-playlist-manager/

The live demo mirrors the C++ project features in the browser. The original
project source is `main.cpp`.

## Features

- 42 starting songs, including 10 each by Arijit Singh, Atif Aslam, and Neha Kakkar
- 30-second streaming song previews in the browser
- Add songs to playlist start, end, or after a position
- Delete songs, Next, Previous, and Back
- Play Next queue and history stack
- Search by title or artist, with artist quick filters
- Sort by title, artist, or duration
- Favourites with heart buttons
- Shuffle and repeat OFF / ALL / ONE
- Automatic next-song playback
- Add your own song, duplicate protection, and playlist export
- Save and load playlist from a file
- Console menu and web interface

## Data Structures Used

| Structure | Used for | Complexity |
|---|---|---|
| Array | Song library, capacity 100 | Access O(1), search O(n), bubble sort O(n²) |
| Doubly linked list | Playlist | Next/Previous O(1), delete after search O(n) |
| Queue (FIFO) | Play Next | Enqueue/dequeue O(1) |
| Stack (LIFO) | History / Back | Push/pop O(1) |
| Boolean array | Favourites | Check/toggle O(1) |

The queue and stack are hand-written with nodes, not STL containers.
Everything is in one file: `main.cpp`.

## How to Run

### Windows

Compile with MinGW:

```powershell
g++ -std=c++17 main.cpp -o main.exe
.\main.exe
```

Then choose option **18** and open:

```text
http://127.0.0.1:8080
```

The VS Code Run button also works with this version.

### Linux / macOS

```bash
g++ -std=c++17 main.cpp -o playlist
./playlist
```

Then choose option **18** and open `http://127.0.0.1:8080`.

## Project Structure

```text
main.cpp
index.html        Live web demo for GitHub Pages
README.md
docs/
  REPORT.md
  DEMO-GUIDE.txt
```

## How It Works

1. Songs live in an array library.
2. Playlist songs become nodes in a doubly linked list with `prev` and `next` pointers.
3. Next pushes the current song onto the history stack.
4. If the Play Next queue has a song, it is dequeued and played first.
5. Otherwise shuffle, repeat, or normal next-node logic decides the next song.
6. Back pops the history stack.
7. The browser sends requests such as `/api/add` and `/api/next`; C++ performs
   the operation and replies with JSON for JavaScript to display.

## Notes

Browser playback uses legal 30-second streaming previews, so an internet
connection is needed for audio previews. The DSA features work locally.

## Author

Ahmad Khan — BS Software Engineering, University of Swabi.
