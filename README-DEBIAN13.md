I guess you made some bad choice. Now the game seg faults even when starting without any parameters.
Well, i finally took the time to test and made a documentation for Debian 13.
my final offer as additional documentation

still crahes. im out. My change did fix the problem.


# Portable Build Guide

This guide walks you through creating a portable build of **SyndWarsFX**.

# Preparation

Before you begin, make sure your system meets the _architecture_ and _dependency_ requirements outlined in the main `README.md`.

# Acquisition

To build and run the game, you need the source repository, additional downloadable assets, and the original game CD (or a digital image).

## Repository Code

Navigate to your workspace and clone the repository:

```
cd -- '<Your working directory>' ;  
  
git 'clone' --filter='blob:none' \  
    --branch 'master' --single-branch \  
    --recurse-submodules --shallow-submodules \  
    --verbose \  
    'https://github.com/swfans/syndwarsfx'  
    ;  
```

## Game Resources

The installation script extracts the base files from your CD or GOG image and automatically downloads the required additional resources:

```
cd -- './syndwarsfx/' ;  
  
'./util/install' \  
    -d '/dev/sr0' \  
    -f '/media/<USERNAME>/SYN WARS QA 9.0/' \  
    -t '/<Your portable game destination directory>/' \  
    -l 'eng' \  
    ;
```

# Configuration

Generate the build scripts and configure the 32-bit build environment:

```
autoreconf -fiv ;  
  
declare -x -- PKG_CONFIG_PATH='/usr/lib/i386-linux-gnu/pkgconfig' \  
              CFLAGS='-m32 -fno-PIC -fno-PIE -mno-direct-extern-access -std=gnu99 -fpermissive' \  
              CXXFLAGS='-m32 -fno-PIC -fno-PIE -mno-direct-extern-access -fpermissive' \  
              LDFLAGS='-m32 -fno-PIC -fno-PIE -no-pie -Wl,-z,notext -L/usr/lib/i386-linux-gnu' \  
              ;  
  
mkdir -- './release/' && cd -- './release/' ;  
  
'../configure' \  
    --disable-lb-wscreen-control \  
    --host='i686-linux-gnu' \  
    --with-data-path='.' \  
    ;  
```

# Compilation

Compile the source code and install the binaries into your portable destination folder :

```
make 'clean' && make --jobs="$( nproc )" V='1' ;  
  
make 'install' prefix='/<Absolute path of your portable game destination directory>/' ;
```

# Game Configuration

To enable widescreen/HD resolution, update your config.ini with the following settings.
(Tip: Press Super/Windows + Tab to release the mouse cursor from the game window.)

```
CD="D:\GAME\"
InstallDrive="C:\"
Language="English"
Intro="Max"
Anims="Max"
Sound="Max"
Levels="Max"
Data="Max"
Maps="Max"
DOS="Max"
MouseCapture="Always"
ResMenu="1600x900x8"
ResGameLo="640x480x8"
ResGameHi="1600x900x32"
```

# Play

Navigate to your portable game directory and start the executable:

```
cd -- '/<Your portable game directory>/' ;  
'./syndwarsfx' -g -H -q --windowed ;  
```

# Cheats

Looking for classic cheat codes? Search the web for "Syndicate Wars PC Cheats POOSLICE".





