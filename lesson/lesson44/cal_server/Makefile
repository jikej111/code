.PHONY:all
all:tcpserver tcpclient

tcpserver:TcpServerMain.cpp -lpthread
	g++ -o $@ $^ -std=c++14
tcpclient:TcpClientMain.cpp
	g++ -o $@ $^ -std=c++14

.PHONY:clean
clean:
	rm -rf tcpserver tcpclient