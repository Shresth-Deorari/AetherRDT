@echo off
echo Building RDT implementation...

if not exist build mkdir build
if not exist bin mkdir bin

echo Compiling source files...
cl /nologo /W3 /O2 /I include /c src\utils.c /Fo build\utils.obj
cl /nologo /W3 /O2 /I include /c src\packet.c /Fo build\packet.obj  
cl /nologo /W3 /O2 /I include /c src\socket_layer.c /Fo build\socket_layer.obj
cl /nologo /W3 /O2 /I include /c src\congestion_control.c /Fo build\congestion_control.obj
cl /nologo /W3 /O2 /I include /c src\event_loop.c /Fo build\event_loop.obj
cl /nologo /W3 /O2 /I include /c src\logger.c /Fo build\logger.obj
cl /nologo /W3 /O2 /I include /c src\rdt.c /Fo build\rdt.obj

echo Linking executables...
cl /nologo /W3 /O2 /I include build\*.obj tests\sender.c /Fe bin\sender.exe ws2_32.lib
cl /nologo /W3 /O2 /I include build\*.obj tests\receiver.c /Fe bin\receiver.exe ws2_32.lib

echo Build complete!
echo Run: bin\receiver.exe output.txt
echo Then: bin\sender.exe data\input_sample.txt 127.0.0.1