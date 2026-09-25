#include <iostream>
#include <string>

using namespace std;

// Design: one class per feature, connected only in main().
// Other classes change the marquee only through Marquee's methods.

// TODO: class Console - printHeader(), clear(), print() with a mutex (THIS IS FOR THREAD SAFE OUTPUTS)
void printHeader() {
    cout << R"(
  ____ ____   ___  ____  _____ ______   __
 / ___/ ___| / _ \|  _ \| ____/ ___\ \ / /
| |   \___ \| | | | |_) |  _| \___ \\ V /
| |___ ___) | |_| |  __/| |___ ___) || |
 \____|____/ \___/|_|   |_____|____/ |_|
)" << "\n";
    cout << "Hello, Welcome to CSOPESY commandline!\n";
    // TODO: Add "Group developer:" names and "Version date:"
    cout << "Type 'exit' to quit, 'clear' to clear the screen\n";
}

// TODO: class Marquee - this will own the text, speed, and have running flag (mutex/atomics)
// TODO: Marquee::run() - thread loop that scrolls text in place every speed ms
// TODO: Marquee::start(), stop(), setText(), setSpeed(), shutdown()

// TODO: class InputHandler - poll() reads keys without blocking, returns full line on Enter

// TODO: class CommandInterpreter - map of command name to handler function
// TODO: execute() - split input into command + arguments, run matching handler
// TODO: help - list all commands with descriptions
// TODO: exit - set exit flag so main() stops the marquee and quits
// TODO: start_marquee, stop_marquee - call Marquee::start() / stop()
// TODO: set_text - call Marquee::setText()
// TODO: set_speed - validate input, call Marquee::setSpeed()
// TODO: clear - call Console::clear()

int main() {
    printHeader();
    // TODO: Create Console, Marquee, InputHandler, CommandInterpreter
    // TODO: Start marquee thread, loop: poll input -> execute, until exit
    // TODO: On exit, Marquee::shutdown() and join the thread
    return 0;
}

// int main() {
//     printHeader();
//
//     const char* systemClearCommand;
//     string command; //string variable to store what the user types
//
//     //conditional compile
//     #if defined(_WIN32) || defined(_WIN64) //check if OS is windows x86 or x64
//         cout << "operating system is recognized as Windows\n";
//         systemClearCommand = "cls"; //if yes, use system clear command "cls"
//     #elif defined(__linux__) //check if OS is linux
//         cout << "operating system is recognized as Linux\n";
//         systemClearCommand = "clear"; //if yes, use system clear command "cls"
//     #endif
//
//     bool running = true; //loop that keeps going until the user types exit
//     while(running) {
//         cout << "\nPlease enter a command: "; //inside the loop, ask the user to enter a command
//
//         getline (cin, command); //get the whole line the user typed using getline
//
//         if (command == "screen") { //check if the command is screen
//             cout << "'screen' command recognized. Doing something.\n"; //if yes, print a relevant message
//         } 
//
//         else if (command == "initialize") { // check if the command is initialize
//             cout << "'initialize' command recognized. Doing something.\n"; //if yes, print a relevant message
//         }
//
//         else if (command == "clear") { //check if the command is clear
//             cout << "'clear' command recognized. Doing something.\n"; //if yes, print a relevant message
//             system(systemClearCommand); //then clear the screen (system("cls") for windows, system("clear") for linux)
//             printHeader(); //then print the header again
//         }
//
//         else if (command == "report-util") { //check if the command is report-util
//             cout << "'report-util' command recognized. Doing something.\n"; //if yes, print a relevant message
//         }
//
//         else if (command =="scheduler-start") { //check if the command is scheduler-start
//             cout << "'scheduler-start' command recognized. Doing something.\n"; //if yes, print a relevant message
//         }
//
//         else if (command == "scheduler-stop") { //check if the command is scheduler-stop
//             cout << "'scheduler-stop' command recognized. Doing something.\n"; //if yes, print a relevant message
//         }
//
//         else if (command == "exit") { //check if the command is exit
//             cout << "'exit' command recognized. Doing something.\n";
//             running = false; //if yes, stop the loop so the program closes
//         }
//
//         else {
//             cout << "command not recognized =(. Type a valid command.\n"; //if the command is none of these, print that it is not a valid command
//         }
//     }
//
//     return 0;
// }
