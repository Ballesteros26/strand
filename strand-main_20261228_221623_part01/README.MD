# How To Build


## Windows

### Prerequisites

Use gcc to build (see also):
http://www.msys2.org/ and https://www.msys2.org/#installation

* download
`msys2-x86_64_*.exe`

* install to (eg)
`d:\msys64`

* run shell
`d:\msys64\mingw64`

* update
`pacman -Syu`
close shell, run again
`pacman -Su`

* install tools
```
pacman -S --needed base-devel mingw-w64-x86_64-toolchain
pacman -S --needed ctags vim zip unzip git make
```

* change PATH
```
d:\msys64\usr\bin
d:\msys64\mingw64\bin
```

Changing the path means you can close the MSYS shell and work in a Windows shell. Alternatively you can work in the MSYS shell and not have to change the `PATH`.

### Building

Working from the top level `strands` directory;

```
make WINDOWS=1
```

This will build the `strands` command line program. This is still needed for building the GUI version.

Then build the `imgui` version.

```
cd imgui
make WINDOWS=1
```

This should build `imgui\game.exe` putting the objects in `imgui\obj`


## Linux

### Prerequisites

These instructions are for Ubuntu.

Make sure you have a build environment:

sudo apt-get update
sudo apt-get install build-essential
sudo apt-get install libx11-dev
sudo apt-get install libxi-dev
sudo apt-get install libxcursor-dev
sudo apt-get install libgl-dev
sudo apt-get install libasound2-dev

### Building

Working from the top level `strands` directory;

```
make LINUX=1
```

This will build the `strands` command line program. This is still needed for building the GUI version.

Then build the `imgui` version.

```
cd imgui
make LINUX=1
```

This should build `imgui/game` putting the objects in `imgui/obj`

## Web build on Windows

### Prerequisites

Install emscripten

see https://emscripten.org/docs/getting_started/downloads.html

example:

```
d:\
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
emsdk install latest
emsdk activate latest
emsdk_env.bat
```

Add to PATH:
`d:\emsdk\upstream\emscripten;d:\emsdk\upstream\emscripten\tools`

Check version:
`emcc -v`

### Building

First build `strands.exe` normally (ie not with emscripten)

```
cd strands
make WINDOWS=1
```

Then build `imgui` with emscripen;

the default make is for web;

```
cd imgui
make
```

### Building Civetweb

There is a Windows `.exe` already in `strands\sdk\bin`, but to build is easy;

from the top:

```
cd strands\tools\civetweb\src`
bash b.sh
push.bat
```

This will copy a new `civetweb.exe` into `sdk\bin`.



## How to rebuild

For minor changes:

```
cd strands
del obj\strands.o
make WINDOWS=1
cd imgui
del obj\main.o obj\kl.o
make WINDOWS=1
```

For big changes:

```
cd strands
make WINDOWS=1 clean all
cd imgui
make WINDOWS=1 clean all
```

## Running

### Web Version

Note: this requires `civetweb.exe` which is assumed to be in `sdk\bin`.

`cd strands\sdk\games\picton`

edit `goweb.bat` and change `STR=` to the location of your strands build.

run `goweb.bat`

Notes:

The web version will start a browser and run the game. Browsers like to cache the WASM from last time. So you should close the browser between builds otherwise you won't necessarily be running the right code!

The `web` directory created by `goweb.bat` contains a deployable version of the game. This can be copied as is to a web server and run remotely.

Note: when deploying to a remote server, it is advised to encrypt the media. This prevents nosy-parkers from _cheating_ by directly fetching the URLs of the pictures.

For example, use the `gowebe.bat` script. (adjust top dirs in script first).

`gowebe.bat` requires the `keypatch.exe` tool located in `tools/keypatch`. This is easy to build.











































