# Fractal Wallpaper Makefile
# "Makefile"
# M. Yamanaka
# email: myamanaka@live.com
# website: csmyamanaka.com
# license: MIT (See included "LICENSE" file for details)

FILES=fracwall.c juliamath.c config.c
FIOPPDIR=$(HOME)/.local/repos/fileiopp
FILEIOPP=$(FIOPPDIR)/fileiopp.o
OUT=FracWall

all: $(OUT)

$(OUT): $(FILES) $(FILEIOPP)
	gcc $^ -I$(FIOPPDIR) -o $@

clean:
	rm -f *.o $(OUT) *.bmp
