// CSC 134
// M6HW1 - Project Prototype - Gold
// josea
// 12/2/26

#include <iostream>
#include <string>
using namespace std;

enum Direction {
    NORTH,
    EAST,
    SOUTH,  
    WEST,
    NUM_DIRECTIONS 
};

const string DIRECTION_NAMES[NUM_DIRECTIONS] = {
    "north", "east", "south", "west"
};
enum Room {
    HOTEL_LOBBY,
    FRONT_DESK,
    GUEST_ROOM,
    RESTAURANT,
    BASEMENT,
    NUM_ROOMS 
};
int main() {
    string roomNames[NUM_ROOMS] = {
        "Hotel Lobby", 
        "Front Desk",
        "Guest Room",
        "Restaurant",
        "Basement",
    };
    string roomDescriptions[NUM_ROOMS] = {
        "A large hotel lobby with nice chairs and off-putting lighting.",
        "A front desk with an old computer and a gold bell for guests to ring.",
        "A large bed with a weird smell and odd noises coming from the closet.",
        "A hotel restaurant with empty tables and old menus.",
        "A dusty, old basement with flickering lights and old pipes.",
    };
    int connections[NUM_ROOMS][NUM_DIRECTIONS];

    for (int i = 0; i < NUM_ROOMS; i++) {
        for (int j = 0; j < NUM_DIRECTIONS; j++) {
            connections[i][j] = -1;
        }
    }
    connections[HOTEL_LOBBY][NORTH] = FRONT_DESK;
    connections[HOTEL_LOBBY][EAST] = RESTAURANT;
    connections[HOTEL_LOBBY][WEST] = GUEST_ROOM;
    connections[FRONT_DESK][SOUTH] = HOTEL_LOBBY; 
    connections[RESTAURANT][SOUTH] = BASEMENT;
    connections[RESTAURANT][WEST] = HOTEL_LOBBY;
    connections[GUEST_ROOM][EAST] = HOTEL_LOBBY;
    connections[BASEMENT][NORTH] = RESTAURANT;

    int currentRoom = HOTEL_LOBBY; 
    bool gameRunning = true; 
    bool journalCollected = false;
    bool keyCollected = false;

    while (gameRunning) {
        cout << "\nYou are in the " << roomNames[currentRoom] << endl;
        cout << roomDescriptions[currentRoom] << endl;
        cout << "Exits: ";
        bool hasExits = false;
        for (int dir = 0; dir < NUM_DIRECTIONS; dir++) {
            if (connections[currentRoom][dir] != -1) {
                cout << DIRECTION_NAMES[dir] << " ";
                hasExits = true;
                }
            }
        if (!hasExits) {
            cout << "none";
        }
        cout << endl;
        string command;
        cout << "\nWhat would you like to do? ";
        if (!(cin >> command)) {
            break; 
        }
        // talk to front desk lady
        if (command == "talk") {
            if (currentRoom == FRONT_DESK) {
                cout << "\nThe clerk looks up from an old computer." << endl;
                cout << "\"Welcome to the hotel. Most guests leave before midnight.\"" << endl;
                cout << "\"Some say the hotel has been abandoned for years...\"" << endl;
                cout << "\"Your goal is to explore the hotel and discover what happened here.\"" << endl;
            }
        }
        // pick up journal in guest room
        else if (command == "take") {
            if (currentRoom == FRONT_DESK && !keyCollected) {
                keyCollected = true;

                cout << "\nYou reach behind the front desk and find a rusty key." << endl;
                cout << "A small tag attached to it reads: BASEMENT" << endl;
            }
            else if (currentRoom == FRONT_DESK && keyCollected) {
                cout << "You already picked up the key." << endl;
            }
            if (currentRoom == GUEST_ROOM && !journalCollected) {
                journalCollected = true;

                cout << "\nYou pick up an old journal from the floor." << endl;
                cout << "The cover is dusty, and the pages are yellow." << endl;
                cout << "A message inside reads: " << endl;
                cout << "\"If you are reading this, the hotel is not empty.\"" << endl;
            }
            else if (currentRoom == GUEST_ROOM && journalCollected) {
                cout << "You already picked up the journal." << endl;
            }
            else {
                cout << "There is nothing here that you can take." << endl;
            }
        }

        // read the journal after collecting it
        else if (command == "read") {
            if (journalCollected) {
                cout << "\nYou open the journal and read the final entry:" << endl;
                cout << "\"I heard footsteps coming from the basement.\"" << endl;
                cout << "\"Whatever is down there must be the reason this hotel is closed.\"" << endl;
            }
            else {
                cout << "You dont have anything to read." << endl;
            }
        }
        else if (command == "north" || command == "n") {
            if (connections[currentRoom][NORTH] != -1) {
            currentRoom = connections[currentRoom][NORTH]; 
            } 
            else {
                cout << "You can't go that way." << endl;
            }
        } 
        else if (command == "east" || command == "e") {
            if (connections[currentRoom][EAST] != -1) {
                currentRoom = connections[currentRoom][EAST];
            } 
            else {
                cout << "You can't go that way." << endl;
            }
        } 
        else if (command == "south" || command == "s") {
            if (connections[currentRoom][SOUTH] != -1) {
                int nextRoom = connections[currentRoom][SOUTH];

                if (nextRoom == BASEMENT && !keyCollected) {
                    cout << "The basement door is locked." << endl;
                    cout << "You need a key to enter." << endl;
                }
                else {
                    currentRoom = nextRoom;
                }
            } 
            else {
                cout << "You can't go that way." << endl;
            }
        } 
        else if (command == "west" || command == "w") {
            if (connections[currentRoom][WEST] != -1) {
                currentRoom = connections[currentRoom][WEST];
            } 
            else {
                cout << "You can't go that way." << endl;
            }
        } 
        else if (command == "quit" || command == "q") {
            gameRunning = false; // Step 4 will end the loop
            } 
            else {
                cout << "The hotel is silent. That command won't help you." << endl;
            }
            // Basement ending
            if (currentRoom == BASEMENT) {
                cout << "\nYou unlock the basement door and step inside..." << endl;
                cout << "The air is cold, and the footsteps suddenly stop." << endl;
                cout << "You discover an old room filled with abandoned belongings." << endl;
                cout << "On a table, you find a newspaper explaining that the hotel" << endl;
                cout << "closed years ago after its owner mysteriously disappeared." << endl;
                cout << "\nYou have uncovered the hotel's secret!" << endl;
                cout << "Congratulations! You completed the adventure." << endl;

                gameRunning = false;
            }
        }
    cout << "\nThanks for playing!" << endl;
    return 0;
}