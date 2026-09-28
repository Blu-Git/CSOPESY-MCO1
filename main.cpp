#include "CommandInterpreter.h"
#include "Console.h"
#include "InputHandler.h"
#include "Marquee.h"
#include <chrono>
#include <string>
#include <thread>

using namespace std;

const int POLL_MS = 10; // how often we check the keyboard

int main() {
  Console console;
  Marquee marquee(console);
  InputHandler input(console);
  CommandInterpreter interpreter(console); // class CommandInterpreter - map of

  bool running = true;
  // exit - set exit flag so main() stops the marquee and quits
  interpreter.registerCommand("exit", "exit - terminates the console",
                              [&running](const string &) { running = false; });

  // start_marquee, stop_marquee - call Marquee::start() / stop()
  interpreter.registerCommand("start_marquee",
                              "start_marquee - starts the marquee animation",
                              [&marquee](const string &) { marquee.start(); });

  interpreter.registerCommand("stop_marquee",
                              "stop_marquee - stops the marquee animation",
                              [&marquee](const string &) { marquee.stop(); });

  interpreter.registerCommand(
      "set_text", "set_text <text> - sets the text for the marquee animation",
      [&marquee, &console](const string &args) {
        if (!args.empty()) {     // checks the input for the command
          marquee.setText(args); // if not empty, set the marquee text as input
        } else {
          console.print("follow the format of set_text <text>");
        }
      });

  interpreter.registerCommand(
      "set_speed",
      "set_speed <integer> - set the speed for the marquee animation in "
      "millisecond",
      [&marquee, &console](const string &args) {
        if (args.empty()) { // checks the input for the command is empty
          console.print("follow the format of set_speed <integer>");
        }

        try {                     // try-catch the input to prevent crashing
          int ms = stoi(args);    // convert the input from string to integer
          if (ms > 0) {           // checks the integer
            marquee.setSpeed(ms); // if positive integer greater than 0, set the
                                  // marquee speed as integer
          } else {
            console.print(
                "speed must be a positive integer that is greater than 0");
          }
        } catch (const exception &) {
          console.print("not a number");
        }
      });

  interpreter.registerCommand("clear", "clear - clears the screen",
                              [&console](const string &) { console.clear(); });

  console.printHeader();
  thread marqueeThread(&Marquee::run, &marquee);
  console.showTyped(""); // draw the first prompt

  string line;

  while (running) {
    if (input.poll(line))
      interpreter.execute(line);
    this_thread::sleep_for(chrono::milliseconds(POLL_MS));
  }

  marquee.shutdown();
  marqueeThread.join();
  return 0;
}
