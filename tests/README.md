dd if=/dev/zero of=tiles.chr bs=8192 count=1
ca65 main.s -o main.o && ld65 main.o -C nes.cfg -o game.nes
