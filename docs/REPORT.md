# Music Playlist Manager

## Data Structures and Algorithms (C++) Project Report

**University of Swabi — BS Software Engineering**
**Prepared by:** Ahmad Khan

---

## 1. Introduction

Music Playlist Manager is a music playlist system built to show how core
data structures work in a real application. About 60% of the project is C++:
all data structures, playlist logic, search, sort, file handling, and a small
local web server are written in a single `main.cpp` file. The remaining 40%
is the web page (HTML, CSS, JavaScript) that the C++ server sends to the
browser. The page only displays data and sends button clicks; every decision
is made in C++.

## 2. Problem Statement

A music player must store a song library, maintain an ordered playlist that
supports adding and deleting songs, play requested songs in order, and
remember previously played songs. Each of these tasks needs a different data
structure, which makes a playlist manager an ideal DSA project.

## 3. Objectives

- Store a fixed song library with fast access by number.
- Maintain a playlist with add, delete, Next, and Previous operations.
- Support "Play Next" requests in first-come, first-served order.
- Remember play history so the user can go Back.
- Search songs by title or artist and sort the library by title, artist, or duration.
- Save and load the playlist using file handling.
- Provide both a console menu and a web interface.

## 4. Data Structures Used

| Structure | Used for | Why | Main operations |
|---|---|---|---|
| Array | Song library | Fixed songs, direct access by index | Access O(1) |
| Doubly linked list | Playlist | Easy insert/delete, Next and Previous pointers | Add at end O(1), delete after search O(n), Next/Previous O(1) |
| Queue (FIFO) | Play Next | First requested song plays first | Enqueue/dequeue O(1) |
| Stack (LIFO) | History / Back | Last played song returns first | Push/pop O(1) |

The queue and stack are written by hand using nodes, not STL containers.
Linear search is O(n) and bubble sort is O(n²).

## 5. How the System Works

1. The library starts with 42 songs in an array with capacity for 100. It includes 10 songs each by Arijit Singh, Atif Aslam, and Neha Kakkar. The user picks songs by number or adds a custom song.
2. Added songs become nodes in a doubly linked list. Each node stores the
   song plus `prev` and `next` pointers. The playlist tracks `head`, `tail`,
   and `current`.
3. Pressing Next first pushes the current song onto the history stack. Then,
   if the Play Next queue is not empty, the front song is dequeued and played.
   Otherwise the playlist moves to the next node.
4. Back pops the top of the history stack and plays it.
5. Search scans the array linearly and matches part of the title or artist,
   ignoring capital and small letters.
6. Sort uses bubble sort to arrange the library by title, artist, or duration.
7. Save writes the playlist to `playlist.txt` in the format
   `title|artist|durationSeconds`. Load reads the file and rebuilds the
   linked list.
8. For the web interface, C++ runs a small local server using Windows
   sockets (Winsock). The browser sends requests such as `/api/add` and
   `/api/next`; C++ performs the operation and replies with JSON data, which
   JavaScript displays.

## 6. Features

- Show song library
- Add song to start, end, or after a position in the playlist
- Delete a song from the playlist
- Next and Previous song
- Add songs to the Play Next queue and view the queue
- Back to last played song and view history
- Search by title or artist, with artist quick filters
- Sort library by title, artist, or duration
- Favourites with heart buttons and a favourites filter
- Shuffle, repeat OFF/ALL/ONE, and automatic next-song playback
- Add your own song, duplicate protection, and playlist export
- 30-second streaming song previews in the browser
- Save and load playlist from a file
- Console menu (options 1–23) and web interface at `http://127.0.0.1:8080`

## 7. How to Run

Everything is in one file: `main.cpp`. A ready-made `main.exe` is also
included.

- Easiest: double-click `main.exe`, choose option 18, then open
  `http://127.0.0.1:8080` in a browser.
- VS Code Run button also works with the final version.
- Compile yourself (Windows, MinGW):
  `g++ -std=c++17 main.cpp -o main.exe`
  then run `.\main.exe`.

## 8. Testing

| Test | Expected result | Result |
|---|---|---|
| Show library | 42 songs listed with artist and duration | Pass |
| Add songs to end/start/after position | Playlist order updates correctly | Pass |
| Delete song | Song removed, links repaired | Pass |
| Next with empty queue | Next playlist song plays | Pass |
| Next with Play Next queue | Queued song plays before playlist song | Pass |
| Back | Last played song returns (LIFO) | Pass |
| Search "rain" | Matching titles shown | Pass |
| Sort library | Sorted correctly by title, artist, and duration | Pass |
| Save, delete, load | Deleted song restored from file | Pass |
| Web page buttons | Add, Next, Back, Delete, Sort, Save, Load all work | Pass |
| Invalid song number/position | Error message, program continues | Pass |

## 9. Limitations and Future Improvements

- Browser playback uses legal 30-second streaming previews, not full songs.
- The library array capacity is 100 songs; a dynamic structure could grow beyond that.
- Future work: multiple named playlists, user accounts, recommendations,
  and a database for permanent storage.

## 10. Conclusion

This project shows that choosing the right data structure makes each feature
simple and efficient: an array for the fixed library, a doubly linked list
for the changing playlist, a queue for Play Next requests, and a stack for
history. Connecting C++ to a web page also demonstrates how a backend "brain"
and a frontend "face" work together in real software.

---

## Viva Questions and Simple Answers

**Why an array for the library?**
The songs are fixed and access by number is O(1).

**Why a doubly linked list for the playlist?**
Songs are added and deleted often, and we need both Next and Previous,
which the `next` and `prev` pointers give in O(1).

**Why a queue for Play Next?**
Requests should play in the order they were made: first in, first out.

**Why a stack for history?**
Back should return the most recently played song: last in, first out.

**What is the complexity of search and sort?**
Linear search is O(n). Bubble sort is O(n²).

**How does the web page talk to C++?**
C++ runs a local server. The page sends requests, C++ does the data
structure work and replies with JSON, and JavaScript shows the result.


**How do favourites work?**
A parallel boolean array marks favourite songs, so checking one is O(1).

**How does adding your own song work?**
It is inserted at the end of the library array. Duplicate checking is O(n), insertion is O(1).

**How does shuffle work?**
The program chooses a random position and traverses the doubly linked list to that node, O(n).

**How does repeat ALL work?**
At the end, the playlist uses its head pointer to return to the first song in O(1). Repeat ONE keeps the current song.
