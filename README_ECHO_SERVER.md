# Basic Echo Server in C

A simple TCP echo server implementation in C that echoes back any data received from clients.

## Files

- `echo_server.c` - The echo server implementation
- `echo_client.c` - A simple client to test the server
- `Makefile` - Build configuration

## Building

```bash
make
```

This will compile both `echo_server` and `echo_client`.

## Running

### Start the server:
```bash
./echo_server
```

The server will listen on port 8080 and wait for client connections.

### Connect with the client:
```bash
./echo_client
```

Type messages and press Enter. The server will echo them back.

### Or use netcat/telnet:
```bash
nc localhost 8080
# or
telnet localhost 8080
```

## How it works

1. **Server** creates a TCP socket and binds to port 8080
2. **Server** listens for incoming connections
3. **Server** accepts a client connection
4. **Server** reads data from the client and echoes it back
5. When the client disconnects, the server waits for the next connection

## Features

- Simple single-threaded design
- Handles one client at a time
- Prints connection status and received messages
- Supports SO_REUSEADDR for quick restarts

## Cleanup

```bash
make clean
```
