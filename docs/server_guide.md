# TCP Server Guide

This guide provides technical documentation for the **AsciiSocket TCP server**, including its architecture, requirements, project structure, build process, configuration, networking model, client handling, CLI, ASCII art system, logging, and troubleshooting procedures.

---

## Table of Contents

- [Description](#description)
- [Architecture Overview](#architecture-overview)
- [Requirements](#requirements)
- [Project Structure](#project-structure)
- [TCP Server Architecture](#tcp-server-architecture)
- [Socket Lifecycle](#socket-lifecycle)
- [Concurrent Client Handling](#concurrent-client-handling)
- [Network Configuration](#network-configuration)
- [Building the Server](#building-the-server)
- [Running the Server](#running-the-server)
- [Command-Line Interface](#command-line-interface)
- [ASCII Art System](#ascii-art-system)
- [Client Communication](#client-communication)
- [Logging](#logging)
- [Configuration and Secrets](#configuration-and-secrets)
- [Docker Deployment](#docker-deployment)
- [Server Shutdown](#server-shutdown)
- [Troubleshooting](#troubleshooting)
- [Security Considerations](#security-considerations)
- [Architecture Summary](#architecture-summary)

---

# Description

**AsciiSocket** is a TCP server written in **C** using the **POSIX Sockets API**.

The server provides a lightweight, plain-text communication interface that allows TCP clients to establish connections, send commands, and receive responses.

The application is designed around a simple architecture:

```text
TCP Client
    │
    │ TCP
    ▼
┌───────────────────────┐
│     AsciiSocket       │
│                       │
│  Socket / Networking  │
│          │            │
│       accept()        │
│          │            │
│       fork()          │
│      /     \          │
│ Client   Client       │
│ Process  Process      │
│      │       │        │
│      ▼       ▼        │
│   CLI / Command       │
│      Processing        │
└───────────────────────┘
```

The server listens for incoming TCP connections on port:

```text
5050
```

The server can handle up to **10 simultaneous client connections**, with each connection being handled independently through a child process created using `fork()`.

---

# Architecture Overview

AsciiSocket is composed of several logical layers:

```text
┌─────────────────────────────────────┐
│              Client                 │
│        nc / ncat / TCP Client       │
└──────────────────┬──────────────────┘
                   │
                   │ TCP / Plain Text
                   ▼
┌─────────────────────────────────────┐
│           Network Layer             │
│                                     │
│ socket() → bind() → listen()        │
│                  │                  │
│               accept()              │
└──────────────────┬──────────────────┘
                   │
                   ▼
┌─────────────────────────────────────┐
│       Connection Management         │
│                                     │
│                 fork()              │
│              /          \           │
│        Client Process  Client       │
│                       Process       │
└──────────────────┬──────────────────┘
                   │
                   ▼
┌─────────────────────────────────────┐
│        Command Processing           │
│                                     │
│       CLI / Help / ASCII Art        │
└──────────────────┬──────────────────┘
                   │
                   ▼
┌─────────────────────────────────────┐
│             Response                │
│                                     │
│          send() → Client            │
└─────────────────────────────────────┘
```

The networking layer is responsible for establishing and maintaining TCP connections, while the application layer is responsible for interpreting commands and generating responses.

---

# Requirements

## Operating System

AsciiSocket relies on POSIX networking APIs and is primarily designed for Unix-like operating systems.

Recommended environments include:

- Linux
- Ubuntu
- Debian
- Other POSIX-compatible Unix-like systems

## Required Software

The following tools are required to build and run the server:

- GCC or another compatible C compiler.
- GNU Make.
- POSIX-compatible operating system.
- Standard C library.
- POSIX networking APIs.

Verify that GCC is installed:

```bash
gcc --version
```

Verify that Make is installed:

```bash
make --version
```

If either command is unavailable, install the required development tools using your operating system's package manager.

For Debian or Ubuntu:

```bash
sudo apt update
sudo apt install build-essential
```

---

# Project Structure

AsciiSocket follows a structured directory layout separating source code, build artifacts, configuration, documentation, logs, and deployment resources.

```text
asciisocket/
│
├── src/
│   └── *.c
│
├── include/
│   └── *.h
│
├── build/
│   └── Makefile
│
├── bin/
│   └── server
│
├── obj/
│   └── *.o
│
├── config/
│   └── configuration files
│
├── logs/
│   └── server logs
│
├── docker/
│   ├── Dockerfile
│   └── docker-compose.yaml
│
├── docs/
│   ├── clients_guide.md
│   └── server_guide.md
│
└── README.md
```

## Directory Responsibilities

### `src/`

Contains the C source code responsible for implementing the server.

Example:

```text
src/
├── server.c
├── client.c
├── commands.c
└── asciiart.c
```

---

### `include/`

Contains C header files used to expose function declarations, constants, structures, and shared definitions.

Example:

```text
include/
├── server.h
├── client.h
├── commands.h
└── asciiart.h
```

---

### `build/`

Contains build-related resources, primarily the `Makefile` and compilation scripts.

```text
build/
└── Makefile
```

---

### `bin/`

Contains compiled executable files.

Example:

```text
bin/
└── server
```

Compiled binaries should not normally be committed to version control.

---

### `obj/`

Contains intermediate object files generated during compilation.

Example:

```text
obj/
├── server.o
├── client.o
└── commands.o
```

Object files should not normally be committed to version control.

---

### `config/`

Contains application configuration, environment variables, and other runtime configuration resources.

Sensitive information must not be committed to the repository.

---

### `logs/`

Contains application logs generated during server execution.

Typical information may include:

- Server startup.
- Server shutdown.
- Client connections.
- Client disconnections.
- Received requests.
- Server responses.
- Errors.
- Runtime events.

The `logs/` directory should be excluded from version control.

---

### `docker/`

Contains resources required to containerize the application.

```text
docker/
├── Dockerfile
└── docker-compose.yaml
```

---

### `docs/`

Contains project documentation.

Example:

```text
docs/
├── clients_guide.md
└── server_guide.md
```

---

# TCP Server Architecture

AsciiSocket uses the standard TCP server lifecycle provided by the POSIX Sockets API.

The core networking functions are:

```c
socket()
bind()
listen()
accept()
recv()
send()
```

Each function has a specific responsibility in the server lifecycle.

---

## `socket()`

The `socket()` function creates the server's socket descriptor.

Conceptually:

```text
Application
     │
     ▼
 socket()
     │
     ▼
TCP Socket Descriptor
```

The socket is configured to use:

- IPv4 networking.
- TCP transport.
- Stream-oriented communication.

---

## `bind()`

The `bind()` function associates the socket with a local network address and port.

AsciiSocket uses:

```text
Port: 5050
Protocol: TCP
```

Conceptually:

```text
TCP Socket
     │
     ▼
 bind()
     │
     ▼
IP Address : 5050
```

---

## `listen()`

After binding the socket, `listen()` places it into a passive listening state.

The server can then wait for incoming connection requests.

```text
Client
   │
   │ Connection Request
   ▼
listen()
   │
   ▼
Connection Queue
```

---

## `accept()`

The `accept()` function retrieves an incoming connection from the listening socket.

When a client connects:

```text
Listening Socket
       │
       ▼
   accept()
       │
       ▼
Client Socket
```

The listening socket remains available to accept additional clients.

---

## `recv()`

The `recv()` function receives data sent by a connected client.

For example:

```text
Client
   │
   │ "help"
   ▼
 recv()
   │
   ▼
Server Command Processor
```

---

## `send()`

The `send()` function transmits data from the server back to the client.

For example:

```text
Server
   │
   │ ASCII Art Response
   ▼
 send()
   │
   ▼
Client
```

---

# Socket Lifecycle

The complete server socket lifecycle can be summarized as:

```text
socket()
   │
   ▼
bind()
   │
   ▼
listen()
   │
   ▼
accept()
   │
   ▼
fork()
   │
   ├───────────────┐
   ▼               ▼
Child Process   Parent Process
   │               │
   ▼               │
recv()             │
   │               │
   ▼               │
Process Command    │
   │               │
   ▼               │
send()             │
   │               │
   ▼               │
Close Client       │
   │               │
   ▼               │
Exit                │
                   │
                   └──► accept() next client
```

This architecture allows the main server process to continue accepting connections while individual child processes handle client communication.

---

# Concurrent Client Handling

AsciiSocket uses the POSIX `fork()` system call to handle multiple clients concurrently.

When a client connects, the server creates a child process:

```text
                    Parent
                      │
                   accept()
                      │
                   fork()
                  /      \
                 /        \
                ▼          ▼
             Parent       Child
                │           │
                │           ├── recv()
                │           ├── process command
                │           ├── send()
                │           └── close()
                │
                └── accept() next client
```

Each child process is responsible for communicating with its assigned client.

This prevents one client's interaction from blocking the server from accepting additional connections.

---

## Maximum Connections

The server is configured to support up to:

```text
10 simultaneous clients
```

Conceptually:

```text
                    AsciiSocket
                         │
        ┌────────────────┼────────────────┐
        │                │                │
     Client 1         Client 2         Client 3
        │                │                │
     Process 1        Process 2        Process 3
        │                │                │
       ...              ...              ...
        │                │                │
     Client 10
        │
     Process 10
```

The exact operating-system process limits may impose additional constraints, but the application-level design targets a maximum of 10 concurrent clients.

---

# Network Configuration

The default server configuration is:

| Parameter | Value |
|---|---|
| Protocol | TCP |
| IP Version | IPv4 |
| Port | `5050` |
| Maximum Clients | `10` |
| Communication | Plain Text |
| Concurrency Model | `fork()` |

The server must be reachable through the configured network interface.

For a local server:

```text
127.0.0.1:5050
```

For a remote deployment:

```text
SERVER_IP:5050
```

---

# Building the Server

The project uses **GNU Make** to automate compilation.

From the project directory, use the project's configured Makefile target.

For example:

```bash
make
```

A successful compilation should produce the server executable in:

```text
bin/
```

For example:

```text
bin/server
```

---

## Build Artifacts

During compilation, source files are converted into object files:

```text
src/server.c
      │
      ▼
obj/server.o
      │
      ▼
bin/server
```

The generated object files are stored in:

```text
obj/
```

The final executable is stored in:

```text
bin/
```

---

# Running the Server

After successfully compiling the application, execute the server binary.

For example:

```bash
./bin/server
```

When the server starts successfully, it should initialize the networking subsystem and begin listening for incoming connections.

Conceptually:

```text
[INFO] Initializing AsciiSocket...
[INFO] Creating TCP socket...
[INFO] Binding to port 5050...
[INFO] Server listening on port 5050
```

The exact output depends on the current implementation.

---

# Verifying the Listening Port

Before connecting a client, verify that the server is listening on TCP port `5050`.

On Linux:

```bash
ss -lnt
```

You should see an entry associated with port `5050`.

You can also inspect the process:

```bash
ss -lntp
```

Depending on the permissions of the current user, additional process information may be displayed.

---

# Connecting a Client

Once the server is running, a TCP client can connect to port `5050`.

Using Netcat on Linux:

```bash
nc SERVER_IP 5050
```

For a local server:

```bash
nc localhost 5050
```

Using Ncat on Windows:

```powershell
ncat SERVER_IP 5050
```

After connecting, the client can interact with the AsciiSocket CLI.

For detailed client instructions, see:

```text
docs/clients_guide.md
```

---

# Command-Line Interface

AsciiSocket provides a command-line interface over the TCP connection.

The CLI allows connected clients to interact with the server using plain-text commands.

The first command recommended for users is:

```text
help
```

The help system provides information about the available commands and ASCII art functionality.

---

# ASCII Art System

AsciiSocket provides a collection of ASCII art organized into categories.

The supported categories include:

## Animals

- Bats
- Bears
- Beavers
- Birds
- Bisons
- Camels
- Cats
- Cows
- Deer
- Dogs
- Dolphins
- Elephants
- Fish
- Frogs
- Horses
- Insects
- Monkeys
- Moose
- Rabbits
- Rhinos

## Buildings & Places

- Bridges
- Buildings
- Castles
- Churches
- Houses
- Temples

## Computers

- Notebooks
- Desktops
- Servers

## Food & Drinks

- Apples
- Bananas
- Beer
- Candies
- Coffee & Tea

## Nature

- Beaches
- Camping
- Clouds
- Deserts
- Islands
- Mountains
- Rain
- Snow
- Sun
- Waterfalls

## Vehicles

- Airplanes
- Bicycles
- Boats
- Buses
- Cars
- Navy
- Trucks

The ASCII art collection is based on material from:

```text
https://asciiart.eu/
```

---

# Help System

The server provides a built-in help reference accessible through the `help` command.

Example:

```text
> help
```

The help system should provide:

- Available commands.
- Command syntax.
- Available ASCII art categories.
- Available drawings.
- Usage examples.

The output is designed to be readable in terminal-based TCP clients such as Netcat and Ncat.

---

# Client Communication

AsciiSocket communicates using plain-text TCP.

The communication flow is:

```text
Client                         Server
  │                              │
  │──── TCP Connection ─────────►│
  │                              │
  │──────── "help" ─────────────►│
  │                              │
  │◄────── Help Response ────────│
  │                              │
  │──── ASCII Art Request ──────►│
  │                              │
  │◄────── ASCII Art ────────────│
  │                              │
  │──────── Disconnect ─────────►│
  │                              │
```

No HTTP request or response structure is required.

The server reads data from the TCP socket using `recv()` and sends responses using `send()`.

---

# Logging

AsciiSocket provides a logging mechanism to record relevant server and client activity.

Logs are stored under:

```text
logs/
```

Depending on the implementation, logs may contain information such as:

- Server startup.
- Server shutdown.
- Client connections.
- Client disconnections.
- Client IP addresses.
- Client requests.
- Server responses.
- Errors.
- Runtime events.

Example:

```text
[2026-08-21 14:30:15] [INFO] Server started
[2026-08-21 14:30:18] [INFO] Client connected
[2026-08-21 14:30:22] [INFO] Received command: help
[2026-08-21 14:30:22] [INFO] Response sent
```

The exact format depends on the implementation.

---

## Log Files and Git

Runtime logs should not be committed to version control.

The following directory should therefore be included in `.gitignore`:

```gitignore
logs/
```

This prevents generated runtime information from being accidentally committed to the repository.

---

# Configuration and Secrets

Application configuration files are stored under:

```text
config/
```

This directory can contain:

- Environment variables.
- Runtime configuration.
- Server settings.
- Credentials.
- API keys.
- Other sensitive configuration data.

Sensitive information must never be committed to the repository.

A typical `.gitignore` configuration should exclude sensitive environment files:

```gitignore
.env
config/.env
```

> [!WARNING]
> Never commit passwords, API keys, private keys, tokens, or other credentials to version control.

---

# Docker Deployment

AsciiSocket includes Docker resources under:

```text
docker/
```

The directory contains:

```text
docker/
├── Dockerfile
└── docker-compose.yaml
```

The `Dockerfile` defines how the application image is built.

The `docker-compose.yaml` defines how the containerized application is configured and executed.

A typical deployment workflow is:

```text
Source Code
     │
     ▼
Dockerfile
     │
     ▼
Docker Image
     │
     ▼
Docker Container
     │
     ▼
AsciiSocket Server
     │
     ▼
TCP :5050
```

Before deploying the container, ensure that the host environment allows incoming TCP connections on the configured port.

---

# Server Shutdown

The server should be terminated gracefully whenever possible.

If the application is running in the foreground, it can generally be interrupted using:

```text
Ctrl + C
```

When the server shuts down, it should release resources such as:

- Listening socket.
- Client socket descriptors.
- Log files.
- Child processes.

A clean shutdown helps prevent resource leaks and ensures that the server can be restarted reliably.

---

# Troubleshooting

## Server Fails to Start

If the executable cannot be started, verify that the build completed successfully:

```bash
make
```

Then check whether the binary exists:

```bash
ls -l bin/
```

You should see the compiled server executable.

---

## Port 5050 Already in Use

If the server cannot bind to port `5050`, another process may already be using it.

Check which process is listening:

```bash
sudo ss -lntp | grep :5050
```

You can then stop the conflicting process or configure AsciiSocket to use another available port, if supported by the application.

---

## Client Cannot Connect

First verify that the server is running:

```bash
ps aux | grep server
```

Then verify that it is listening:

```bash
ss -lnt
```

Look for:

```text
:5050
```

If the server is listening but remote clients cannot connect, check:

- Firewall configuration.
- Cloud security groups.
- Network ACLs.
- Routing.
- Server bind address.
- Port forwarding, if applicable.

---

## Client Connects but Receives No Response

If the TCP connection succeeds but commands do not receive a response:

1. Verify that the command is supported.
2. Run:

```text
help
```

3. Check the server logs.
4. Verify that the child process responsible for the connection is still running.
5. Check whether the server encountered an error while processing the request.

---

## Too Many Clients

AsciiSocket is designed to handle up to **10 simultaneous clients**.

If the maximum number of supported connections has been reached, additional clients may be rejected or remain pending depending on the current implementation.

Disconnect unused clients before attempting additional connections.

---

# Security Considerations

AsciiSocket currently uses plain TCP communication.

The application does not inherently encrypt the data transmitted between clients and the server.

Therefore:

- Do not transmit sensitive credentials through an unencrypted connection.
- Restrict access to the server using firewall rules when appropriate.
- Avoid exposing port `5050` publicly unless required.
- Use network security controls in cloud environments.
- Consider TLS for production environments where confidentiality and integrity are required.

The use of Netcat or Ncat does **not** provide encryption by itself.

---

# Architecture Summary

The complete AsciiSocket architecture can be summarized as follows:

```text
                         TCP Client
                       nc / ncat
                           │
                           │
                           │ TCP :5050
                           ▼
                  ┌─────────────────┐
                  │   TCP Socket    │
                  │    socket()     │
                  └────────┬────────┘
                           │
                           ▼
                  ┌─────────────────┐
                  │      bind()     │
                  │   IP : 5050     │
                  └────────┬────────┘
                           │
                           ▼
                  ┌─────────────────┐
                  │     listen()    │
                  │  Connection     │
                  │     Queue        │
                  └────────┬────────┘
                           │
                           ▼
                  ┌─────────────────┐
                  │     accept()    │
                  └────────┬────────┘
                           │
                           ▼
                       fork()
                      /      \
                     /        \
                    ▼          ▼
              Parent Process  Child Process
                    │              │
                    │              ├── recv()
                    │              │
                    │              ├── Parse Command
                    │              │
                    │              ├── Execute CLI
                    │              │
                    │              ├── Generate Response
                    │              │
                    │              ├── send()
                    │              │
                    │              └── close()
                    │
                    └──── accept() next client
```

The main server process is responsible for accepting new connections, while child processes handle individual client sessions.

This architecture provides a simple and extensible foundation for the AsciiSocket application while keeping the networking layer independent from the command-processing and ASCII art functionality.

---

# Quick Reference

| Configuration | Value |
|---|---|
| Application | AsciiSocket |
| Language | C |
| Network API | POSIX Sockets |
| Transport Protocol | TCP |
| IP Version | IPv4 |
| Default Port | `5050` |
| Maximum Clients | `10` |
| Concurrency | `fork()` |
| Communication | Plain Text |
| Build System | GNU Make |
| Containerization | Docker |
| Logs | `logs/` |
| Configuration | `config/` |
| Executable | `bin/` |
| Object Files | `obj/` |
| Documentation | `docs/` |

---

# Related Documentation

For instructions on connecting to and using the server from a client, see:

```text
docs/clients_guide.md
```

For a general overview of the project, installation instructions, and quick-start information, see:

```text
README.md
```