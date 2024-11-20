bench : bench.cc 
	g++ -std=c++17 $^ -o $@ -g -lpthread

.PHONY:clean
clean:
	rm -rf bench

.PHONY:cleanlog
cleanlog:
	rm -rf logfile