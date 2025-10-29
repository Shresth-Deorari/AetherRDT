# Windows Build Instructions

## Prerequisites
- Visual Studio Build Tools or Visual Studio Community
- Windows SDK

## Build Steps

### Option 1: Using Visual Studio Developer Command Prompt
```cmd
cd RdtOverUDP_v2
build.bat
```

### Option 2: Manual Compilation
```cmd
mkdir build bin

# Compile library
cl /W3 /O2 /I include /c src\*.c /Fo build\

# Build executables  
cl /W3 /O2 /I include build\*.obj tests\sender.c /Fe bin\sender.exe ws2_32.lib
cl /W3 /O2 /I include build\*.obj tests\receiver.c /Fe bin\receiver.exe ws2_32.lib
```

## Running Tests
```cmd
# Terminal 1
bin\receiver.exe data\output.txt

# Terminal 2  
bin\sender.exe data\input_sample.txt 127.0.0.1
```

## Notes
- Uses Winsock2 for networking (ws2_32.lib)
- Event loop uses select() instead of epoll on Windows
- Performance characteristics may differ from Linux epoll implementation