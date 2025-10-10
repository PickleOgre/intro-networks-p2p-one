peer: main.o
	g++ -std=c++11 -W -g main.o -o peer

main.o: main.cpp net_tools.h p2p_tools.h
	g++ -std=c++11 -W -g -c main.cpp

clean:
	rm -f peer main.o