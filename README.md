# TinyMouse

Youtube tutorial: [https://www.youtube.com/watch?v=BoBk4HEZj6w](url)

A PlatformIO firmware for the WEMOS LOLIN S2 Mini that presents itself to Windows as a standard USB HID mouse.

## Behavior
- Moves the mouse in a random direction for 200 pixels.
- Waits a random interval between 10 and 30 seconds before the next movement.
- Uses the built-in button to pause and resume movement.
- Blinks the onboard LED once per second while active, and turns it off when paused.

## Build and upload
```bash
pio run
pio run -t upload
```

## Notes
- The firmware uses the standard USB HID mouse class, so Windows should enumerate it as a generic HID mouse without extra drivers.
- The button is mapped to GPIO 0 and the onboard LED to GPIO 15, which matches the common WEMOS LOLIN S2 Mini layout.
