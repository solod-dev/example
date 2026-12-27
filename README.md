# Solod by example

A hands-on introduction to [Solod](https://github.com/solod-dev/solod) — a high-level C library inspired by Go's stdlib.

This repo contains individual [examples](#examples) and small [apps](#apps) that show how to use the library.

## Setup

The library is not included in this repo. Download the release tarball (`solod-X.Y.Z.tar.gz`) and extract its `so/` directory into the repo root:

```sh
tar -xzf solod-X.Y.Z.tar.gz --strip-components=1 solod-X.Y.Z/so
```

Then run an example:

```sh
make run example=lib/strings
```

## Examples

[Built-ins](lib/builtin/main.c)
[Strings](lib/strings/main.c) •
[Slices](lib/slices/main.c) •

## Apps

...
