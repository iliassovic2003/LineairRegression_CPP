# Installation Guide

This project requires two external dependencies for the `plot` program:
- **gnuplot** — the plotting engine (with x11 interactive terminal)
- **Boost** — three libraries used by `gnuplot-iostream` (`iostreams`, `system`, `filesystem`)

`train` and `predict` have zero external dependencies.

> **Note:** This guide assumes you do not have `sudo` access.
> Everything installs into your home directory.

---

## Prerequisites check

Before starting, verify you have the required tools:

```bash
# C++17 compiler
clang++ --version || g++ --version

# build tools
make --version
curl --version

# x11 headers (required for gnuplot interactive terminal)
ls /usr/include/X11/Xlib.h && echo "x11 headers OK"

# x11 pkg-config
pkg-config --exists x11 && echo "x11 found"
```

If `x11 headers` is missing, the gnuplot interactive terminal cannot be built.
Contact your system administrator.

---

## 1 — Install gnuplot

### Why from source?

Package managers like `apt` often install gnuplot without interactive terminals
(`qt`, `x11`, `wxt`). Building from source ensures the `x11` terminal is included,
which is required to display live plot windows.

### Steps

```bash
# download gnuplot 6.0.4 (latest stable, June 2025)
curl -L "https://sourceforge.net/projects/gnuplot/files/gnuplot/6.0.4/gnuplot-6.0.4.tar.gz/download" \
     -o gnuplot-6.0.4.tar.gz

# extract
tar -xzf gnuplot-6.0.4.tar.gz
cd gnuplot-6.0.4

# configure — installs to ~/.local, enables x11 interactive terminal
./configure --prefix="$HOME/.local" \
            --with-x \
            --without-cairo \
            --without-latex \
            --without-readline \
            CFLAGS="-std=gnu17"

# build and install
make -j$(nproc)
make install
```

### Add to PATH

```bash
echo 'export PATH="$HOME/.local/bin:$PATH"' >> ~/.zshrc
source ~/.zshrc
```

If you use bash:
```bash
echo 'export PATH="$HOME/.local/bin:$PATH"' >> ~/.bashrc
source ~/.bashrc
```

### Verify

```bash
gnuplot --version
# expected: gnuplot 6.0 patchlevel 4

gnuplot -e "set terminal" 2>&1 | grep x11
# expected: x11  X11 Window System interactive terminal
```

### Cleanup

```bash
cd ..
rm -rf gnuplot-6.0.4 gnuplot-6.0.4.tar.gz
```

---

## 2 — Install Boost

Only three Boost libraries are needed: `iostreams`, `system`, `filesystem`.
Building only these keeps the install under 2 minutes and uses minimal disk space.

### Choose your install prefix

Pick any directory you have write access to. The default used in the Makefile is
`$HOME/boost_local`. If you want a different path, update `BOOST_DIR` in the
`Makefile` to match:

```makefile
BOOST_DIR = $(HOME)/boost_local   # default
# or any path you prefer:
BOOST_DIR = /path/of/your/choice/boost_local
```

### Steps

```bash
# download Boost 1.88.0
curl -L "https://archives.boost.io/release/1.88.0/source/boost_1_88_0.tar.gz" \
     -o boost_1_88_0.tar.gz

# extract
tar -xzf boost_1_88_0.tar.gz
cd boost_1_88_0

# bootstrap — only the 3 libraries needed
# replace $HOME/boost_local with your chosen prefix if different
./bootstrap.sh \
    --prefix="$HOME/boost_local" \
    --with-libraries=iostreams,system,filesystem

# build and install
./b2 install \
    --prefix="$HOME/boost_local" \
    --with-iostreams \
    --with-system \
    --with-filesystem \
    link=shared \
    threading=multi \
    -j$(nproc)
```

### If the build fails with a zlib/bzip2 error

```bash
./b2 install \
    --prefix="$HOME/boost_local" \
    --with-iostreams \
    --with-system \
    --with-filesystem \
    link=shared \
    threading=multi \
    -j$(nproc) \
    -sNO_BZIP2=1 \
    -sNO_ZLIB=1
```

### Verify

```bash
ls $HOME/boost_local/lib/libboost_iostreams*
ls $HOME/boost_local/lib/libboost_system*
ls $HOME/boost_local/lib/libboost_filesystem*
```

All three should return a `.so` file path.

### Cleanup

```bash
cd ..
rm -rf boost_1_88_0 boost_1_88_0.tar.gz
```

---

## 3 — Update the Makefile

Open the `Makefile` and set `BOOST_DIR` to wherever you installed Boost:

```makefile
BOOST_DIR = $(HOME)/boost_local
```

---

## 4 — Build the project

```bash
make
```

Expected output:

```
✓ gnuplot found
...
Usage:
  ./train    - Train the model with data.csv
  ./predict  - Predict car prices using trained model
  ./plot     - Visualize data and regression line
```

---

## Troubleshooting

### `cannot find -lboost_iostreams`

`BOOST_DIR` in the Makefile does not match where Boost was installed.
Run `ls $HOME/boost_local/lib/` and update `BOOST_DIR` accordingly.

### `WARNING: Plotting with 'unknown' terminal`

gnuplot was installed without the x11 terminal — likely installed via a package
manager. Reinstall it from source following step 1, then verify with:
```bash
gnuplot -e "set terminal" 2>&1 | grep x11
```

### `zsh: command not found: gnuplot`

`~/.local/bin` is not in your `PATH`. Re-run the PATH export step and
reload your shell with `source ~/.zshrc`.

### gcc 15 build error on gnuplot

Recent versions of gcc default to `-std=c23` which breaks the gnuplot configure
script. The `CFLAGS="-std=gnu17"` flag in step 1 fixes this. Make sure it is
present in your configure command.

---

## Summary

| Dependency | Version | Default install prefix | Approx. time |
|------------|---------|------------------------|--------------|
| gnuplot    | 6.0.4   | `~/.local`             | ~3 min       |
| Boost      | 1.88.0  | `~/boost_local`        | ~2 min       |