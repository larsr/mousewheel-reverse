# mousewheel-reverse

Reverse mouse scroll wheel direction on macOS without affecting trackpad scrolling.

macOS has a single "natural scrolling" toggle that applies to both trackpad and mouse.
This tool reverses only the mouse wheel by intercepting scroll events via `CGEventTap`
and flipping discrete (mouse) events while passing continuous (trackpad) events through
unchanged.

Derived from [Scroll Reverser](https://github.com/pilotmoon/Scroll-Reverser) (Apache 2.0).

## Build

```
make
```

## Run manually

```
./mousewheel-reverse
```

Press Ctrl-C to stop. Scrolling reverts to normal immediately.

## Install as a login service

```
make install
```

This copies the binary to `/usr/local/bin/` and installs a launchd agent that starts
automatically when you log in. The service restarts itself if it crashes.

## Uninstall

```
make uninstall
```

## Accessibility permissions

On first run, macOS will block the event tap. You need to grant access in:

**System Settings > Privacy & Security > Accessibility**

Add either the `mousewheel-reverse` binary or your terminal app (if running manually).

## Logs

When running as a service, output goes to `/tmp/mousewheel-reverse.log`.
