# TCP Client Guide

This guide explains how to connect to and interact with an **AsciiSocket** server using supported TCP client applications on Linux and Windows.

## Table of Contents

- [Description](#description)
- [Supported Clients](#supported-clients)
- [Server Requirements](#server-requirements)
- [Linux Users](#linux-users)
  - [Netcat](#netcat)
  - [Installation](#installation)
  - [Connecting to the Server](#connecting-to-the-server)
- [Windows Users](#windows-users)
  - [Ncat](#ncat)
  - [Installation](#installation-1)
  - [Connecting to the Server](#connecting-to-the-server-1)
- [Interacting with AsciiSocket](#interacting-with-asciisocket)
- [Connection Examples](#connection-examples)
- [Testing Connectivity](#testing-connectivity)
- [Troubleshooting](#troubleshooting)
- [Security Considerations](#security-considerations)
- [Client Compatibility](#client-compatibility)
- [Quick Reference](#quick-reference)

---

## Description

**AsciiSocket** is a TCP server written in C using the **POSIX Sockets API**. The server provides an interactive command-line interface that allows clients to establish a TCP connection, send plain-text commands, and receive responses directly through the connection.

AsciiSocket does not require a dedicated or proprietary client application. Any TCP client capable of establishing a connection and transmitting plain-text data can potentially communicate with the server.

The officially recommended and tested clients are:

- **Linux:** Netcat (`nc`)
- **Windows:** Ncat (`ncat`)

Communication between the client and server follows a simple model:

1. The client establishes a TCP connection with the server.
2. The client sends a command as plain text.
3. The server receives and processes the command.
4. The server sends a response to the client.
5. The client displays the response in the terminal.

> [!NOTE]
> AsciiSocket uses a raw TCP connection and plain-text communication. It does not use HTTP, SSH, Telnet, or another higher-level application protocol.

---

## Supported Clients

The following clients are officially recommended:

| Operating System | Recommended Client | Command |
|---|---|---|
| Linux | Netcat | `nc` |
| Windows | Ncat | `ncat` |

Other TCP clients may also work if they support plain-text TCP communication.

---

## Server Requirements

Before attempting to connect, make sure you have the following information:

- The server's **IP address** or **domain name**.
- The TCP port on which AsciiSocket is listening.
- Network access to the server.

By default, AsciiSocket listens on TCP port:

```text
5050
```

The general connection format is:

```text
CLIENT <-------- TCP --------> SERVER:5050
```

For example:

```text
nc SERVER_HOST 5050
```

Replace `SERVER_HOST` with the server's IP address or domain name.

---

# Linux Users

## Netcat

For Linux systems, the recommended and tested client is **Netcat**, commonly available through the `nc` command.

Netcat is a networking utility that can read from and write to network connections using TCP or UDP. Because AsciiSocket communicates through a plain TCP connection, Netcat can be used directly from the terminal without requiring additional client-side configuration.

---

## Installation

### Debian and Ubuntu

Install Netcat with:

```bash
sudo apt update
sudo apt install netcat-openbsd
```

After installation, verify that the command is available:

```bash
nc --version
```

You can also check the location of the executable:

```bash
which nc
```

Expected output:

```text
/usr/bin/nc
```

### Fedora, RHEL, and CentOS

Depending on the distribution version, Netcat can be installed using:

```bash
sudo dnf install nmap-ncat
```

After installation:

```bash
nc --version
```

---

## Connecting to the Server

The general syntax for Netcat is:

```bash
nc [options] [host] [port]
```

Where:

- `options` are optional flags that modify Netcat's behavior.
- `host` is the destination IP address or domain name.
- `port` is the TCP port on which the server is listening.

### Example

To connect to an AsciiSocket server:

```bash
nc 192.0.2.10 5050
```

For a server running on the same machine:

```bash
nc localhost 5050
```

Alternatively:

```bash
nc 127.0.0.1 5050
```

After the connection is established, you can enter commands directly into the terminal.

---

# Windows Users

## Ncat

For Windows systems, the recommended and tested client is **Ncat**, available through the `ncat` command.

Ncat is a networking utility distributed as part of the Nmap project. It provides functionality similar to Netcat and allows users to establish TCP connections directly from Command Prompt or PowerShell.

---

## Installation

Ncat is included with the Nmap package.

After installing Nmap, open **Command Prompt** or **PowerShell** and verify the installation:

```powershell
ncat --version
```

You can also check whether Windows can locate the executable:

```powershell
where ncat
```

If the command is not recognized, make sure the Nmap installation directory is included in the system `PATH`.

---

## Connecting to the Server

The general Ncat syntax is:

```powershell
ncat [options] [host] [port]
```

Where:

- `options` are optional flags.
- `host` is the destination IP address or domain name.
- `port` is the TCP port used by AsciiSocket.

### Example

To connect to a remote server:

```powershell
ncat 192.0.2.10 5050
```

To connect to a locally running server:

```powershell
ncat localhost 5050
```

Alternatively:

```powershell
ncat 127.0.0.1 5050
```

Once connected, commands can be entered directly into the terminal.

---

# Interacting with AsciiSocket

After successfully establishing a connection, the client can interact with the AsciiSocket command-line interface.

The recommended first command is:

```text
help
```

The `help` command displays information about the commands supported by the server and provides guidance on how to use them.

Example:

```text
> help
```

The exact commands available depend on the version and configuration of the AsciiSocket server.

Clients can use the help system to discover:

- Available commands.
- Command syntax.
- Available ASCII art categories.
- Available ASCII art drawings.
- Examples of valid requests.

For example, depending on the implemented command syntax, a request may look similar to:

```text
> asciiart cats
```

The server processes the request and sends the corresponding ASCII art back through the TCP connection.

Example response:

```text
 /\_/\
( o.o )
 > ^ <
```

> [!NOTE]
> The available commands and exact command syntax depend on the AsciiSocket server version. Use the built-in `help` command as the primary reference for supported functionality.

---

# Connection Examples

## Linux

Connect to a remote server:

```bash
nc 192.0.2.10 5050
```

Connect using a domain name:

```bash
nc asciisocket.example.com 5050
```

Connect to a local server:

```bash
nc localhost 5050
```

---

## Windows

Connect to a remote server:

```powershell
ncat 192.0.2.10 5050
```

Connect using a domain name:

```powershell
ncat asciisocket.example.com 5050
```

Connect to a local server:

```powershell
ncat localhost 5050
```

---

# Testing Connectivity

Before attempting to interact with the server, you can test whether TCP port `5050` is reachable.

## Linux

Use the following command:

```bash
nc -zv SERVER_HOST 5050
```

Example:

```bash
nc -zv 192.0.2.10 5050
```

The `-z` option performs a connection test without sending application data, while `-v` enables verbose output.

A successful result indicates that the target port is reachable.

You can also inspect TCP sockets on the server:

```bash
ss -lnt
```

Look for a process listening on port `5050`.

---

## Windows

Use Ncat to test the connection:

```powershell
ncat -zv SERVER_HOST 5050
```

Example:

```powershell
ncat -zv 192.0.2.10 5050
```

A successful connection indicates that the server is reachable and accepting TCP connections on the specified port.

---

# Troubleshooting

## Connection Refused

If the client displays an error similar to:

```text
Connection refused
```

the target server is reachable, but no application is currently accepting connections on the specified port.

Verify the following:

- The AsciiSocket server is running.
- The server is listening on TCP port `5050`.
- The correct server address was provided.
- The server is bound to the correct network interface.
- Local firewall rules allow the connection.

---

## Connection Timeout

If the connection attempt times out, verify the network path between the client and server.

Check:

- Internet or local network connectivity.
- The server's IP address or domain name.
- Firewall rules.
- Cloud security groups, when applicable.
- Network access control rules.
- Whether TCP port `5050` is publicly or privately accessible as required.

---

## Command Produces No Response

If the connection is successful but the server does not respond to a command:

1. Verify that the command is supported.
2. Run the following command:

```text
help
```

3. Verify the command syntax.
4. Confirm that the server process is still running.
5. Check the server logs for errors.
6. Disconnect and establish a new connection.

---

## Command Not Found

If the operating system reports that `nc` or `ncat` is not recognized, verify that the client application is installed.

### Linux

Check:

```bash
which nc
```

If no path is returned, install Netcat using your distribution's package manager.

### Windows

Check:

```powershell
where ncat
```

If Windows cannot locate the executable, verify the Nmap installation and ensure its directory is available in the system `PATH`.

---

# Security Considerations

AsciiSocket currently communicates using **plain-text TCP**.

This means that data transmitted between the client and server may be visible to systems capable of monitoring the network traffic.

For this reason:

- Do not transmit passwords or sensitive information over an unencrypted connection.
- Avoid exposing the service publicly without appropriate network controls.
- Use firewalls or security groups to restrict access when appropriate.
- Consider implementing or adding a TLS-based transport layer for production environments requiring encrypted communication.

> [!WARNING]
> Netcat and Ncat do not automatically encrypt a standard TCP connection. The security of the connection depends on the transport configuration implemented by the server and surrounding infrastructure.

---

# Client Compatibility

AsciiSocket is designed around standard TCP communication and does not require a proprietary client implementation.

The following compatibility table describes the currently supported and expected environments:

| Operating System | Client | Status |
|---|---|---|
| Linux | `nc` / Netcat | Recommended and Tested |
| Windows | `ncat` / Ncat | Recommended and Tested |
| macOS | `nc` / Netcat | Expected to Work |
| Other Unix-like Systems | `nc` / Netcat | Expected to Work |
| Other TCP Clients | Any compatible client | Not Officially Tested |

Other TCP clients may work as long as they can:

1. Establish a TCP connection.
2. Send plain-text data.
3. Receive and display plain-text responses.

However, `nc` on Linux and `ncat` on Windows are the officially recommended clients.

---

# Quick Reference

## Linux

Connect to the server:

```bash
nc SERVER_HOST 5050
```

Connect to a local server:

```bash
nc localhost 5050
```

Test connectivity:

```bash
nc -zv SERVER_HOST 5050
```

---

## Windows

Connect to the server:

```powershell
ncat SERVER_HOST 5050
```

Connect to a local server:

```powershell
ncat localhost 5050
```

Test connectivity:

```powershell
ncat -zv SERVER_HOST 5050
```

---

## AsciiSocket

Display the available commands:

```text
help
```

Default server port:

```text
5050
```

Communication type:

```text
TCP
```

Data format:

```text
Plain Text / ASCII
```

---

# Summary

AsciiSocket uses a simple TCP communication model that allows users to connect through standard networking utilities without requiring a dedicated client application.

The recommended clients are:

- **Linux:** `nc` (Netcat)
- **Windows:** `ncat` (Ncat)

To connect, use the server's IP address or domain name together with TCP port `5050`.

For example:

```bash
nc SERVER_HOST 5050
```

Or on Windows:

```powershell
ncat SERVER_HOST 5050
```

After connecting, use the following command to explore the functionality provided by the server:

```text
help
```

All communication is currently performed through a plain-text TCP connection. Avoid transmitting sensitive information unless an appropriate encryption layer has been implemented.