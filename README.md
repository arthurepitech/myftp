# myFTP

An FTP server in C, following a subset of RFC 959. It serves a home directory to anonymous
users and handles several clients at once.

The goal of the project was to write a real network server from sockets up: connection
handling, a text protocol, authentication and per client state.

## Features

- Several clients at once with `select()`, on a single thread.
- Anonymous login (`USER Anonymous`, empty `PASS`).
- Commands: `USER`, `PASS`, `CWD`, `CDUP`, `PWD`, `NOOP`, `HELP`, `QUIT`.
- Standard FTP reply codes.

## Build

Requirements: `gcc`, `make`, Linux.

```bash
make            # builds ./myftp
```

## Usage

```bash
./myftp 2121 /tmp/ftp-home
```

Then connect with any client, for example `nc localhost 2121` or `ftp localhost 2121`.

## Tests

```bash
make tests_run  # unit tests with Criterion
make gcovr      # coverage report
```

## About

Epitech project (network programming module, 2024), written alone.
