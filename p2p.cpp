/* Group Members: Joe Lawrence, Nate Smith
 * Class: EECE 446, Introduction to Computer Networking
 * Semester: Fall 2025 */

#include <fstream>
#include <iostream>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <vector>
using namespace std;
using std::ifstream;
using std::ofstream;

/*
 * Lookup a host IP address and connect to it using service. Arguments match the
 * first two arguments to getaddrinfo(3).
 *
 * Returns a connected socket descriptor or -1 on error. Caller is responsible
 * for closing the returned socket.
 */
int
lookup_and_connect(const char* host, const char* service);

// Sends data to the target socket, handling partial sends.
int
safeSend(const int sockd, const void* buf, const size_t len);

// Recieves data from the socket, handling partial recieves.
int
safeRecv(const int sockd, void* buf, const size_t len);

int
main(int argc, char* argv[])
{
  

  // Lookup IP and connect to server
  if ((s = lookup_and_connect(host, port)) < 0) {
    exit(1);
  }


  // Close the socket and return
  close(s);
  return 0;
}

int
lookup_and_connect(const char* host, const char* service)
{
  struct addrinfo hints;
  struct addrinfo *rp, *result;
  int s;

  /* Translate host name into peer's IP address */
  // avoid using memset per assignment requirements
  hints = { 0 };
  hints.ai_family = AF_UNSPEC;
  hints.ai_socktype = SOCK_STREAM;
  hints.ai_flags = 0;
  hints.ai_protocol = 0;

  if ((s = getaddrinfo(host, service, &hints, &result)) != 0) {
    fprintf(stderr, "stream-talk-client: getaddrinfo: %s\n", gai_strerror(s));
    return -1;
  }

  /* Iterate through the address list and try to connect */
  for (rp = result; rp != NULL; rp = rp->ai_next) {
    if ((s = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol)) == -1) {
      continue;
    }

    if (connect(s, rp->ai_addr, rp->ai_addrlen) != -1) {
      break;
    }

    close(s);
  }

  if (rp == NULL) {
    perror("stream-talk-client: connect");
    return -1;
  }
  freeaddrinfo(result);

  return s;
}

int
safeSend(const int sockd, const void* buf, const size_t len)
{
  if (len <= 0) { // Sanity check
    cerr << "len cannot be negative" << endl;
    return -1;
  }
  // Send the request to the server. Keep sending until the full message has
  // been transmitted.
  ssize_t total_bytes_sent = 0; // Keep track of how much data we have sent in
                                // total.

  while (total_bytes_sent < len) // Loop until we have sent the full string
  {
    ssize_t bytes_sent = 0; // The amount of bytes sent in each loop
    bytes_sent = send(sockd,
                      buf + total_bytes_sent,
                      len - total_bytes_sent,
                      0); // fixed pointer bug
    if (bytes_sent < 0 &&
        (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK)) {
      // Interrupted by signal or socket temporarily unavailable -> safe to
      // retry immediately
      continue;
    } else if (bytes_sent = 0) {
      // Connection closed during send -> break
      cerr << "Connection closed";
      break;
    } else {
      // Some real error occurred -> return error
      cerr << "Error during send" << endl;
      return -1;
    }
  }
  return total_bytes_sent;
}

int
safeRecv(const int sockd, void* buf, const size_t len)
{
  bool socket_open = true;
  while (socket_open == true) {
    ssize_t msg_size = 0; // number of bytes recieved in a single recv() call
    ssize_t bytes_received = 0; // number of bytes recieved since start of chunk
    while (bytes_received < len) {
      // Recieve up to len bytes of date from server
      // Ask for more if client doesn't get len bytes.
      // Stop early if the server terminates early.
      msg_size = recv(sockd, buf + bytes_received, len - bytes_received, 0);
      if (msg_size > 0) {
        // Keep track of building the chunk.
        bytes_received += msg_size;
      } else if (msg_size == 0) {
        // Orderly shutdown - server has closed the socket.
        // Exit inner loop, and let socket_open = false so the outer loop
        // completes and exits.
        socket_open = false;
        break;
      } else {
        // Error occurred
        cerr << "Error during recv" << endl;
        return -1;
      }
    }

    // only process if we actually got data
    if (bytes_received > 0) {
      // Store incoming data in a file
      output_file.write(buf, bytes_received);
    }
  }
}