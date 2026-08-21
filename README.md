# AsciiSocket

AsciiSocket is a lightweight TCP server written in **C** using the **POSIX Sockets API**. It provides a plain-text command-line interface that allows TCP clients to connect to the server, execute commands, and receive ASCII art and other server responses.

The project is designed to be simple to build and deploy, with support for both **native Linux execution** and **Docker-based deployment**.

---

## Features

- TCP server implemented in C.
- POSIX Sockets API.
- Supports up to **10 simultaneous clients**.
- Concurrent client handling using `fork()`.
- Plain-text TCP communication.
- Interactive command-line interface.
- Built-in `help` command.
- ASCII art categories and drawings.
- Server and client activity logging.
- GNU Make build system.
- Docker support.
- Ubuntu 24.04 based Docker image.

---

## Architecture

AsciiSocket follows a simple client-server architecture:

```text
                    TCP Connection
                         :5050
                           │
                           ▼
                ┌──────────────────┐
                │    TCP Client    │
                │                  │
                │  nc / ncat       │
                └────────┬─────────┘
                         │
                         ▼
                ┌──────────────────┐
                │   AsciiSocket    │
                │      Server      │
                └────────┬─────────┘
                         │
                      accept()
                         │
                       fork()
                    ┌────┴────┐
                    │         │
                    ▼         ▼
                Client 1   Client 2
                Process    Process
                    │         │
                    ▼         ▼
                   CLI       CLI
                    │         │
                    ▼         ▼
                 Response  Response
```

The server listens on TCP port `5050` and creates a child process for each accepted client connection.

---

# Requirements

You can run AsciiSocket either directly on a Linux system or inside a Docker container.

## Native Linux

The following software is required:

- GCC
- GNU Make
- Linux or another POSIX-compatible operating system

Check whether GCC is installed:

```bash
gcc --version
```

Check whether Make is installed:

```bash
make --version
```

On Ubuntu/Debian, both can be installed with:

```bash
sudo apt update
sudo apt install gcc make
```

## Docker

For containerized execution, install:

- Docker

Verify Docker:

```bash
docker --version
```
---


# Building the Software with Makefile

AsciiSocket uses **GNU Make** to compile the application.

The Makefile is located at:

```text
build/Makefile
```

Move into the build directory:

```bash
cd build
```

---

## Initial Setup

Before compiling the application for the first time, run:

```bash
make setup
```

The `setup` target creates the directories and files required by the application.

It creates:

```text
bin/
obj/
logs/
logs/server_trail.log
config/.env
```

The setup process is safe to run multiple times. Existing directories and files are not recreated unnecessarily.

---

## Compile the Server

After running the setup, compile the application:

```bash
make build
```

The Makefile compiles the following source files:

```text
src/server.c
src/server_functions.c
src/handle_client.c
src/handle_client_functions.c
```

Each source file is first compiled into an object file:

```text
src/server.c
        ↓
obj/server.o
```

The object files are then linked together to generate the final executable:

```text
bin/server
```

---

## Build from Scratch

For a new checkout, the complete build process is:

```bash
cd build
make setup
make build
```

After compilation, the server executable should be available at:

```text
bin/server
```

---

# Docker

AsciiSocket can also be built and executed using Docker.

The Dockerfile uses:

```dockerfile
FROM ubuntu:24.04
```

The image installs the required build tools:

```text
gcc
make
```

The application is placed inside the container at:

```text
/usr/local/asciisocket
```

The Docker image builds the application during the image creation process.

---

## Building the Docker Image

From the project root, build the image with:

```bash
docker build -t asciisocket -f docker/Dockerfile .
```

The command:

1. Uses Ubuntu 24.04 as the base image.
2. Installs GCC and Make.
3. Creates `/usr/local/asciisocket`.
4. Copies the Makefile.
5. Copies the header files.
6. Copies the C source files.
7. Runs `make setup`.
8. Runs `make build`.
9. Exposes TCP port `5050`.
10. Configures the server as the container's default process.

---

## Running the Docker Container

After building the image, run:

```bash
docker run --name [CONTAINER_NAME] -p 5050:5050 asciisocket
```

The port mapping:

```text
5050:5050
```

maps:

```text
Host TCP 5050
      │
      ▼
Container TCP 5050
```

The server will then be accessible through:

```text
localhost:5050
```

---

# Docker Container Management

List running containers:

```bash
docker ps
```

Example:

```text
CONTAINER ID   IMAGE         PORTS
xxxxxxxxxxxx   asciisocket   0.0.0.0:5050->5050/tcp
```

Stop the server:

```bash
docker stop <container_id>
```

Start an existing container:

```bash
docker start <container_id>
```

View container logs:

```bash
docker logs <container_id>
```

Follow the logs in real time:

```bash
docker logs -f <container_id>
```

Remove a stopped container:

```bash
docker rm <container_id>
```


# Documentation

Additional documentation is available in the `docs/` directory.

## Client Guide

The client guide explains how users can connect to AsciiSocket using supported TCP clients such as Netcat and Ncat.

```text
docs/clients_guide.md
```

## Server Guide

The server guide provides a more detailed explanation of the server architecture, networking implementation, concurrency model, configuration, logging, and troubleshooting.

```text
docs/server_guide.md
```

---

# Technology Stack

| Component | Technology |
|---|---|
| Programming Language | C |
| Network API | POSIX Sockets |
| Transport Protocol | TCP |
| Concurrency | `fork()` |
| Compiler | GCC |
| Build System | GNU Make |
| Base Docker Image | Ubuntu 24.04 |
| Containerization | Docker |
| Client — Linux | Netcat |
| Client — Windows | Ncat |
| Communication Format | Plain Text |

---

# Project Status

AsciiSocket currently provides:

- TCP server infrastructure.
- TCP client connections.
- Concurrent client handling.
- Support for up to 10 simultaneous clients.
- Plain-text communication.
- Interactive CLI.
- ASCII art commands.
- Built-in help system.
- Server logging.
- Native Linux build support.
- Docker-based deployment.
