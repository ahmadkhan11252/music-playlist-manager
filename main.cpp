#include <iostream>
#include <string>
#include <fstream>
#include <cctype>
#ifdef _WIN32
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0601
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET SocketType;
typedef int (WINAPI *WSAStartupFn)(WORD, LPWSADATA);
typedef SOCKET (WINAPI *SocketFn)(int, int, int);
typedef int (WINAPI *BindFn)(SOCKET, const sockaddr*, int);
typedef int (WINAPI *ListenFn)(SOCKET, int);
typedef SOCKET (WINAPI *AcceptFn)(SOCKET, sockaddr*, int*);
typedef int (WINAPI *RecvFn)(SOCKET, char*, int, int);
typedef int (WINAPI *SendFn)(SOCKET, const char*, int, int);
typedef int (WINAPI *SetsockoptFn)(SOCKET, int, int, const char*, int);
typedef int (WINAPI *ClosesocketFn)(SOCKET);
static WSAStartupFn dynWSAStartup = NULL;
static SocketFn dynSocket = NULL;
static BindFn dynBind = NULL;
static ListenFn dynListen = NULL;
static AcceptFn dynAccept = NULL;
static RecvFn dynRecv = NULL;
static SendFn dynSend = NULL;
static SetsockoptFn dynSetsockopt = NULL;
static ClosesocketFn dynClosesocket = NULL;
static bool loadWinsock() {
    HMODULE dll = LoadLibraryA("ws2_32.dll");
    if (dll == NULL) return false;
    dynWSAStartup = (WSAStartupFn)GetProcAddress(dll, "WSAStartup");
    dynSocket = (SocketFn)GetProcAddress(dll, "socket");
    dynBind = (BindFn)GetProcAddress(dll, "bind");
    dynListen = (ListenFn)GetProcAddress(dll, "listen");
    dynAccept = (AcceptFn)GetProcAddress(dll, "accept");
    dynRecv = (RecvFn)GetProcAddress(dll, "recv");
    dynSend = (SendFn)GetProcAddress(dll, "send");
    dynSetsockopt = (SetsockoptFn)GetProcAddress(dll, "setsockopt");
    dynClosesocket = (ClosesocketFn)GetProcAddress(dll, "closesocket");
    return dynWSAStartup && dynSocket && dynBind && dynListen && dynAccept && dynRecv && dynSend && dynSetsockopt && dynClosesocket;
}
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
typedef int SocketType;
#define INVALID_SOCKET -1
#define closesocket close
#endif
#include <sstream>
#include <cstdlib>
#include <ctime>
using namespace std;

SocketType openSocket() {
#ifdef _WIN32
    return dynSocket(AF_INET, SOCK_STREAM, 0);
#else
    return socket(AF_INET, SOCK_STREAM, 0);
#endif
}
int bindSocket(SocketType s, sockaddr_in &address) {
#ifdef _WIN32
    return dynBind(s, (sockaddr*)&address, sizeof(address));
#else
    return bind(s, (sockaddr*)&address, sizeof(address));
#endif
}
int listenSocket(SocketType s) {
#ifdef _WIN32
    return dynListen(s, 10);
#else
    return listen(s, 10);
#endif
}
SocketType acceptSocket(SocketType s) {
#ifdef _WIN32
    return dynAccept(s, NULL, NULL);
#else
    return accept(s, NULL, NULL);
#endif
}
int receiveData(SocketType s, char* buffer, int length) {
#ifdef _WIN32
    return dynRecv(s, buffer, length, 0);
#else
    return recv(s, buffer, length, 0);
#endif
}
int sendData(SocketType s, const char* data, int length) {
#ifdef _WIN32
    return dynSend(s, data, length, 0);
#else
    return send(s, data, length, 0);
#endif
}
int setSocketOption(SocketType s, int option, const char* value, int length) {
#ifdef _WIN32
    return dynSetsockopt(s, SOL_SOCKET, option, value, length);
#else
    return setsockopt(s, SOL_SOCKET, option, value, length);
#endif
}
void closeSocket(SocketType s) {
#ifdef _WIN32
    dynClosesocket(s);
#else
    close(s);
#endif
}

struct Song {
    string title;
    string artist;
    int durationSeconds;
};

inline string formatDuration(int totalSeconds) {
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;
    string result = to_string(minutes) + ":";
    if (seconds < 10) result += "0";
    result += to_string(seconds);
    return result;
}


string songToJson(Song song) {
    return "{\"title\":\"" + song.title + "\",\"artist\":\"" + song.artist +
           "\",\"duration\":\"" + formatDuration(song.durationSeconds) + "\"}";
}

const int LIBRARY_CAPACITY = 100;
const int INITIAL_LIBRARY_SIZE = 42;
static int libraryCount = INITIAL_LIBRARY_SIZE;
static bool favourites[LIBRARY_CAPACITY] = {false};
static bool shuffleMode = false;
static int repeatMode = 0;

static Song library[LIBRARY_CAPACITY] = {
    {"Midnight Drive",     "Aria Vale",     214},
    {"Golden Hour",        "The Wanderers", 187},
    {"Echoes of You",      "Luna Park",     243},
    {"Heartbeat City",     "Neon Coast",    198},
    {"Paper Planes",       "June Rivers",   176},
    {"Silent Ocean",       "Marina Blue",   265},
    {"Firefly",            "Owen Hart",     201},
    {"Starlight Avenue",   "Violet Sky",    229},
    {"Runaway Summer",     "Coastline",     192},
    {"Broken Compass",     "Eli Stone",     237},
    {"Dancing in Rain",    "Maya Noor",     208},
    {"Last Train Home",    "The Wanderers", 254},
    {"Tum Hi Ho",          "Arijit Singh",  262},
    {"Channa Mereya",      "Arijit Singh",  289},
    {"Kesariya",           "Arijit Singh",  268},
    {"Raabta",             "Arijit Singh",  263},
    {"Agar Tum Saath Ho",  "Arijit Singh",  341},
    {"Phir Bhi Tumko Chaahunga", "Arijit Singh", 351},
    {"Ae Dil Hai Mushkil", "Arijit Singh",  269},
    {"Jaan Nisaar",        "Arijit Singh",  242},
    {"Khairiyat",          "Arijit Singh",  280},
    {"Chaleya",            "Arijit Singh",  200},
    {"Dil Diyan Gallan",   "Atif Aslam",    260},
    {"Jeena Jeena",        "Atif Aslam",    229},
    {"Tera Hone Laga Hoon", "Atif Aslam",   296},
    {"Pehli Nazar Mein",   "Atif Aslam",    318},
    {"Tu Jaane Na",        "Atif Aslam",    338},
    {"Tere Sang Yaara",    "Atif Aslam",    289},
    {"O Saathi",           "Atif Aslam",    252},
    {"Dekhte Dekhte",      "Atif Aslam",    255},
    {"Main Rang Sharbaton Ka", "Atif Aslam", 253},
    {"Be Intehaan",        "Atif Aslam",    283},
    {"Dilbar",             "Neha Kakkar",   180},
    {"Aankh Marey",        "Neha Kakkar",   213},
    {"Coca Cola",          "Neha Kakkar",   167},
    {"Kala Chashma",       "Neha Kakkar",   187},
    {"Morni Banke",        "Neha Kakkar",   214},
    {"Garmi",              "Neha Kakkar",   182},
    {"Badri Ki Dulhania",  "Neha Kakkar",   167},
    {"Mile Ho Tum",        "Neha Kakkar",   251},
    {"Taaron Ke Shehar",   "Neha Kakkar",   210},
    {"Manali Trance",      "Neha Kakkar",   203}
};

inline void displayLibrary() {
    cout << "\n========== SONG LIBRARY ==========\n";
    for (int i = 0; i < libraryCount; i++) {
        cout << i + 1 << ". " << library[i].title
             << " - " << library[i].artist
             << " (" << formatDuration(library[i].durationSeconds) << ")\n";
    }
    cout << "==================================\n";
}

inline bool getSongByNumber(int number, Song &out) {
    if (number < 1 || number > libraryCount) {
        return false;
    }
    out = library[number - 1];
    return true;
}


