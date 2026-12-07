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
    KITCHEN,
    BASEMENT,
    RECORDS_ROOM,
    MANAGERS_OFFICE,
    NUM_ROOMS 
};
void displayRoom(string roomName, string description) {
    cout << "\nYou are in the " << roomName << endl;
    cout << description << endl;
}
int main() {
    string roomNames[NUM_ROOMS] = {
        "Hotel Lobby", 
        "Front Desk",
        "Guest Room",
        "Restaurant",
        "Kitchen",
        "Basement",
        "Records Room",
        "Manager's Office"
    };
    string roomDescriptions[NUM_ROOMS] = {
        "A large hotel lobby with nice chairs and off-putting lighting.",
        "A front desk with an old computer and a gold bell for guests to ring. There's a key sitting there as well.",
        "A large bed with a weird smell and odd noises coming from the closet. There's a journal on the floor.",
        "A hotel restaurant with empty tables and old menus.",
        "A dusty kitchen with abandoned cooking equipment.",
        "A dusty, old basement with flickering lights and old pipes. There's another door labeled 'Records'.",
        "A small room filled with old hotel records, dusty folders, and newspaper clippings.",
        "The hotel manager's office is filled with old paperwork, a dusty desk, and a locked filing cabinet."
    };
    int connections[NUM_ROOMS][NUM_DIRECTIONS];

    for (int i = 0; i < NUM_ROOMS; i++) {
        for (int j = 0; j < NUM_DIRECTIONS; j++) {
            connections[i][j] = -1;
        }
    }
    // Hotel Lobby connections
    connections[HOTEL_LOBBY][NORTH] = FRONT_DESK;
    connections[HOTEL_LOBBY][EAST] = RESTAURANT;
    connections[HOTEL_LOBBY][WEST] = GUEST_ROOM;
    // Front Desk connections
    connections[FRONT_DESK][SOUTH] = HOTEL_LOBBY;
    // Guest Room connections
    connections[GUEST_ROOM][EAST] = HOTEL_LOBBY;
    // Restaurant connections
    connections[RESTAURANT][WEST] = HOTEL_LOBBY;
    connections[RESTAURANT][SOUTH] = KITCHEN;
    // Kitchen connections
    connections[KITCHEN][NORTH] = RESTAURANT;
    connections[KITCHEN][SOUTH] = BASEMENT;
    // Basement connections
    connections[BASEMENT][NORTH] = KITCHEN;
    connections[BASEMENT][SOUTH] = RECORDS_ROOM;
    // Records Room connections
    connections[RECORDS_ROOM][NORTH] = BASEMENT;
    connections[RECORDS_ROOM][SOUTH] = MANAGERS_OFFICE;
    // Manager's Office connections
    connections[MANAGERS_OFFICE][NORTH] = RECORDS_ROOM;

    int currentRoom = HOTEL_LOBBY; 
    bool gameRunning = true; 
    bool journalCollected = false;
    bool keyCollected = false;
    bool recordsUnlocked = false;
    bool evidenceFound = false;
    bool gameEnded = false;


    cout << "========================================" << endl;
    cout << "     THE LAST NIGHT AT HOLLOWAY HOTEL" << endl;
    cout << "========================================" << endl;

    cout << "\nYou have arrived at the abandoned Holloway Hotel." << endl;
    cout << "The former owner mysteriously disappeared years ago." << endl;
    cout << "Explore the hotel, collect clues, and uncover the truth." << endl;

    cout << "\nCOMMANDS:" << endl;
    cout << "north (n) - Move north" << endl;
    cout << "east (e)  - Move east" << endl;
    cout << "south (s) - Move south" << endl;
    cout << "west (w)  - Move west" << endl;
    cout << "talk      - Talk to someone" << endl;
    cout << "take      - Pick up an item" << endl;
    cout << "read      - Read your journal" << endl;
    cout << "quit (q)  - Exit the game" << endl;
    cout << "inspect   - Inspect the manager's office for evidence" << endl;
    cout << "report    - Report the evidence" << endl;
    cout << "hide      - Keep the evidence secret" << endl;

    cout << "\nYour adventure begins..." << endl;
    cout << "========================================" << endl;


    while (gameRunning) {
        displayRoom(roomNames[currentRoom],
            roomDescriptions[currentRoom]);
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
            else {
                cout << "There is nobody here to talk to." << endl;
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
            else if (currentRoom == GUEST_ROOM && !journalCollected) {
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

        // Open the records room
        
        else if (command == "open") {
            if (currentRoom == BASEMENT) {
                if (journalCollected) {
                    recordsUnlocked = true;

                    cout << "\nYou examine the journal again." << endl;
                    cout << "A handwritten note reveals a hidden combination." << endl;
                    cout << "You use the information to unlock the records room." << endl;
                    cout << "The door slowly creaks open..." << endl;
                }
                else {
                    cout << "The records room door is locked." << endl;
                    cout << "You need to find the journal first." << endl;
                }
            }
            else {
                cout << "There is nothing here to open." << endl;
            }
        }


        // Choose an ending
        else if (command == "report") {
            if (evidenceFound) {
                cout << "\nYou gather the hotel's records and leave the building." << endl;
                cout << "You report the evidence to the authorities." << endl;
                cout << "An investigation reveals that the owner disappeared" << endl;
                cout << "while attempting to conceal a serious incident." << endl;
                cout << "\nENDING 1: THE TRUTH REVEALED" << endl;
                cout << "The hotel's secrets are finally exposed." << endl;

                gameRunning = false;
            }
            else {
                cout << "You haven't discovered enough evidence yet." << endl;
            }
        }
        else if (command == "hide") {
            if (evidenceFound) {
                cout << "\nYou put the records back where you found them." << endl;
                cout << "You decide that some secrets should remain buried." << endl;
                cout << "You quietly leave the Holloway Hotel." << endl;
                cout << "\nENDING 2: THE SECRET KEPT" << endl;
                cout << "The truth about the missing owner remains unknown." << endl;

                gameRunning = false;
            }
            else {
                cout << "You haven't discovered enough evidence yet." << endl;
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
                else if (nextRoom == RECORDS_ROOM && !recordsUnlocked) {
                    cout << "The records room door is locked." << endl;
                    cout << "You need to find the journal and unlock the door." << endl;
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
            gameRunning = false;
        }
        else if (command == "inspect") {
            if (currentRoom == MANAGERS_OFFICE) {
                if (!evidenceFound) {
                    evidenceFound = true;

                    cout << "\nYou search through the manager's desk." << endl;
                    cout << "Behind a stack of papers, you discover an old incident report." << endl;
                    cout << "It reveals that the hotel owner covered up a serious accident." << endl;
                    cout << "The owner disappeared shortly after the incident." << endl;
                    cout << "You now have enough evidence to decide what to do." << endl;
                }
                else {
                    cout << "You have already examined the evidence." << endl;
                }
            }
            else {
                cout << "There is nothing important to inspect here." << endl;
            }
        }
        else {
            cout << "The hotel is silent. That command won't help you." << endl;
        }
        }   
    cout << "\nThanks for playing!" << endl;
    return 0;
}