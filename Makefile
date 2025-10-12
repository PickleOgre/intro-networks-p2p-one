peer: src/main.cpp src/net_tools.h src/p2p_tools.h
	g++ -std=c++11 -Wall src/main.cpp -o peer

clean:
	rm -f peer