string toLowerCase(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        text[i] = tolower(text[i]);
    }
    return text;
}

void searchLibraryByTitle(string keyword) {
    string key = toLowerCase(keyword);
    bool found = false;
    cout << "\n========== SEARCH RESULTS ==========\n";
    for (int i = 0; i < libraryCount; i++) {
        string title = toLowerCase(library[i].title);
        string artist = toLowerCase(library[i].artist);
        if (title.find(key) != string::npos || artist.find(key) != string::npos) {
            cout << i + 1 << ". " << library[i].title
                 << " - " << library[i].artist
                 << " (" << formatDuration(library[i].durationSeconds) << ")\n";
            found = true;
        }
    }
    if (!found) {
        cout << "No song found with title containing: " << keyword << "\n";
    }
    cout << "====================================\n";
}

void sortLibrary(string by) {
    for (int i = 0; i < libraryCount - 1; i++) {
        for (int j = 0; j < libraryCount - i - 1; j++) {
            bool shouldSwap = false;
            if (by == "artist") {
                shouldSwap = toLowerCase(library[j].artist) > toLowerCase(library[j + 1].artist);
            } else if (by == "duration") {
                shouldSwap = library[j].durationSeconds > library[j + 1].durationSeconds;
            } else {
                shouldSwap = toLowerCase(library[j].title) > toLowerCase(library[j + 1].title);
            }
            if (shouldSwap) {
                Song temp = library[j];
                library[j] = library[j + 1];
                library[j + 1] = temp;
                bool favTemp = favourites[j];
                favourites[j] = favourites[j + 1];
                favourites[j + 1] = favTemp;
            }
        }
    }
}

void sortLibraryByTitle() {
    sortLibrary("title");
}

bool libraryContains(string title, string artist) {
    for (int i = 0; i < libraryCount; i++) {
        if (toLowerCase(library[i].title) == toLowerCase(title) &&
            toLowerCase(library[i].artist) == toLowerCase(artist)) {
            return true;
        }
    }
    return false;
}

bool addSongToLibrary(Song song) {
    if (libraryCount >= LIBRARY_CAPACITY || song.title.length() == 0 || song.artist.length() == 0) {
        return false;
    }
    if (libraryContains(song.title, song.artist)) {
        return false;
    }
    if (song.durationSeconds <= 0) {
        song.durationSeconds = 180;
    }
    library[libraryCount] = song;
    favourites[libraryCount] = false;
    libraryCount++;
    return true;
}

int favouriteCount() {
    int count = 0;
    for (int i = 0; i < libraryCount; i++) {
        if (favourites[i]) count++;
    }
    return count;
}

struct Node {
    Song data;
    Node* prev;
    Node* next;
};

class Playlist {
private:
    Node* head;
    Node* tail;
    Node* current;
    int size;

    Node* createNode(Song song) {
        Node* newNode = new Node;
        newNode->data = song;
        newNode->prev = NULL;
        newNode->next = NULL;
        return newNode;
    }

    Node* getNodeAtPosition(int position) {
        if (position < 1 || position > size) {
            return NULL;
        }
        Node* temp = head;
        for (int i = 1; i < position; i++) {
            temp = temp->next;
        }
        return temp;
    }

public:
    Playlist() {
        head = NULL;
        tail = NULL;
        current = NULL;
        size = 0;
    }

