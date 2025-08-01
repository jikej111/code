.PHONY:all
all:udpserver udpclient

udpserver:UdpServerMain.cpp -lpthread
	g++ -o $@ $^ -std=c++14
udpclient:UdpClientMain.cpp
	g++ -o $@ $^ -std=c++14

.PHONY:clean
clean:
	rm -rf udpserver udpclient