CC = clang
CFLAGS = -Wall -O2
FRAMEWORKS = -framework ApplicationServices
TARGET = mousewheel-reverse

$(TARGET): main.c
	$(CC) $(CFLAGS) $(FRAMEWORKS) -o $@ $<

clean:
	rm -f $(TARGET)

install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

.PHONY: clean install
