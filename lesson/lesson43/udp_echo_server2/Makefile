.PHONY:all
all:udpserver udpclient

udpserver:udpserverMain.cpp
	g++ -o $@ $^ -std=c++14
udpclient:udpclientMain.cpp
	g++ -o $@ $^ -std=c++14

.PHONY:clean
clean:
	rm -rf udpserver udpclient