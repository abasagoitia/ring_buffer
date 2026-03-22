# Ring Buffer

This is a basic ring buffer implementation. Documentation coming soon

## Compiling

1. Create a virtual environment and activate it

```shell
python3 -m venv .venv && . .venv/bin/activate
```

2. Install Dependencies

```shell
pip install -r requirements.txt
```

3. Invoke build

```shell
invoke <build> [-d] [-t]
```

### Supported builds:

- build-all
  - Builds all supported architectures
- build-native
  - Builds native architecture
- build-x86-64
  - Builds x86_64 configuration
- clean
  - Removes build artifacts

### Supported options:

- -d / --debug
  - Build the project in debug mode
- -t / --test
  - Build the unittests (currently will only test debug build)

### Supported Architectures:

- x86_64
- native (linux only)

