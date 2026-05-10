*This project has been created as part of the 42 curriculum by hnemmass, iltellat, aalimous*

# ft_irc

## Description

`ft_irc` is a custom Internet Relay Chat (IRC) server developed in C++98.
The goal of this project is to understand network programming, TCP/IP communication and socket management by recreating the core behavior of a real IRC server.

The server handles multiple clients simultaneously using non-blocking I/O and a single `poll()`.

This project follows the IRC protocol basics and allows communication through a standard IRC client.

### Mandatory Features

* Multiple client handling without blocking
* Non-blocking sockets
* TCP/IP communication
* Authentication with password
* Nickname and username registration
* Channel creation and joining
* Private messaging between users
* Broadcasting messages inside channels
* Channel operators and permissions

### Implemented IRC Commands

#### User Commands

* `PASS`
* `NICK`
* `USER`
* `JOIN`
* `PRIVMSG`

#### Operator Commands

* `KICK`
* `INVITE`
* `TOPIC`
* `MODE`

### Supported Channel Modes

| Mode | Description                         |
| ---- | ----------------------------------- |
| `i`  | Invite-only channel                 |
| `t`  | Restrict TOPIC command to operators |
| `k`  | Channel password                    |
| `o`  | Give/remove operator privilege      |
| `l`  | User limit                          |

---

# Project Architecture

The server is based on an event-driven architecture using `poll()`.

## Main Components

### Server

Handles:

* Socket creation
* Polling loop
* Client connections
* Message dispatching

### Client

Stores:

* Authentication state
* Nickname
* Username
* Socket information
* Client buffers

### Channel

Manages:

* Connected users
* Operators
* Channel topic
* Channel modes
* Invitations

### Command Parser

Responsible for:

* Parsing IRC commands
* Validating arguments
* Executing command logic

---

# Instructions

## Requirements

* C++98 compiler
* Unix/Linux or macOS environment
* Make

## Compilation

```
make
```

Available Makefile rules:

```
make
make clean
make fclean
make re
```

---

## Execution

```bash
./ircserv <port> <password>
```

Example:

```bash
./ircserv 6667 password
```

### Arguments

| Argument   | Description                             |
| ---------- | --------------------------------------- |
| `port`     | Listening port                          |
| `password` | Password required for client connection |

---

# Using an IRC Client

You can connect using an IRC client such as:

* irssi

## Example Connection Settings

| Setting  | Value       |
| -------- | ----------- |
| Server   | `127.0.0.1` |
| Port     | `6667`      |
| Password | `password`  |

---

# Example Commands

## Authentication

```irc
PASS password
NICK user
USER user 0 * :realname
```

## Join a Channel

```irc
JOIN #1337
```

## Send a Message

```irc
PRIVMSG #1337 :Hello everyone
```

## Channel Operator Commands

```irc
KICK #1337 user
INVITE user #1337
TOPIC #1337 :New topic
MODE #1337 +i
```

---

# Technical Choices

## Non-blocking I/O

All sockets are configured in non-blocking mode to avoid server freezes and to handle multiple clients efficiently.

## Event Loop

The server uses a single `poll()` loop to:

* Accept new connections
* Receive client messages
* Send responses
* Monitor disconnections

## TCP/IP Communication

Communication between the server and IRC clients is done through TCP sockets.

## Packet Reconstruction

Because TCP packets may arrive fragmented, incoming data is buffered until a full IRC command ending with `\r\n` is received.

---

# Error Handling

The server handles:

* Invalid passwords
* Duplicate nicknames
* Invalid commands
* Client disconnections
* Channel permission errors

---

# Resources

## IRC Documentation

* RFC 1459 — Internet Relay Chat Protocol

## Useful Links

* [RFC 1459 — Internet Relay Chat Protocol](https://datatracker.ietf.org/doc/html/rfc1459)
* [irssi man page](https://irssi.org/)
* [socket(2) man page](https://man7.org/linux/man-pages/man2/socket.2.html)
* [poll(2) man page](https://man7.org/linux/man-pages/man2/poll.2.html)
* [recv(2) man page](https://man7.org/linux/man-pages/man2/recv.2.html)
* [send(2) man page](https://man7.org/linux/man-pages/man2/send.2.html)
* [netcat (nc)](https://linux.die.net/man/1/nc)


---

# AI Usage

AI tools were used during the project for:

* Understanding IRC protocol behavior
* Reviewing architecture ideas

All implementation decisions, debugging, testing, and final code were written and validated manually.

---

# Bonus Features

bonus implementations:

* IRC bot
* File transfer support
