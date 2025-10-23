#include "Socket.h"

Socket::Socket() : host_(DEFAULT_HOST), port_(43500 /*DEFAULT_PORT*/) {constructorHelp();}
Socket::Socket(std::string host, int port) : host_(host), port_(port) {constructorHelp();}
Socket::Socket(int socket) : socket_(socket) {constructorHelp();}

Socket::~Socket() { ::close(socket_); }

void Socket::constructorHelp()
{
  memset(&hints_, 0, sizeof hints_);
  hints_.ai_family = AF_INET;
  hints_.ai_socktype = SOCK_STREAM;
  hints_.ai_flags = 0;
  hints_.ai_protocol = 0; // any protocol 
}

void Socket::connect()
{
  int rv;

  // getaddrinfo looks up the remote system info
  if ((rv = getaddrinfo((char *)host_.c_str(), std::to_string(port_).c_str(),
                        &hints_, &servinfo_)) != 0) {
    std::cerr << "getaddrinfo: " << gai_strerror(rv) << std::endl;
    throw std::runtime_error(gai_strerror(rv));
    exit(1);
  }

  // loop through all the results and connect to the first one we can
  // alternately use the first result
  for (p_ = servinfo_; p_ != NULL; p_ = p_->ai_next) {

    // create socket
    if ((socket_ = ::socket(p_->ai_family, p_->ai_socktype, p_->ai_protocol)) == -1) {
      throw std::runtime_error(strerror(errno));
      continue;
    }

    // connect
    if (::connect(socket_, p_->ai_addr, p_->ai_addrlen) == -1) {
      throw std::runtime_error(strerror(errno));
      ::close(socket_);
      continue;
    }

    break; // if we get here, we must have connected successfully
  }

  if (p_ == NULL) {
    // looped off the end of the list with no connection
    std::cerr << "failed to connect" << std::endl;
    exit(2);
  }

  freeaddrinfo(servinfo_);
}

ssize_t Socket::send(const unsigned char *message, int message_length)
{
  ssize_t sent;

  if ( (sent = ::send(socket_, message, message_length, 0)) < 0) {
    throw std::runtime_error(strerror(errno));
    ::close(socket_);
    exit(EXIT_FAILURE);
  }

  return sent;
}

ssize_t Socket::recv(char buf[], int buf_size)
{
  ssize_t rc; // Actual number of bytes read

  // rc is the number of characters returned.

  rc = ::recv(socket_, buf, buf_size, 0);
  buf[rc] = (char)NULL; // c-strings are null terminated

  return rc;
}

void Socket::close(void)
{
  ::close(socket_);
}

void Socket::listen(void)
{
  socket_ = getaddrinfo(host_.c_str(), std::to_string(port_).c_str(), &hints_, &servinfo_);
  if (socket_ != 0) {
    fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(socket_));
    exit(EXIT_FAILURE);
  }

  /* getaddrinfo() returns a list of address structures.
     Try each address until we successfully bind(2).
     If socket(2) (or bind(2)) fails, we (close the socket
     and) try the next address. */

  for (p_ = servinfo_; p_ != NULL; p_ = p_->ai_next) {
    socket_ = ::socket(p_->ai_family, p_->ai_socktype, p_->ai_protocol);
    if (socket_ == -1)
      continue;
    std::cout << "Trying to bind Socket" << socket_ << " to " << port_ << std::endl;
    if (::bind(socket_, p_->ai_addr, p_->ai_addrlen) == 0)
      break; /* Success */
    std::cout << "closing socket " << socket_ << std::endl;
    ::close(socket_);
  }

  freeaddrinfo(servinfo_); /* No longer needed */

  if (p_ == NULL) { /* No address succeeded */
    std::cerr << "Could not bind" << std::endl;
    exit(EXIT_FAILURE);
  }
  std::cout << "Listening on port " << port_ << " using socket " << socket_ << std::endl;
  ::listen(socket_, 1);
}

int Socket::accept(void)
{
  int socketConnection;
  if ( (socketConnection = ::accept(socket_, NULL, NULL)) < 0) {
    perror("accept");
    exit(EXIT_FAILURE);
  }

  return socketConnection;
}
std::string Socket::get_host()
{
  return host_;
}
std::string Socket::get_remote()
{
  sockaddr_in addr;
  socklen_t addr_len = sizeof(addr);
  
  if(getpeername(socket_, (sockaddr*)&addr, &addr_len) == -1)
  {
      perror("getpeername");
      exit(EXIT_FAILURE);
  }
  else
  {
      // inet_ntoa is declared in <netinet/in.h> (which you have)
      std::string ip = inet_ntoa(addr.sin_addr);
  
      return ip;
  }
}

