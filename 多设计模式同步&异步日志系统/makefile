test : test.cc util.hpp message.hpp Level.hpp format.hpp
	g++ -std=c++17 $^ -o $@ -g -lpthread

.PHONY:clean
clean:
	rm -rf test

.PHONY:cleanlog
cleanlog:
	rm -rf logfile