server:FileServer.cc sock.hpp Server.hpp threadpool.hpp procom.hpp data.hpp util.hpp
	g++ -o $@ $^ -std=c++17 -ljsoncpp -lstdc++fs -lpthread
	
.PHONY:client
client:FileClient.cc 
	g++ -o $@ $^ -std=c++17 -ljsoncpp -lstdc++fs -lpthread

.PHONY:clean
clean:
	rm -rf server client