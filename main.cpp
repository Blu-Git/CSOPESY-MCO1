#include "Console.h"
#include "InputHandler.h"
#include "Marquee.h"
#include <chrono>
#include <string>
#include <thread>

using namespace std;

// Design: one class per feature, connected only in main().
// Other classes change the marquee only through Marquee's methods.

// TODO: class CommandInterpreter - map of command name to handler function
// TODO: execute() - split input into command + arguments, run matching handler
// TODO: help - list all commands with descriptions
// TODO: exit - set exit flag so main() stops the marquee and quits
// TODO: start_marquee, stop_marquee - call Marquee::start() / stop()
// TODO: set_text - call Marquee::setText()
// TODO: set_speed - validate input, call Marquee::setSpeed()
// TODO: clear - call Console::clear()

const int POLL_MS = 10; // how often we check the keyboard

int main() {
  Console console;
  Marquee marquee(console);
  InputHandler input(console);

  console.printHeader();
  thread marqueeThread(&Marquee::run, &marquee);
  console.showTyped(""); // draw the first prompt

  string line;
  bool running = true;
  while (running) {
    if (input.poll(line)) {
      // Temporary commands for testing, replace with CommandInterpreter
      if (line == "exit")
        running = false;
      else if (line == "start_marquee")
        marquee.start();
      else if (line == "stop_marquee")
        marquee.stop();
      else
        console.print("Unknown command: " + line);
    }
    this_thread::sleep_for(chrono::milliseconds(POLL_MS));
  }

  marquee.shutdown();
  marqueeThread.join();
  return 0;
}
