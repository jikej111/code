.PHONY:all
all:httpserver

httpserver:ServerMain.cpp
	g++ -o $@ $^ -std=c++14 -lpthread

.PHONY:clean
clean:
	rm -rf httpserver 