    ~Playlist() {
        Node* temp = head;
        while (temp != NULL) {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }

    bool isEmpty() {
        return size == 0;
    }

    int getSize() {
        return size;
    }

    void addToEnd(Song song) {
        Node* newNode = createNode(song);
        if (head == NULL) {
            head = newNode;
            tail = newNode;
            current = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        size++;
    }

    void addToStart(Song song) {
        Node* newNode = createNode(song);
        if (head == NULL) {
            head = newNode;
            tail = newNode;
            current = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        size++;
    }

    bool addAfterPosition(int position, Song song) {
        Node* temp = getNodeAtPosition(position);
        if (temp == NULL) {
            return false;
        }
        if (temp == tail) {
            addToEnd(song);
            return true;
        }
        Node* newNode = createNode(song);
        newNode->next = temp->next;
        newNode->prev = temp;
        temp->next->prev = newNode;
        temp->next = newNode;
        size++;
        return true;
    }

    bool deleteAtPosition(int position) {
        Node* temp = getNodeAtPosition(position);
        if (temp == NULL) {
            return false;
        }
        if (temp->prev != NULL) {
            temp->prev->next = temp->next;
        } else {
            head = temp->next;
        }
        if (temp->next != NULL) {
            temp->next->prev = temp->prev;
        } else {
            tail = temp->prev;
        }
        if (current == temp) {
            if (temp->next != NULL) {
                current = temp->next;
            } else {
                current = temp->prev;
            }
        }
        delete temp;
        size--;
        if (size == 0) {
            head = NULL;
            tail = NULL;
            current = NULL;
        }
        return true;
    }

    bool nextSong() {
        if (current == NULL || current->next == NULL) {
            return false;
        }
        current = current->next;
        return true;
    }

    bool previousSong() {
        if (current == NULL || current->prev == NULL) {
            return false;
        }
        current = current->prev;
        return true;
    }

    bool getCurrentSong(Song &out) {
        if (current == NULL) {
            return false;
        }
        out = current->data;
        return true;
    }

    bool setCurrentByTitle(string title) {
        Node* temp = head;
        while (temp != NULL) {
            if (temp->data.title == title) {
                current = temp;
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    bool containsSong(string title, string artist) {
        Node* temp = head;
        while (temp != NULL) {
            if (toLowerCase(temp->data.title) == toLowerCase(title) &&
                toLowerCase(temp->data.artist) == toLowerCase(artist)) {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    int totalDurationSeconds() {
        int total = 0;
        Node* temp = head;
        while (temp != NULL) {
            total += temp->data.durationSeconds;
            temp = temp->next;
        }
        return total;
    }

    bool goToFirst() {
        if (head == NULL) return false;
        current = head;
        return true;
    }

    bool goToLast() {
        if (tail == NULL) return false;
        current = tail;
        return true;
    }

    bool shuffleNext() {
        if (size < 2) return false;
        Node* temp = current;
        while (temp == current) {
            int position = rand() % size + 1;
            temp = getNodeAtPosition(position);
        }
        current = temp;
        return true;
    }

    void clear() {
        Node* temp = head;
        while (temp != NULL) {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
        head = NULL;
        tail = NULL;
        current = NULL;
        size = 0;
    }

    bool saveToFile(string filename) {
        ofstream file(filename.c_str());
        if (!file) {
            return false;
        }
        Node* temp = head;
        while (temp != NULL) {
            file << temp->data.title << "|"
                 << temp->data.artist << "|"
                 << temp->data.durationSeconds << "\n";
            temp = temp->next;
        }
        file.close();
        return true;
    }

    bool loadFromFile(string filename) {
        ifstream file(filename.c_str());
        if (!file) {
            return false;
        }
        clear();
        string line;
        while (getline(file, line)) {
            if (line.length() == 0) {
                continue;
            }
            int firstBar = line.find('|');
            int secondBar = line.find('|', firstBar + 1);
            if (firstBar == (int)string::npos || secondBar == (int)string::npos) {
                continue;
            }
            Song song;
            song.title = line.substr(0, firstBar);
            song.artist = line.substr(firstBar + 1, secondBar - firstBar - 1);
            song.durationSeconds = stoi(line.substr(secondBar + 1));
            addToEnd(song);
        }
        file.close();
        current = head;
        return true;
    }

    string toJson() {
        string result = "[";
        Node* temp = head;
        int position = 1;
        while (temp != NULL) {
            if (position > 1) result += ",";
            result += "{\"position\":" + to_string(position) +
                      ",\"title\":\"" + temp->data.title +
                      "\",\"artist\":\"" + temp->data.artist +
                      "\",\"duration\":\"" + formatDuration(temp->data.durationSeconds) +
                      "\",\"current\":" + (temp == current ? "true" : "false") + "}";
            temp = temp->next;
            position++;
        }
        result += "]";
        return result;
    }

    void displayPlaylist() {
        if (head == NULL) {
            cout << "\nPlaylist is empty.\n";
            return;
        }
        cout << "\n========== PLAYLIST ==========\n";
        Node* temp = head;
        int position = 1;
        while (temp != NULL) {
            if (temp == current) {
                cout << "> ";
            } else {
                cout << "  ";
            }
            cout << position << ". " << temp->data.title
                 << " - " << temp->data.artist
                 << " (" << formatDuration(temp->data.durationSeconds) << ")\n";
            temp = temp->next;
            position++;
        }
        cout << "==============================\n";
    }
};

struct QueueNode {
    Song data;
    QueueNode* next;
};

class PlayNextQueue {
private:
    QueueNode* front;
    QueueNode* rear;
    int size;

public:
    PlayNextQueue() {
        front = NULL;
        rear = NULL;
        size = 0;
    }

    ~PlayNextQueue() {
        while (front != NULL) {
            QueueNode* temp = front;
            front = front->next;
            delete temp;
        }
    }

    bool isEmpty() {
        return size == 0;
    }

    int getSize() {
        return size;
    }

    void enqueue(Song song) {
        QueueNode* newNode = new QueueNode;
        newNode->data = song;
        newNode->next = NULL;
        if (rear == NULL) {
            front = newNode;
            rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        size++;
    }

    bool dequeue(Song &out) {
        if (front == NULL) {
            return false;
        }
        QueueNode* temp = front;
        out = temp->data;
        front = front->next;
        if (front == NULL) {
            rear = NULL;
        }
        delete temp;
        size--;
        return true;
    }

    bool containsSong(string title, string artist) {
        QueueNode* temp = front;
        while (temp != NULL) {
            if (toLowerCase(temp->data.title) == toLowerCase(title) &&
                toLowerCase(temp->data.artist) == toLowerCase(artist)) {
                return true;
            }
            temp = temp->next;
        }
        return false;
    }

    string toJson() {
        string result = "[";
        QueueNode* temp = front;
        bool first = true;
        while (temp != NULL) {
            if (!first) result += ",";
            result += songToJson(temp->data);
            first = false;
            temp = temp->next;
        }
        result += "]";
        return result;
    }

    void displayQueue() {
        if (front == NULL) {
            cout << "\nPlay Next queue is empty.\n";
            return;
        }
        cout << "\n========== PLAY NEXT QUEUE ==========\n";
        QueueNode* temp = front;
        int position = 1;
        while (temp != NULL) {
            cout << position << ". " << temp->data.title
                 << " - " << temp->data.artist
                 << " (" << formatDuration(temp->data.durationSeconds) << ")\n";
            temp = temp->next;
            position++;
        }
        cout << "=====================================\n";
    }
};

struct StackNode {
    Song data;
    StackNode* next;
};

class HistoryStack {
private:
    StackNode* top;
    int size;

public:
    HistoryStack() {
        top = NULL;
        size = 0;
    }

    ~HistoryStack() {
        while (top != NULL) {
            StackNode* temp = top;
            top = top->next;
            delete temp;
        }
    }

    bool isEmpty() {
        return size == 0;
    }

    int getSize() {
        return size;
    }

    void push(Song song) {
        StackNode* newNode = new StackNode;
        newNode->data = song;
        newNode->next = top;
        top = newNode;
        size++;
    }

    bool pop(Song &out) {
        if (top == NULL) {
            return false;
        }
        StackNode* temp = top;
        out = temp->data;
        top = top->next;
        delete temp;
        size--;
        return true;
    }

    string toJson() {
        string result = "[";
        StackNode* temp = top;
        bool first = true;
        while (temp != NULL) {
            if (!first) result += ",";
            result += songToJson(temp->data);
            first = false;
            temp = temp->next;
        }
        result += "]";
        return result;
    }

    void displayHistory() {
        if (top == NULL) {
            cout << "\nHistory is empty.\n";
            return;
        }
        cout << "\n========== HISTORY (latest first) ==========\n";
        StackNode* temp = top;
        int position = 1;
        while (temp != NULL) {
            cout << position << ". " << temp->data.title
                 << " - " << temp->data.artist
                 << " (" << formatDuration(temp->data.durationSeconds) << ")\n";
            temp = temp->next;
            position++;
        }
        cout << "============================================\n";
    }
};

bool askLibrarySong(Song &song) {
    int number;
    cout << "Enter song number from library (1-" << libraryCount << "): ";
    cin >> number;
    if (getSongByNumber(number, song)) {
        return true;
    }
    cout << "\nInvalid song number.\n";
    return false;
}

void showNowPlaying(Song nowPlaying, bool hasNowPlaying) {
    if (hasNowPlaying) {
        cout << "\nNow playing: " << nowPlaying.title
             << " by " << nowPlaying.artist
             << " (" << formatDuration(nowPlaying.durationSeconds) << ")\n";
    } else {
        cout << "\nNo song selected. Add a song to the playlist first.\n";
    }
}


string buildStateJson(Playlist &playlist, PlayNextQueue &playNext, HistoryStack &history, Song nowPlaying, bool hasNowPlaying, string message = "") {
    string libraryJson = "[";
    for (int i = 0; i < libraryCount; i++) {
        if (i > 0) libraryJson += ",";
        libraryJson += "{\"number\":" + to_string(i + 1) +
                       ",\"title\":\"" + library[i].title +
                       "\",\"artist\":\"" + library[i].artist +
                       "\",\"duration\":\"" + formatDuration(library[i].durationSeconds) +
                       "\",\"durationSeconds\":" + to_string(library[i].durationSeconds) +
                       ",\"favourite\":" + (favourites[i] ? "true" : "false") + "}";
    }
    libraryJson += "]";
    string nowJson = hasNowPlaying ? songToJson(nowPlaying) : "null";
    return "{\"nowPlaying\":" + nowJson +
           ",\"library\":" + libraryJson +
           ",\"playlist\":" + playlist.toJson() +
           ",\"queue\":" + playNext.toJson() +
           ",\"history\":" + history.toJson() +
           ",\"shuffle\":" + (shuffleMode ? "true" : "false") +
           ",\"repeatMode\":" + to_string(repeatMode) +
           ",\"libraryCount\":" + to_string(libraryCount) +
           ",\"favouriteCount\":" + to_string(favouriteCount()) +
           ",\"playlistDuration\":\"" + formatDuration(playlist.totalDurationSeconds()) + "\"" +
           ",\"message\":\"" + message + "\"}";
}


string buildSearchJson(string keyword) {
    string key = toLowerCase(keyword);
    string result = "[";
    bool first = true;
    for (int i = 0; i < libraryCount; i++) {
        if (toLowerCase(library[i].title).find(key) != string::npos ||
            toLowerCase(library[i].artist).find(key) != string::npos) {
            if (!first) result += ",";
            result += "{\"number\":" + to_string(i + 1) +
                      ",\"title\":\"" + library[i].title +
                      "\",\"artist\":\"" + library[i].artist +
                      "\",\"duration\":\"" + formatDuration(library[i].durationSeconds) +
                      "\",\"durationSeconds\":" + to_string(library[i].durationSeconds) +
                      ",\"favourite\":" + (favourites[i] ? "true" : "false") + "}";
            first = false;
        }
    }
    result += "]";
    return result;
}

string cleanText(string text) {
    string result = "";
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] != '"' && text[i] != '\\' && text[i] != '|' && text[i] != '<' && text[i] != '>') {
            result += text[i];
        }
    }
    return result;
}

string urlDecode(string text) {
    string result = "";
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] == '+') {
            result += ' ';
        } else if (text[i] == '%' && i + 2 < (int)text.length()) {
            string hex = text.substr(i + 1, 2);
            result += (char)strtol(hex.c_str(), NULL, 16);
            i += 2;
        } else {
            result += text[i];
        }
    }
    return result;
}

string getQueryValue(string query, string key) {
    string search = key + "=";
    int pos = query.find(search);
    if (pos == (int)string::npos) {
        return "";
    }
    int start = pos + search.length();
    int end = query.find('&', start);
    if (end == (int)string::npos) {
        return query.substr(start);
    }
    return query.substr(start, end - start);
}

void sendResponse(SocketType client, string contentType, string body) {
    string response = "HTTP/1.1 200 OK\r\n";
    response += "Content-Type: " + contentType + "\r\n";
    response += "Content-Length: " + to_string(body.length()) + "\r\n";
    response += "Connection: close\r\n\r\n";
    response += body;
    sendData(client, response.c_str(), response.length());
}


void setSocketTimeouts(SocketType client) {
#ifdef _WIN32
    DWORD timeout = 2000;
    setSocketOption(client, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
    setSocketOption(client, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));
#else
    timeval timeout;
    timeout.tv_sec = 2;
    timeout.tv_usec = 0;
    setSocketOption(client, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
    setSocketOption(client, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));
#endif
}

void runWebServer(Playlist &playlist, PlayNextQueue &playNext, HistoryStack &history, Song &nowPlaying, bool &hasNowPlaying) {
#ifdef _WIN32
    WSADATA wsaData;
    if (!loadWinsock() || dynWSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cout << "\nCould not start network.\n";
        return;
    }
#endif
    SocketType serverSocket = openSocket();
    if (serverSocket == INVALID_SOCKET) {
        cout << "\nCould not create server socket.\n";
        return;
    }
    int option = 1;
    setSocketOption(serverSocket, SO_REUSEADDR, (const char*)&option, sizeof(option));

    sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = 0x0100007f;
    address.sin_port = (unsigned short)(((8080 & 0xff) << 8) | (8080 >> 8));

    if (bindSocket(serverSocket, address) != 0) {
        cout << "\nCould not bind to port 8080. Is the server already running?\n";
        closeSocket(serverSocket);
        return;
    }
    listenSocket(serverSocket);

    cout << "\nWeb server started. Open this in your browser:\n";
    cout << "http://127.0.0.1:8080\n";
    cout << "Press Ctrl + C to stop the server.\n";

    string page = R"PAGE(<!DOCTYPE html>
<html>
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Music Playlist Manager</title>
<style>
* { box-sizing: border-box; }
body { font-family: 'Segoe UI', Arial, sans-serif; margin: 0; min-height: 100vh; color: #f4f4fb;
  background: radial-gradient(1000px 500px at 15% -10%, #4c1d95 0%, transparent 60%),
              radial-gradient(900px 500px at 90% 0%, #0e7490 0%, transparent 55%),
              linear-gradient(160deg, #0b0b18, #141428 60%, #0b0b18); padding: 28px; }
.wrap { max-width: 1180px; margin: 0 auto; }
header { display: flex; justify-content: space-between; align-items: end; flex-wrap: wrap; gap: 12px; }
h1 { margin: 0; font-size: 38px; letter-spacing: .5px; }
h1 span { background: linear-gradient(90deg, #a78bfa, #22d3ee); -webkit-background-clip: text; background-clip: text; color: transparent; }
.sub { color: #b9b9d6; margin-top: 6px; }
.badge { background: rgba(255,255,255,.08); border: 1px solid rgba(255,255,255,.16); padding: 8px 14px; border-radius: 999px; color: #d9d9f2; font-size: 13px; }
.hero { margin-top: 22px; background: linear-gradient(120deg, rgba(124,58,237,.35), rgba(8,145,178,.28));
  border: 1px solid rgba(255,255,255,.16); border-radius: 20px; padding: 24px; backdrop-filter: blur(8px);
  box-shadow: 0 20px 50px rgba(0,0,0,.35); }
.now-label { text-transform: uppercase; letter-spacing: 2px; font-size: 12px; color: #c4b5fd; }
#nowPlaying { font-size: 30px; font-weight: 700; margin: 8px 0 4px; }
#nowArtist { color: #cfcfe8; margin-bottom: 18px; }
.eq { display: inline-flex; gap: 4px; align-items: end; height: 26px; margin-left: 14px; vertical-align: middle; }
.eq i { width: 5px; background: linear-gradient(#22d3ee, #a78bfa); border-radius: 3px; animation: bounce 1s ease-in-out infinite; }
.eq i:nth-child(1) { height: 40%; } .eq i:nth-child(2) { height: 90%; animation-delay: .15s; }
.eq i:nth-child(3) { height: 60%; animation-delay: .3s; } .eq i:nth-child(4) { height: 100%; animation-delay: .45s; }
.eq i:nth-child(5) { height: 50%; animation-delay: .6s; }
@keyframes bounce { 0%,100% { transform: scaleY(.5); } 50% { transform: scaleY(1); } }
.controls { display: flex; flex-wrap: wrap; gap: 10px; }
button { border: none; cursor: pointer; border-radius: 999px; padding: 10px 18px; font-size: 15px; font-weight: 600;
  color: white; background: linear-gradient(120deg, #7c3aed, #2563eb); transition: transform .12s, filter .12s; }
button:hover { transform: translateY(-2px); filter: brightness(1.15); }
button.ghost { background: rgba(255,255,255,.10); border: 1px solid rgba(255,255,255,.22); }
button.small { padding: 7px 13px; font-size: 13px; }
button.danger { background: rgba(220,38,38,.18); border: 1px solid rgba(248,113,113,.5); color: #fca5a5; }
.stats { display: flex; gap: 12px; flex-wrap: wrap; margin-top: 18px; }
.stat { background: rgba(255,255,255,.07); border: 1px solid rgba(255,255,255,.13); border-radius: 14px; padding: 12px 18px; }
.stat b { font-size: 22px; display: block; }
.stat span { color: #b9b9d6; font-size: 12px; text-transform: uppercase; letter-spacing: 1px; }
.columns { display: grid; grid-template-columns: 1.15fr 1fr; gap: 20px; margin-top: 20px; }
@media (max-width: 850px) { .columns { grid-template-columns: 1fr; } }
.box { background: rgba(255,255,255,.055); border: 1px solid rgba(255,255,255,.12); border-radius: 20px; padding: 20px;
  backdrop-filter: blur(8px); box-shadow: 0 16px 40px rgba(0,0,0,.28); }
.box h2 { margin: 4px 0 6px; font-size: 21px; }
.box h2 small { color: #a5b4fc; font-size: 13px; font-weight: 600; }
.search { width: 100%; padding: 12px 16px; border-radius: 999px; border: 1px solid rgba(255,255,255,.2);
  background: rgba(0,0,0,.28); color: white; font-size: 15px; outline: none; margin: 10px 0 6px; }
.search:focus { border-color: #a78bfa; }
.song { display: flex; align-items: center; gap: 12px; padding: 10px 8px; border-bottom: 1px solid rgba(255,255,255,.08); border-radius: 12px; }
.song:hover { background: rgba(255,255,255,.05); }
.song.current { background: linear-gradient(90deg, rgba(34,197,94,.20), transparent); }
.tile { width: 44px; height: 44px; flex: 0 0 44px; border-radius: 12px; display: grid; place-items: center;
  font-weight: 800; font-size: 18px; color: white; text-shadow: 0 1px 4px rgba(0,0,0,.4); }
.meta { flex: 1; min-width: 0; }
.meta .title { font-weight: 650; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }
.meta small { color: #aaaad0; }
.playing-tag { color: #4ade80; font-size: 12px; font-weight: 700; text-transform: uppercase; letter-spacing: 1px; }
.empty { color: #9a9ac4; padding: 10px 4px; }
.section { margin-top: 22px; }
#toast { position: fixed; left: 50%; bottom: 26px; transform: translateX(-50%) translateY(80px); opacity: 0;
  background: #1e1e38; border: 1px solid rgba(167,139,250,.6); color: white; padding: 13px 22px; border-radius: 999px;
  transition: all .3s; box-shadow: 0 14px 36px rgba(0,0,0,.45); font-weight: 600; }
#toast.show { transform: translateX(-50%) translateY(0); opacity: 1; }
button.active { background: linear-gradient(120deg,#db2777,#f59e0b); box-shadow: 0 0 0 2px rgba(255,255,255,.35), 0 10px 24px rgba(219,39,119,.35); }
button.heart { background: rgba(255,255,255,.08); border: 1px solid rgba(255,255,255,.2); padding: 7px 11px; }
button.heart.on { background: rgba(219,39,119,.28); border-color: #f472b6; }
.form { display: grid; grid-template-columns: 1fr 1fr 110px auto; gap: 10px; margin-top: 12px; }
@media (max-width: 850px) { .form { grid-template-columns: 1fr; } }
.form input { padding: 12px 14px; border-radius: 14px; border: 1px solid rgba(255,255,255,.2); background: rgba(0,0,0,.28); color: white; outline: none; }
.chips { display: flex; flex-wrap: wrap; gap: 8px; margin: 10px 0; }
.dsa-grid { display: grid; grid-template-columns: repeat(auto-fit,minmax(190px,1fr)); gap: 12px; margin-top: 20px; }
.dsa-card { background: linear-gradient(145deg, rgba(124,58,237,.24), rgba(8,145,178,.16)); border: 1px solid rgba(255,255,255,.14); border-radius: 18px; padding: 16px; }
.dsa-card b { display: block; margin-bottom: 6px; }
.dsa-card span { color: #c9c9e8; font-size: 13px; line-height: 1.45; }
.hero { position: relative; overflow: hidden; }
.hero:after { content: ""; position: absolute; width: 420px; height: 420px; right: -150px; top: -220px; border-radius: 50%; background: radial-gradient(circle, rgba(34,211,238,.35), transparent 65%); pointer-events: none; }
footer { text-align: center; color: #8b8bb5; margin: 26px 0 4px; font-size: 13px; }
</style>
</head>
<body>
<div class="wrap">
<header>
  <div>
    <h1>Music <span>Playlist</span> Manager</h1>
    <div class="sub">Data Structures &amp; Algorithms Project &middot; C++ brain, web face</div>
  </div>
  <div class="badge">Array &middot; Doubly Linked List &middot; Queue &middot; Stack &middot; Favourites &middot; Shuffle</div>
</header>

<div class="hero">
  <div class="now-label">Now Playing <span class="eq"><i></i><i></i><i></i><i></i><i></i></span></div>
  <div id="nowPlaying">No song selected</div>
  <div id="nowArtist">Add a song from the library to start</div>
  <div class="controls">
    <button onclick="playPlaylist()">&#9654; Play Playlist</button>
    <button onclick="action('previous','Previous song')">&#9198; Previous</button>
    <button onclick="action('next','Next song')">&#9197; Next</button>
    <button onclick="action('back','Back to last played')">&#8617; Back</button>
    <button id="shuffleBtn" class="ghost" onclick="toggleMode('shuffle')">&#128256; Shuffle</button>
    <button id="repeatBtn" class="ghost" onclick="toggleMode('repeat')">&#128257; Repeat</button>
    <button class="ghost" onclick="sortLibrary('title')">Sort Title</button>
    <button class="ghost" onclick="sortLibrary('artist')">Sort Artist</button>
    <button class="ghost" onclick="sortLibrary('duration')">Sort Duration</button>
    <button class="ghost" onclick="action('save','Playlist saved to file')">Save</button>
    <button class="ghost" onclick="action('load','Playlist loaded from file')">Load</button>
    <button class="ghost" onclick="exportPlaylist()">Export Playlist</button>
  </div>
  <audio id="player" controls style="width:100%; margin-top:16px;"></audio>
  <div class="stats">
    <div class="stat"><b id="statPlaylist">0</b><span>Playlist songs</span></div>
    <div class="stat"><b id="statQueue">0</b><span>In Play Next queue</span></div>
    <div class="stat"><b id="statHistory">0</b><span>In history stack</span></div>
    <div class="stat"><b id="statFavourites">0</b><span>Favourites</span></div>
    <div class="stat"><b id="statLibrary">42</b><span>Library songs</span></div>
    <div class="stat"><b id="statDuration">0:00</b><span>Playlist duration</span></div>
  </div>
</div>

<div class="columns">
  <div class="box">
    <h2>Song Library <small>ARRAY &middot; O(1) access</small></h2>
    <input class="search" id="searchBox" placeholder="Search title or artist... (linear search in C++)" oninput="searchSongs(this.value)">
    <div class="chips">
      <button class="small ghost" onclick="filterSongs('')">All</button>
      <button class="small ghost" onclick="filterSongs('Arijit Singh')">Arijit Singh</button>
      <button class="small ghost" onclick="filterSongs('Atif Aslam')">Atif Aslam</button>
      <button class="small ghost" onclick="filterSongs('Neha Kakkar')">Neha Kakkar</button>
      <button class="small ghost" onclick="showFavourites()">&#10084; Favourites</button>
    </div>
    <div id="library"></div>
    <div class="section">
      <h2>Add Your Own Song <small>ARRAY INSERTION</small></h2>
      <div class="form">
        <input id="customTitle" placeholder="Song title">
        <input id="customArtist" placeholder="Artist name">
        <input id="customDuration" type="number" min="30" max="900" value="210" title="Duration in seconds">
        <button onclick="addCustomSong()">Add Song</button>
      </div>
    </div>
  </div>
  <div class="box">
    <h2>Playlist <small>DOUBLY LINKED LIST</small></h2>
    <div id="playlist"></div>
    <div class="section">
      <h2>Play Next <small>QUEUE &middot; FIFO</small></h2>
      <div id="queue"></div>
    </div>
    <div class="section">
      <h2>History <small>STACK &middot; LIFO</small></h2>
      <div id="history"></div>
    </div>
  </div>
</div>
<div class="dsa-grid">
  <div class="dsa-card"><b>Array Library</b><span>O(1) access by number. Capacity 100, current songs grow when you add your own.</span></div>
  <div class="dsa-card"><b>Doubly Linked List</b><span>Next and Previous move through prev/next pointers. Shuffle picks a random node.</span></div>
  <div class="dsa-card"><b>Queue + Stack</b><span>Play Next is FIFO. History is LIFO, so Back returns the latest song first.</span></div>
  <div class="dsa-card"><b>Search + Sort</b><span>Linear search O(n). Bubble sort O(n²) by title, artist, or duration.</span></div>
</div>
<footer>Built with C++ &middot; University of Swabi &middot; Software Engineering</footer>
</div>
<div id="toast"></div>
<script>
const colors = [
  'linear-gradient(135deg,#7c3aed,#db2777)', 'linear-gradient(135deg,#0891b2,#2563eb)',
  'linear-gradient(135deg,#ea580c,#dc2626)', 'linear-gradient(135deg,#059669,#0891b2)',
  'linear-gradient(135deg,#9333ea,#4f46e5)', 'linear-gradient(135deg,#ca8a04,#ea580c)'
];
function tile(title) {
  let sum = 0;
  for (const ch of title) sum += ch.charCodeAt(0);
  return `<div class="tile" style="background:${colors[sum % colors.length]}">${title.charAt(0)}</div>`;
}
function toast(msg) {
  const el = document.getElementById('toast');
  el.textContent = msg;
  el.classList.add('show');
  setTimeout(() => el.classList.remove('show'), 2200);
}
function renderLibrary(songs) {
  document.getElementById('library').innerHTML = songs.length ? songs.map(s =>
    `<div class="song">${tile(s.title)}
      <div class="meta"><div class="title">${s.number}. ${s.title}</div><small>${s.artist} &middot; ${s.duration}</small></div>
      <button class="small heart ${s.favourite ? 'on' : ''}" title="Favourite" onclick="toggleFavourite(${s.number})">${s.favourite ? '&#10084;' : '&#9825;'}</button>
      <button class="small" onclick="playPreview('${s.title}','${s.artist}')">&#9654; Play</button>
      <button class="small" onclick="addSong(${s.number},'end','${s.title}')">Add</button>
      <button class="small ghost" onclick="addSong(${s.number},'queue','${s.title}')">Play Next</button>
    </div>`).join('') : '<div class="empty">No song matches your search.</div>';
}
let latestState = null;
async function loadState() {
  const res = await fetch('/api/state');
  const data = await res.json();
  latestState = data;
  document.getElementById('nowPlaying').textContent = data.nowPlaying ? data.nowPlaying.title : 'No song selected';
  document.getElementById('nowArtist').textContent = data.nowPlaying
    ? data.nowPlaying.artist + ' · ' + data.nowPlaying.duration
    : 'Add a song from the library to start';
  document.getElementById('statPlaylist').textContent = data.playlist.length;
  document.getElementById('statQueue').textContent = data.queue.length;
  document.getElementById('statHistory').textContent = data.history.length;
  document.getElementById('statFavourites').textContent = data.favouriteCount;
  document.getElementById('statLibrary').textContent = data.libraryCount;
  document.getElementById('statDuration').textContent = data.playlistDuration;
  const shuffleBtn = document.getElementById('shuffleBtn');
  shuffleBtn.classList.toggle('active', data.shuffle);
  shuffleBtn.innerHTML = data.shuffle ? '&#128256; Shuffle ON' : '&#128256; Shuffle';
  const repeatBtn = document.getElementById('repeatBtn');
  repeatBtn.classList.toggle('active', data.repeatMode !== 0);
  repeatBtn.innerHTML = data.repeatMode === 1 ? '&#128257; Repeat ALL' : (data.repeatMode === 2 ? '&#128258; Repeat ONE' : '&#128257; Repeat');
  if (!document.getElementById('searchBox').value) renderLibrary(data.library);
  document.getElementById('playlist').innerHTML = data.playlist.length ? data.playlist.map(s =>
    `<div class="song ${s.current ? 'current' : ''}">${tile(s.title)}
      <div class="meta"><div class="title">${s.position}. ${s.title} ${s.current ? '<span class="playing-tag">Playing</span>' : ''}</div>
      <small>${s.artist} &middot; ${s.duration}</small></div>
      <button class="small danger" onclick="deleteSong(${s.position})">Delete</button>
    </div>`).join('') : '<div class="empty">Playlist is empty. Add songs from the library.</div>';
  document.getElementById('queue').innerHTML = data.queue.length ? data.queue.map((s, i) =>
    `<div class="song">${tile(s.title)}<div class="meta"><div class="title">${i + 1}. ${s.title}</div><small>${s.artist}</small></div></div>`).join('')
    : '<div class="empty">Queue is empty. First added plays first.</div>';
  document.getElementById('history').innerHTML = data.history.length ? data.history.map((s, i) =>
    `<div class="song">${tile(s.title)}<div class="meta"><div class="title">${i + 1}. ${s.title}</div><small>${s.artist}</small></div></div>`).join('')
    : '<div class="empty">History is empty. Last played returns first.</div>';
  return data;
}

let currentPreviewTitle = '';
async function playPreview(title, artist) {
  const player = document.getElementById('player');
  if (currentPreviewTitle === title && !player.paused) {
    player.pause();
    toast('Paused: ' + title);
    return;
  }
  toast('Loading preview: ' + title);
  try {
    const term = encodeURIComponent(title + ' ' + artist);
    const res = await fetch('https://itunes.apple.com/search?term=' + term + '&media=music&limit=5');
    const data = await res.json();
    const track = data.results.find(r => r.previewUrl);
    if (!track) {
      toast('No preview found for ' + title);
      return;
    }
    player.src = track.previewUrl;
    currentPreviewTitle = title;
    await player.play();
    document.getElementById('nowPlaying').textContent = title;
    document.getElementById('nowArtist').textContent = artist + ' · 30 second preview';
    toast('Playing preview: ' + title);
  } catch (e) {
    toast('Could not load preview. Check internet connection.');
  }
}
async function searchSongs(keyword) {
  if (!keyword.trim()) { loadState(); return; }
  const res = await fetch('/api/search?q=' + encodeURIComponent(keyword));
  renderLibrary(await res.json());
}
async function addSong(number, where, title) {
  const res = await fetch(`/api/add?number=${number}&where=${where}`, {method: 'POST', body: ''});
  const data = await res.json();
  toast(data.message || (where === 'queue' ? title + ' added to Play Next queue' : title + ' added to playlist'));
  loadState();
}
async function toggleFavourite(number) {
  const res = await fetch('/api/favourite?number=' + number, {method: 'POST', body: ''});
  const data = await res.json();
  toast(data.message || 'Favourite updated');
  await loadState();
  if (document.getElementById('searchBox').value) searchSongs(document.getElementById('searchBox').value);
}
async function addCustomSong() {
  const title = document.getElementById('customTitle').value.trim();
  const artist = document.getElementById('customArtist').value.trim();
  const duration = document.getElementById('customDuration').value || 210;
  if (!title || !artist) { toast('Enter song title and artist first'); return; }
  const url = '/api/add-custom?title=' + encodeURIComponent(title) + '&artist=' + encodeURIComponent(artist) + '&duration=' + encodeURIComponent(duration);
  const res = await fetch(url, {method: 'POST', body: ''});
  const data = await res.json();
  toast(data.message || 'Song added');
  document.getElementById('customTitle').value = '';
  document.getElementById('customArtist').value = '';
  document.getElementById('searchBox').value = '';
  loadState();
}
async function toggleMode(name) {
  const res = await fetch('/api/' + name, {method: 'POST', body: ''});
  const data = await res.json();
  toast(data.message || 'Mode changed');
  loadState();
}
async function sortLibrary(by) {
  await fetch('/api/sort?by=' + by, {method: 'POST', body: ''});
  toast('Library sorted by ' + by);
  document.getElementById('searchBox').value = '';
  loadState();
}
function filterSongs(keyword) {
  document.getElementById('searchBox').value = keyword;
  if (!keyword) { loadState(); return; }
  searchSongs(keyword);
}
function showFavourites() {
  if (!latestState) return;
  document.getElementById('searchBox').value = '';
  renderLibrary(latestState.library.filter(s => s.favourite));
  toast(latestState.favouriteCount + ' favourite song(s)');
}
function exportPlaylist() {
  if (!latestState || !latestState.playlist.length) { toast('Playlist is empty'); return; }
  const text = latestState.playlist.map(s => s.position + '. ' + s.title + ' - ' + s.artist + ' (' + s.duration + ')').join('\n');
  const blob = new Blob([text], {type: 'text/plain'});
  const link = document.createElement('a');
  link.href = URL.createObjectURL(blob);
  link.download = 'my-playlist.txt';
  link.click();
  URL.revokeObjectURL(link.href);
  toast('Playlist exported');
}
document.addEventListener('keydown', function(event) {
  if (event.target.tagName === 'INPUT') return;
  if (event.code === 'Space') {
    event.preventDefault();
    const player = document.getElementById('player');
    if (player.src) { player.paused ? player.play() : player.pause(); }
  } else if (event.key === 'ArrowRight') {
    action('next','Next song');
  } else if (event.key === 'ArrowLeft') {
    action('previous','Previous song');
  }
});
async function deleteSong(position) {
  await fetch(`/api/delete?position=${position}`, {method: 'POST', body: ''});
  toast('Song deleted from playlist');
  loadState();
}
async function action(name, msg) {
  await fetch('/api/' + name, {method: 'POST', body: ''});
  toast(msg);
  const data = await loadState();
  if ((name === 'next' || name === 'back' || name === 'previous') && data && data.nowPlaying) {
    playPreview(data.nowPlaying.title, data.nowPlaying.artist);
  }
}
function playPlaylist() {
  if (!latestState || !latestState.nowPlaying) {
    toast('Add songs to playlist first');
    return;
  }
  playPreview(latestState.nowPlaying.title, latestState.nowPlaying.artist);
  toast('Playlist playing. Next songs will start automatically.');
}
document.getElementById('player').addEventListener('ended', function() {
  if (latestState && latestState.nowPlaying && currentPreviewTitle === latestState.nowPlaying.title) {
    toast('Song finished. Playing next automatically...');
    action('next', 'Next song playing automatically');
  }
});
loadState();
</script>
</body>
</html>)PAGE";

    while (true) {
        SocketType client = acceptSocket(serverSocket);
        if (client == INVALID_SOCKET) {
            continue;
        }
        setSocketTimeouts(client);
        char buffer[8192];
        int received = receiveData(client, buffer, sizeof(buffer) - 1);
        if (received <= 0) {
            closeSocket(client);
            continue;
        }
        buffer[received] = '\0';
        string request(buffer);
        stringstream requestStream(request);
        string method;
        string target;
        requestStream >> method >> target;

        string path = target;
        string query = "";
        int questionPos = target.find('?');
        if (questionPos != (int)string::npos) {
            path = target.substr(0, questionPos);
            query = target.substr(questionPos + 1);
        }

        if (path == "/favicon.ico") {
            string response = "HTTP/1.1 204 No Content\r\nContent-Length: 0\r\nConnection: close\r\n\r\n";
            sendData(client, response.c_str(), response.length());
        } else if (path == "/") {
            sendResponse(client, "text/html", page);
        } else if (path == "/api/add") {
            int number = stoi(getQueryValue(query, "number"));
            string where = getQueryValue(query, "where");
            Song song;
            string message = "";
            if (getSongByNumber(number, song)) {
                if (where == "queue" && playNext.containsSong(song.title, song.artist)) {
                    message = "Already in Play Next queue";
                } else if (where != "queue" && playlist.containsSong(song.title, song.artist)) {
                    message = "Already in playlist - duplicate not added";
                } else if (where == "queue") {
                    playNext.enqueue(song);
                } else if (where == "start") {
                    playlist.addToStart(song);
                    if (!hasNowPlaying) {
                        nowPlaying = song;
                        hasNowPlaying = true;
                    }
                } else {
                    playlist.addToEnd(song);
                    if (!hasNowPlaying) {
                        nowPlaying = song;
                        hasNowPlaying = true;
                    }
                }
            }
            sendResponse(client, "application/json", buildStateJson(playlist, playNext, history, nowPlaying, hasNowPlaying, message));
        } else if (path == "/api/delete") {
            int position = stoi(getQueryValue(query, "position"));
            if (playlist.deleteAtPosition(position)) {
                if (playlist.isEmpty()) {
                    hasNowPlaying = false;
                } else if (!playlist.setCurrentByTitle(nowPlaying.title)) {
                    playlist.getCurrentSong(nowPlaying);
                }
            }
            sendResponse(client, "application/json", buildStateJson(playlist, playNext, history, nowPlaying, hasNowPlaying));
        } else if (path == "/api/next") {
            if (hasNowPlaying) {
                Song next;
                if (repeatMode == 2) {
                    history.push(nowPlaying);
                } else if (playNext.dequeue(next)) {
                    history.push(nowPlaying);
                    nowPlaying = next;
                    playlist.setCurrentByTitle(nowPlaying.title);
                } else if (shuffleMode && playlist.shuffleNext()) {
                    history.push(nowPlaying);
                    playlist.getCurrentSong(nowPlaying);
                } else if (playlist.nextSong()) {
                    history.push(nowPlaying);
                    playlist.getCurrentSong(nowPlaying);
                } else if (repeatMode == 1 && playlist.goToFirst()) {
                    history.push(nowPlaying);
                    playlist.getCurrentSong(nowPlaying);
                }
            }
            sendResponse(client, "application/json", buildStateJson(playlist, playNext, history, nowPlaying, hasNowPlaying));
        } else if (path == "/api/previous") {
            if (hasNowPlaying) {
                if (playlist.previousSong()) {
                    history.push(nowPlaying);
                    playlist.getCurrentSong(nowPlaying);
                } else if (repeatMode == 1 && playlist.goToLast()) {
                    history.push(nowPlaying);
                    playlist.getCurrentSong(nowPlaying);
                }
            }
            sendResponse(client, "application/json", buildStateJson(playlist, playNext, history, nowPlaying, hasNowPlaying));
        } else if (path == "/api/back") {
            Song last;
            if (history.pop(last)) {
                nowPlaying = last;
                hasNowPlaying = true;
                playlist.setCurrentByTitle(nowPlaying.title);
            }
            sendResponse(client, "application/json", buildStateJson(playlist, playNext, history, nowPlaying, hasNowPlaying));
        } else if (path == "/api/sort") {
            string by = getQueryValue(query, "by");
            sortLibrary(by.length() ? by : "title");
            sendResponse(client, "application/json", buildStateJson(playlist, playNext, history, nowPlaying, hasNowPlaying));
        } else if (path == "/api/favourite") {
            int number = stoi(getQueryValue(query, "number"));
            string message = "";
            if (number >= 1 && number <= libraryCount) {
                favourites[number - 1] = !favourites[number - 1];
                message = favourites[number - 1] ? "Added to favourites" : "Removed from favourites";
            }
            sendResponse(client, "application/json", buildStateJson(playlist, playNext, history, nowPlaying, hasNowPlaying, message));
        } else if (path == "/api/add-custom") {
            Song song;
            song.title = cleanText(urlDecode(getQueryValue(query, "title")));
            song.artist = cleanText(urlDecode(getQueryValue(query, "artist")));
            string durationText = getQueryValue(query, "duration");
            song.durationSeconds = durationText.length() ? stoi(durationText) : 180;
            string message = addSongToLibrary(song) ? "Your song was added to the library" : "Song already exists or library is full";
            sendResponse(client, "application/json", buildStateJson(playlist, playNext, history, nowPlaying, hasNowPlaying, message));
        } else if (path == "/api/shuffle") {
            shuffleMode = !shuffleMode;
            string message = shuffleMode ? "Shuffle ON" : "Shuffle OFF";
            sendResponse(client, "application/json", buildStateJson(playlist, playNext, history, nowPlaying, hasNowPlaying, message));
        } else if (path == "/api/repeat") {
            repeatMode = (repeatMode + 1) % 3;
            string message = repeatMode == 0 ? "Repeat OFF" : (repeatMode == 1 ? "Repeat ALL" : "Repeat ONE");
            sendResponse(client, "application/json", buildStateJson(playlist, playNext, history, nowPlaying, hasNowPlaying, message));
        } else if (path == "/api/save") {
            playlist.saveToFile("playlist.txt");
            sendResponse(client, "application/json", buildStateJson(playlist, playNext, history, nowPlaying, hasNowPlaying));
        } else if (path == "/api/load") {
            if (playlist.loadFromFile("playlist.txt")) {
                if (playlist.getCurrentSong(nowPlaying)) {
                    hasNowPlaying = true;
                } else {
                    hasNowPlaying = false;
                }
            }
            sendResponse(client, "application/json", buildStateJson(playlist, playNext, history, nowPlaying, hasNowPlaying));
        } else if (path == "/api/search") {
            string keyword = urlDecode(getQueryValue(query, "q"));
            sendResponse(client, "application/json", buildSearchJson(keyword));
        } else if (path == "/api/state") {
            sendResponse(client, "application/json", buildStateJson(playlist, playNext, history, nowPlaying, hasNowPlaying));
        } else {
            sendResponse(client, "text/plain", "Not found");
        }
        closeSocket(client);
    }
}

int main() {
    Playlist playlist;
    PlayNextQueue playNext;
    HistoryStack history;
    Song nowPlaying;
    bool hasNowPlaying = false;
    int choice = -1;

    srand(time(NULL));
    cout << "Welcome to Music Playlist Manager!\n";

    while (choice != 0) {
        cout << "\n----- MENU -----\n";
        cout << "1. Show song library\n";
        cout << "2. Add song to end of playlist\n";
        cout << "3. Add song to start of playlist\n";
        cout << "4. Add song after a position\n";
        cout << "5. Show playlist\n";
        cout << "6. Delete song from playlist\n";
        cout << "7. Next song\n";
        cout << "8. Previous song\n";
        cout << "9. Add song to Play Next queue\n";
        cout << "10. Show Play Next queue\n";
        cout << "11. Back to last played song\n";
        cout << "12. Show history\n";
        cout << "13. Show current song\n";
        cout << "14. Search song by title\n";
        cout << "15. Sort library by title\n";
        cout << "16. Save playlist to file\n";
        cout << "17. Load playlist from file\n";
        cout << "18. Start web server\n";
        cout << "19. Add/remove favourite\n";
        cout << "20. Show favourites\n";
        cout << "21. Add your own song\n";
        cout << "22. Toggle shuffle\n";
        cout << "23. Cycle repeat mode\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            displayLibrary();
        } else if (choice == 2) {
            Song song;
            if (askLibrarySong(song)) {
                playlist.addToEnd(song);
                if (!hasNowPlaying) {
                    nowPlaying = song;
                    hasNowPlaying = true;
                }
                cout << "\nAdded to end: " << song.title << "\n";
            }
        } else if (choice == 3) {
            Song song;
            if (askLibrarySong(song)) {
                playlist.addToStart(song);
                if (!hasNowPlaying) {
                    nowPlaying = song;
                    hasNowPlaying = true;
                }
                cout << "\nAdded to start: " << song.title << "\n";
            }
        } else if (choice == 4) {
            if (playlist.isEmpty()) {
                cout << "\nPlaylist is empty. Add a song first.\n";
            } else {
                int position;
                cout << "Enter position to add after (1-" << playlist.getSize() << "): ";
                cin >> position;
                Song song;
                if (askLibrarySong(song)) {
                    if (playlist.addAfterPosition(position, song)) {
                        cout << "\nAdded after position " << position << ": " << song.title << "\n";
                    } else {
                        cout << "\nInvalid position.\n";
                    }
                }
            }
        } else if (choice == 5) {
            playlist.displayPlaylist();
        } else if (choice == 6) {
            if (playlist.isEmpty()) {
                cout << "\nPlaylist is empty.\n";
            } else {
                int position;
                playlist.displayPlaylist();
                cout << "Enter position to delete (1-" << playlist.getSize() << "): ";
                cin >> position;
                if (playlist.deleteAtPosition(position)) {
                    cout << "\nSong deleted.\n";
                    if (playlist.isEmpty()) {
                        hasNowPlaying = false;
                    } else if (!playlist.setCurrentByTitle(nowPlaying.title)) {
                        playlist.getCurrentSong(nowPlaying);
                    }
                } else {
                    cout << "\nInvalid position.\n";
                }
            }
        } else if (choice == 7) {
            if (!hasNowPlaying) {
                cout << "\nNo song playing. Add a song first.\n";
            } else {
                Song next;
                if (repeatMode == 2) {
                    history.push(nowPlaying);
                    cout << "\nRepeat ONE: playing same song again.\n";
                    showNowPlaying(nowPlaying, hasNowPlaying);
                } else if (playNext.dequeue(next)) {
                    history.push(nowPlaying);
                    nowPlaying = next;
                    playlist.setCurrentByTitle(nowPlaying.title);
                    cout << "\nPlaying from Play Next queue.\n";
                    showNowPlaying(nowPlaying, hasNowPlaying);
                } else if (shuffleMode && playlist.shuffleNext()) {
                    history.push(nowPlaying);
                    playlist.getCurrentSong(nowPlaying);
                    cout << "\nShuffle picked a random playlist song.\n";
                    showNowPlaying(nowPlaying, hasNowPlaying);
                } else if (playlist.nextSong()) {
                    history.push(nowPlaying);
                    playlist.getCurrentSong(nowPlaying);
                    showNowPlaying(nowPlaying, hasNowPlaying);
                } else if (repeatMode == 1 && playlist.goToFirst()) {
                    history.push(nowPlaying);
                    playlist.getCurrentSong(nowPlaying);
                    cout << "\nRepeat ALL: back to first song.\n";
                    showNowPlaying(nowPlaying, hasNowPlaying);
                } else {
                    cout << "\nNo next song.\n";
                }
            }
        } else if (choice == 8) {
            if (!hasNowPlaying) {
                cout << "\nNo song playing. Add a song first.\n";
            } else if (playlist.previousSong()) {
                history.push(nowPlaying);
                playlist.getCurrentSong(nowPlaying);
                showNowPlaying(nowPlaying, hasNowPlaying);
            } else {
                cout << "\nNo previous song.\n";
            }
        } else if (choice == 9) {
            Song song;
            if (askLibrarySong(song)) {
                playNext.enqueue(song);
                cout << "\nAdded to Play Next queue: " << song.title << "\n";
            }
        } else if (choice == 10) {
            playNext.displayQueue();
        } else if (choice == 11) {
            Song last;
            if (history.pop(last)) {
                nowPlaying = last;
                hasNowPlaying = true;
                playlist.setCurrentByTitle(nowPlaying.title);
                cout << "\nWent back to last played song.\n";
                showNowPlaying(nowPlaying, hasNowPlaying);
            } else {
                cout << "\nHistory is empty. Nothing to go back to.\n";
            }
        } else if (choice == 12) {
            history.displayHistory();
        } else if (choice == 13) {
            showNowPlaying(nowPlaying, hasNowPlaying);
        } else if (choice == 14) {
            string keyword;
            cout << "Enter title to search: ";
            cin.ignore();
            getline(cin, keyword);
            searchLibraryByTitle(keyword);
        } else if (choice == 15) {
            sortLibraryByTitle();
            cout << "\nLibrary sorted by title (A to Z).\n";
            displayLibrary();
        } else if (choice == 16) {
            if (playlist.isEmpty()) {
                cout << "\nPlaylist is empty. Nothing to save.\n";
            } else if (playlist.saveToFile("playlist.txt")) {
                cout << "\nPlaylist saved to playlist.txt\n";
            } else {
                cout << "\nCould not save playlist.\n";
            }
        } else if (choice == 17) {
            if (playlist.loadFromFile("playlist.txt")) {
                if (playlist.getCurrentSong(nowPlaying)) {
                    hasNowPlaying = true;
                } else {
                    hasNowPlaying = false;
                }
                cout << "\nPlaylist loaded from playlist.txt\n";
                playlist.displayPlaylist();
            } else {
                cout << "\nNo saved playlist found. Save a playlist first.\n";
            }
        } else if (choice == 19) {
            int number;
            cout << "Enter song number (1-" << libraryCount << "): ";
            cin >> number;
            if (number >= 1 && number <= libraryCount) {
                favourites[number - 1] = !favourites[number - 1];
                cout << (favourites[number - 1] ? "\nAdded to favourites: " : "\nRemoved from favourites: ") << library[number - 1].title << "\n";
            } else {
                cout << "\nInvalid song number.\n";
            }
        } else if (choice == 20) {
            bool found = false;
            cout << "\n========== FAVOURITES ==========\n";
            for (int i = 0; i < libraryCount; i++) {
                if (favourites[i]) {
                    cout << i + 1 << ". " << library[i].title << " - " << library[i].artist << "\n";
                    found = true;
                }
            }
            if (!found) cout << "No favourites yet.\n";
            cout << "================================\n";
        } else if (choice == 21) {
            Song song;
            cin.ignore();
            cout << "Enter song title: ";
            getline(cin, song.title);
            cout << "Enter artist name: ";
            getline(cin, song.artist);
            cout << "Enter duration in seconds: ";
            cin >> song.durationSeconds;
            if (addSongToLibrary(song)) {
                cout << "\nYour song was added. Library now has " << libraryCount << " songs.\n";
            } else {
                cout << "\nSong already exists or library is full.\n";
            }
        } else if (choice == 22) {
            shuffleMode = !shuffleMode;
            cout << (shuffleMode ? "\nShuffle ON\n" : "\nShuffle OFF\n");
        } else if (choice == 23) {
            repeatMode = (repeatMode + 1) % 3;
            cout << "\nRepeat mode: " << (repeatMode == 0 ? "OFF" : (repeatMode == 1 ? "ALL" : "ONE")) << "\n";
        } else if (choice == 18) {
            runWebServer(playlist, playNext, history, nowPlaying, hasNowPlaying);
            choice = 0;
        } else if (choice != 0) {
            cout << "\nInvalid choice. Try again.\n";
        }
    }

    cout << "\nGoodbye!\n";
    return 0;
}
