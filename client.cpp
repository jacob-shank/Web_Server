#include <cstdlib>
#include <iostream>
#include "Socket.h"

const bool DEBUG = true;

/*
 * A program which uses the Socket object to demonstrate
 * it's API which, for clients
 */

int main(int argc, char *argv[])
{
  std::string message = "GET /blue.jpg HTTP/1.1\r\nHost: thomas.butler.edu\r\n\r\n";

  Socket s = Socket("thomas.butler.edu",65000);
  s.connect();
  int buffer_size = 6000;
  char buf[buffer_size];

  int sent = s.send(reinterpret_cast<const unsigned char *>(message.c_str()), message.length());
  if (DEBUG)
  {
    std::cout << "[main] sent:" << sent << " bytes" << std::endl;
  }

  int received = s.recv(buf,buffer_size);
  if (DEBUG)
  {
    std::cout << "[main] received:" << received << " bytes" << std::endl;
  }

  std::cout << std::endl << buf;
  s.close();

  return EXIT_SUCCESS;
}