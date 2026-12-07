# DinoRun

<img width="1920" height="1081" alt="2026-12-07 19 42 25" src="https://github.com/user-attachments/assets/f5ccc437-8975-4588-9824-4ba93f1853d8" />

This is an implementation of Chrome's "dino runner"
		https://chromedino.com/
and my first attempt at programming for the Arduboy.
    https://arduboy.com/

The project borrows heavily from Filmote's tutorial in Arduboy Magazine (vol 10):
	https://issuu.com/arduboymag/docs/arduboy_20magazine_20volume_2010
Most notably the bitmaps and the pixel-based collision test. Thanks Filmote!

## Building

Needs the [Arduboy board package](https://github.com/arduboy/board-support), the Arduboy2 library and C++17. With [arduino-cli](https://arduino.github.io/arduino-cli/):

```
arduino-cli compile --build-property compiler.cpp.extra_flags=-std=gnu++17 .
```

`sketch.yaml` picks the Arduboy board, so no `--fqbn` needed. In the Arduino IDE, add `compiler.cpp.extra_flags=-std=gnu++17` to `platform.local.txt` next to the AVR core's `platform.txt`.

TODO:
- persistent storage of highscore
