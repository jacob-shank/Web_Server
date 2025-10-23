This repository holds a working HTTP webserver, written for CS 435 Computer Networks at Butler University. This server is somewhat static in that it is currently coded to run on Butler Universities 'thomas' computer.

# Usage
Compilation using make will compile everything needed to run the web server daemon.
```{bash}
make
```
The files are compiled into executable'Serve.exe'
By running Serve.exe, a socket will open and begin listening on the host and port given in the main.
To test the server, either open a web browser and go to hostname:port and see the page it serves.
Alternatively, run
```{bash}
make -f Makefile_client
```
and run the executable 'Client.exe'
All transactions are stored in a log file, 'log.txt'
