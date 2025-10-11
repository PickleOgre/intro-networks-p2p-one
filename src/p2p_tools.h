#ifndef P2P_TOOLS_H
#define P2P_TOOLS_H

/* Group Members: Joe Lawrence, Nate Smith
 * Class: EECE 446, Introduction to Computer Networking
 * Semester: Fall 2025 */

/* This library contains the code for our P2P functions, including JOIN,
 * PUBLISH, SEARCH, and EXIT.*/

#include "net_tools.h"
#include <iostream>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

/*Peers use the JOIN action to notify the registry that they wish to participate
in the P2P network.  Peers should JOIN the P2P network by sending an appropriate
JOIN request to the registry before sending any other request.
Returns the socket descriptor, or -1 on error.*/
int
join(const char* host, const char* port, uint32_t peerID)
{
  int sockd;                          // Registry socket descriptor.
  uint32_t peerNetID = htonl(peerID); // Convert to network byte order.
  char req[5];                        // Buffer to hold message.

  // Construct the message.
  req[0] = 0x00;                                   // Action code: JOIN
  memcpy(req + 1, &peerNetID, sizeof(peerNetID)); // peerID is 4 bytes

  if ((sockd = lookup_and_connect(host, port)) < 0) {
    cerr << "Failed lookup and connect" << endl;
    return 1;
  }

  // Send message, and return success or failure.
  if (safeSend(sockd, req, 5) < 0)
    return -1;

  return sockd;
}

void
test()
{
  std::cout << "success" << endl;
}

#endif