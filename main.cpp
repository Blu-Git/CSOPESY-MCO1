#include "Console.h"
#include "CommandInterpreter.h"
#include "InputHandler.h"
#include "Marquee.h"
#include <chrono>
#include <string>
#include <thread>

using namespace std;

// Design: one class per feature, connected only in main().
// Other classes change the marquee only through Marquee's methods.
// TODO: set_text - call Marquee::setText()
// TODO: set_speed - validate input, call Marquee::setSpeed()
// TODO: clear - call Console::clear()

const int POLL_MS = 10; // how often we check the keyboard

int main() {
  Console console;
  Marquee marquee(console);
  InputHandler input(console);
  CommandInterpreter interpreter(console);  //class CommandInterpreter - map of command name to handler function
  
  bool running = true;
  // exit - set exit flag so main() stops the marquee and quits
  interpreter.registerCommand( 
    "exit", "exit - terminates the console", 
    [&running](const string &) {running = false;});

  // start_marquee, stop_marquee - call Marquee::start() / stop()
  interpreter.registerCommand(
  "start_marquee", "start_marquee - starts the marquee animation",
  [&marquee](const string &) {marquee.start();});
  
  interpreter.registerCommand(
  "stop_marquee", "stop_marquee - stops the marquee animation",
  [&marquee](const string &) {marquee.stop();});

  console.printHeader();
  thread marqueeThread(&Marquee::run, &marquee);
  console.showTyped(""); // draw the first prompt

  string line;

  while (running) {
    if(input.poll(line))
        interpreter.execute(line);
        this_thread::sleep_for(chrono::milliseconds(POLL_MS));
  }

  marquee.shutdown();
  marqueeThread.join();
  return 0;
}
