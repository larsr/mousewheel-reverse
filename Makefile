CC = clang
CFLAGS = -Wall -O2
FRAMEWORKS = -framework ApplicationServices
TARGET = mousewheel-reverse
PLIST = com.local.mousewheel-reverse.plist
INSTALL_BIN = /usr/local/bin/$(TARGET)
INSTALL_PLIST = $(HOME)/Library/LaunchAgents/$(PLIST)

$(TARGET): main.c
	$(CC) $(CFLAGS) $(FRAMEWORKS) -o $@ $<

clean:
	rm -f $(TARGET)

install: $(TARGET)
	mkdir -p /usr/local/bin
	cp $(TARGET) $(INSTALL_BIN)
	mkdir -p $(HOME)/Library/LaunchAgents
	cp $(PLIST) $(INSTALL_PLIST)
	launchctl bootout gui/$$(id -u) $(INSTALL_PLIST) 2>/dev/null || true
	launchctl bootstrap gui/$$(id -u) $(INSTALL_PLIST)
	@echo "Installed and started. Logs: /tmp/mousewheel-reverse.log"

uninstall:
	launchctl bootout gui/$$(id -u) $(INSTALL_PLIST) 2>/dev/null || true
	rm -f $(INSTALL_BIN) $(INSTALL_PLIST)
	@echo "Uninstalled."

PLIST_LOCAL = com.local.mousewheel-reverse-local.plist
INSTALL_BIN_LOCAL = $(HOME)/.local/bin/$(TARGET)

install-local: $(TARGET)
	mkdir -p $(HOME)/.local/bin
	cp $(TARGET) $(INSTALL_BIN_LOCAL)
	mkdir -p $(HOME)/Library/LaunchAgents
	sed 's|__HOME__|$(HOME)|g' $(PLIST_LOCAL) > $(INSTALL_PLIST)
	launchctl bootout gui/$$(id -u) $(INSTALL_PLIST) 2>/dev/null || true
	launchctl bootstrap gui/$$(id -u) $(INSTALL_PLIST)
	@echo "Installed and started. Logs: /tmp/mousewheel-reverse.log"

uninstall-local:
	launchctl bootout gui/$$(id -u) $(INSTALL_PLIST) 2>/dev/null || true
	rm -f $(INSTALL_BIN_LOCAL) $(INSTALL_PLIST)
	@echo "Uninstalled."

.PHONY: clean install uninstall install-local uninstall-local
