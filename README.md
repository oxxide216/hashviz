# Hash Visualization library and CLI tool

This is a very simple single-header library and a CLI tool for visualizing hashes (actually, any values).

## Quick start

hashviz uses [my custom build system](https://github.com/oxxide216/nsb).

```shell
cc -o hashviz -I. cli/main.c -lm
./hashviz
```

## References

These are the things that inspired me to make this.

- https://www.youtube.com/watch?v=3D_h2RE0o0E&t=3790s
- https://netsec.ethz.ch/publications/papers/validation.pdf
