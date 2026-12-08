RFNAME=rules.loc
DEFEXT=.exe
CFLAGS=-DPCDOS=1
AFLAGS=-Dpcdos=1 -Dcc=0

unsrc= unix.o unixpr.o unixem.o
assrc= n32k.o cpuid.o serdrv.o

unix:  $(unsrc) $(assrc)
	ln -o unix.exe -t $(unsrc) $(assrc) -lc

rboot: rboot.o
    ln -o rboot.exe -t rboot.o -lc

dump32: dump32.o n32k.o cpuid.o
	ln -o dump32.com dump32.o n32k.o cpuid.o -lc

dump32.cmd: dump32.o n32k.o cpuid.o
	ln -o dump32.cmd dump32.o n32k.o cpuid.o -lc86 -lc86

chport: chport.o
	ln -o chport.exe chport.o -lc

