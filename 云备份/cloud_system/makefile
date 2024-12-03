test:test.cc Cutil.hpp Config.hpp
	g++ -o $@ $^ -std=c++17 -L./lib -lpthread -lstdc++fs -ljsoncpp -lbundle

.PHONY:clean
clean:
	rm -rf test