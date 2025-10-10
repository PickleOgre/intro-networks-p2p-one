/* Group Members: Joe Lawrence, Nate Smith
 * Class: EECE 446, Introduction to Computer Networking
 * Semester: Fall 2025 */

#include "net_tools.h"
#include "p2p_tools.h"
#include <iostream>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <string>
using std::stoul;
using std::cout;
using std::cin;
using std::string;

int
main(int argc, char* argv[])
{
  // Check for errors in command line args.
  if (argc < 4) {
    cerr << "Usage: " << argv[0]
         << " <registry location> <registry port#> <peer id>" << endl;
    exit(1);
  }

  // Declare variables from command line arguments.
  const char *host = argv[1];
  const char *port = argv[2];
  uint32_t peerID = stoul(argv[3]);

  // Declare program control variables.
  bool running = true;
  string cmd;

  // Until the user exits the program, loop the command UI.
  while (running)
  {
    // Read in command from user
    cout << "Enter a Command: ";
    cin >> cmd;

    // Make sure command is acceptable. If not, restart loop.
    if (cmd != "JOIN" && cmd != "PUBLISH" && cmd != "SEARCH" && cmd != "EXIT") {
      cout << "Commands: JOIN, PUBLISH, SEARCH, EXIT" << endl;
      continue;
    } 

    // Execute appropriate code for command entered.
    if (cmd == "JOIN"){
      cout << "JOINING REGISTRY" << endl;
    } else if (cmd == "PUBLISH") {
      cout << "PUBLISHING TO REGISTRY" << endl;
    } else if (cmd == "SEARCH") {
      cout << "SEARCHING REGISTRY" << endl;
    } else if (cmd == "PUBLISH") {
      cout << "EXITING PROGRAM" << endl;
      running = false;
    }
  }
}
