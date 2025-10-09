#ifndef NET_TOOLS_H
#define NET_TOOLS_H
/*
 * Lookup a host IP address and connect to it using service. Arguments match the
 * first two arguments to getaddrinfo(3).
 *
 * Returns a connected socket descriptor or -1 on error. Caller is responsible
 * for closing the returned socket.
 */
int
lookup_and_connect(const char* host, const char* service);

/* Sends data to the target socket, handling partial sends.
 * This function still needs to be tested and verified. */
int
safeSend(const int sockd, const void* buf, const size_t len);

/* Recieves data from the socket, handling partial recieves.
 * This function still needs to be tested and verified. */
int
safeRecv(const int sockd, void* buf, const size_t len);

#endif