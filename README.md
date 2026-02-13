# hello qt

This is a simple Qt project that demonstrates the use of CMake and Qt6. The project consists of a server and a client application.

### Server

Server consists of server_window and server_logic:

Server window shows the state of connected clients and provides a UI to start/stop all connected clients.

Server logic is responsible for handling connections from clients, receiving data, and sending commands to clients. It uses `QTcpServer` and `QTcpSocket` to manage network communication. It stores sockets with its id and additional data in struct ConnectedClient. that container could be used to track the state of each client. It also provides signals for updating the UI when a client connects or disconnects, and when data is received from a client.

### Client

Client serves several things:

First, it establish TCP connection with server, and after server send its ack, client is ready to receive commands from server. When command start is recieved, client starts timer and sends specifi data (described in task) to server with variable period from 10 to 100 ms. After recieving stop command, timer is stopped too and no data is sent since it controlled by that timer. If server is down after establishing connection, client will try to reconnect every 5 seconds.

### Build
Built and tested with CMake version 4.2.1 and Qt version 6.10.1 on Arch Linux x86_64 (Linux 6.18.4-arch1-1). You could build it with CMake by yourself or use executables from build/ dir.