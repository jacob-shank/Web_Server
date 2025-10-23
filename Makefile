CPP = g++
CPPFLAGS = -Wall -O2 -g
OBJFILES = main.o Socket.o HttpMessage.o HttpRequest.o HttpResponse.o
TARGET   = Serve.exe

all: $(TARGET)

$(TARGET): $(OBJFILES)
	$(CPP) $(CPPFLAGS) -o $(TARGET) $(OBJFILES) $(LDFLAGS)

format:
	clang-format -i *.cpp *.h

sanitize:
	# https://github.com/google/sanitizers/wiki/AddressSanitizer
	clang++ -fsanitize=address -O1 -fno-omit-frame-pointer -g
	# clang++ -fsanitize=thread -g

valgrind: main
	valgrind --tool=memcheck --leak-check=yes --show-reachable=yes --num-callers=20 --track-origins=yes --track-fds=yes ./$(TARGET)

clean:
	rm -f $(OBJFILES) $(TARGET) *.exe *~
	clear
	make
	make -f Makefile_client

clear:
	rm -f $(OBJFILES) $(TARGET) *.exe *~

make serv:
	clear
	make
	Serve.exe