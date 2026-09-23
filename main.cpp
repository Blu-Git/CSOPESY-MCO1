#include <iostream>
#include <string>

using namespace std;

// prints the header
void printHeader() {
    cout << R"(
  ____ ____   ___  ____  _____ ______   __
 / ___/ ___| / _ \|  _ \| ____/ ___\ \ / /
| |   \___ \| | | | |_) |  _| \___ \\ V /
| |___ ___) | |_| |  __/| |___ ___) || |
 \____|____/ \___/|_|   |_____|____/ |_|
)" << "\n";
    cout << "Hello, Welcome to CSOPESY commandline!\n";
    cout << "Type 'exit' to quit, 'clear' to clear the screen\n";
}

int main() {
    printHeader();

    string command; //string variable to store what the user types

    bool running = true; //loop that keeps going until the user types exit
    while(running) {
        cout << "\n Please enter a command: "; // inside the loop, ask the user to enter a command

        getline (cin, command); //get the whole line the user typed using getline

        if (command == "screen") {
            cout << "screen command recognized. Doing something.\n";
        }
    }
    

    // TODO: check if the command is initialize
    // TODO: if yes, print a relevant message

    // TODO: check if the command is screen
    // TODO: if yes, print a relevant message

    // TODO: check if the command is scheduler-start
    // TODO: if yes, print a relevant message

    // TODO: check if the command is scheduler-stop
    // TODO: if yes, print a relevant message

    // TODO: check if the command is report-util
    // TODO: if yes, print a relevant message

    // TODO: check if the command is clear
    // TODO: if yes, print a relevant message
    // TODO: then clear the screen (system("cls") for windows, system("clear") for linux)
    // TODO: then print the header again

    // TODO: check if the command is exit
    // TODO: if yes, stop the loop so the program closes

    // TODO: if the command is none of these, print that it is not a valid command

    return 0;
}
