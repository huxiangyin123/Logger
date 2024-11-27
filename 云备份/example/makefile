.PHONY:packed
packed:packed.cc
	g++ -o packed packed.cc ../tools/bundle/bundle.cpp -std=c++11 -lpthread

.PHONY:unpacked
unpacked:unpacked.cc
	g++ -o unpacked unpacked.cc ../tools/bundle/bundle.cpp -std=c++11 -lpthread

.PHONY:clean
clean:
	rm -rf unpacked