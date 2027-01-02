# Solod by example

A hands-on introduction to [Solod](https://github.com/solod-dev/solod) — a batteries-included C library inspired by Go's stdlib.

This repo contains individual [examples](#examples) and small [apps](#apps) that show how to use the library.

## Examples

[Built-ins](lib/builtin/main.c) •
[Strings](lib/strings/main.c) •
[Slices](lib/slices/main.c) •
[Maps](lib/maps/main.c) •
[Memory](lib/memory/main.c) •
[Time](lib/time/main.c) •
[Unix time](lib/time-unix/main.c) •
[Time format](lib/time-format/main.c) •
[Random numbers](lib/rand/main.c) •
[Number parsing](lib/strconv/main.c) •
[Sorting](lib/sort/main.c) •
[Custom sort](lib/sort-func/main.c) •
[JSON](lib/json/main.c) •
[SHA hashes](lib/sha/main.c) •
[Threads](lib/threads/main.c) •
[Wait groups](lib/wait-groups/main.c) •
[Worker pools](lib/worker-pools/main.c) •
[Mutexes](lib/mutexes/main.c) •
[Testing](lib/test/main.c) •
[Benchmarking](lib/bench/main.c) •
[Reading files](lib/file-read/main.c) •
[Writing files](lib/file-write/main.c) •
[Scanning](lib/scan/main.c) •
[File paths](lib/file-paths/main.c) •
[Directories](lib/file-dirs/main.c) •
[Temp files](lib/file-temp/main.c) •
[Command line](lib/flags/main.c) •
[Env variables](lib/env/main.c) •
[Logging](lib/logging/main.c) •
[TCP server](lib/net/main.c)

## Apps

Coreutils:
[cat](apps/cat/main.c),
[head](apps/head/main.c),
[uniq](apps/uniq/main.c),
[wc](apps/wc/main.c)

[Count word frequencies](apps/wordfreq/main.c)

[Key-value store](apps/kvstore/main.c) backed by SQLite

[Reverse lines in file](apps/reverse/main.c)

## Setup

The library is not included in this repo. Download the [release tarball](https://github.com/solod-dev/solod/releases/latest) (`solod-X.Y.Z.tar.gz`) and extract its `so/` directory into the repo root:

```sh
curl -LO "https://github.com/solod-dev/solod/releases/download/v0.5.0/solod-0.5.0.tar.gz"
tar -xzf solod-0.5.0.tar.gz --strip-components=1 solod-0.5.0/so
```

Then run an example:

```sh
make run example=lib/strings
```

Partially based on [Go by Example](https://gobyexample.com/) by Mark McGranaghan, licensed under [CC BY 3.0](https://creativecommons.org/licenses/by/3.0/).
