# Joe edition

A personal fork of [Hermes Gadget](https://github.com/Adolanium/hermes-gadget-sdk) v0.5.0 by Joe Karlsson, built for the Waveshare ESP32-S3-Touch-AMOLED-1.75C (SKUs 33691/33692). Everything else in this repository is upstream's; read upstream's [README](README.md) and [docs](docs/getting-started.md) for how Hermes Gadget works.

![The cat and radar faces on the 1.75C's round screen: ready, listening, thinking, a reply and the clock](joe-edition/preview-faces.png)

## What it adds

- **A pixel cat face** (default): the white cat from LuizMelo's [Pet Cats Pack](https://luizmelo.itch.io/pet-cat-pack) (CC0) on black, with pink accents. It idles, licks a paw while thinking, meows while speaking and sleeps on the clock.
- **A radar face** (experimental): the whole round panel becomes a Dragon Ball-style radar, with green glass, a white grid, a silver bezel and orange blips that drift as if you were walking with it. Voice ripples while listening, a ping while thinking, a flare when the answer lands. Text sits on dark plates so it stays readable. About 10 fps on the 1.75C.
- **`face` setting**: `set face cat`, `set face radar` or `set face hermes` (upstream's mascot, palette and any face Hermes sends). Also the last items in the on-device settings menu: Face cycles the three, Ready chime toggles the chime.
- **Anti-aliased text**: JetBrains Mono drawn on the 5x7 bitmap font's grid, so no layout moves (`Canvas::aa_glyph`, `font_aa.cpp`). The `hermes` face keeps the bitmap font.
- **Buttons on the 1.75C**: hold the top (PWR) button to talk. BOOT cancels, and on the idle screen it turns the screen off. A long PWR hold still powers the board off.
- **Plain thinking status**: Hermes's raw tool names become short phrases ("Checking the house... step 2").
- **Small touches**: a two-note chime the first time it comes online after power-on (`set ready_chime off` to mute), and brightness fades over 0.3 s when the screen dims, sleeps or wakes.

## Which boards get it

Only builds with `CONFIG_HG_JOE_EDITION` (on by default for the 1.75C, under "Hermes Gadget" in menuconfig). The cat sprites and font add about 140 KB, which the boards with 1.94 MB app slots and big images (the Waveshare P4 7B) have no room for, so every other board builds upstream's look: no `face` setting beyond `hermes`, no Face menu item. The ready chime, fades and status phrases are in every build; the button change is the 1.75C's own.

## Build and flash

The browser installer flashes upstream's release images, not this fork. Build it with ESP-IDF v6.1:

```sh
cd firmware/esp32
idf.py -B build-175c -D SDKCONFIG=build-175c/sdkconfig \
  -D SDKCONFIG_DEFAULTS="sdkconfig.defaults;boards/esp32s3-touch-amoled-175c/sdkconfig.defaults" \
  set-target esp32s3 build
idf.py -B build-175c -p <serial port> flash monitor
```

If the board already runs Hermes Gadget and is paired, install over the air from the Hermes host instead:

```sh
hermes gadget update "<device name>" firmware/esp32/build-175c/hermes_gadget.bin
```

Then pick a face from the serial console or the settings menu:

```
set face cat      # default
set face radar
set face hermes   # upstream's look
```

## Tests and previews

The host unit tests run as upstream's do (`cmake -S firmware -B build && cmake --build build && ctest --test-dir build`). They run against upstream's look, which stays the default in the portable core; the ESP32 build sets `DeviceProfile::default_face` to `cat` when the Joe edition is on. `hg_plain_tests` runs the App tests again against a core built without it, as the other boards build it.

`joe-edition/tools/preview_*.cpp` drive the real App and Ui code through the test harness on a 466 px round panel and write a PPM per screen, for every face. Build `hg_core` first, then:

```sh
c++ -std=c++17 -Ifirmware/tests -Ifirmware/core/include -Ifirmware/drivers \
  joe-edition/tools/preview_screens.cpp build/core/libhg_core.a -o preview_screens && ./preview_screens
```

## Regenerate the data files

```sh
python3 joe-edition/aa_font.py joe-edition/fonts .                # firmware/core/src/font_aa.cpp
python3 joe-edition/cat_sprites.py "<Pet Cats Pack dir>" . 5      # firmware/core/src/cat_sprites.cpp
```

Both need Pillow. The Pet Cats Pack isn't in this repository; download it from its itch.io page.

## Credits

- [Hermes Gadget](https://github.com/Adolanium/hermes-gadget-sdk) by its contributors (MIT). This fork keeps upstream's license and NOTICE.
- Cat sprites: [Pet Cats Pack](https://luizmelo.itch.io/pet-cat-pack) by LuizMelo, CC0 1.0.
- Font: [JetBrains Mono](https://github.com/JetBrains/JetBrainsMono), SIL Open Font License 1.1 (`joe-edition/fonts/JetBrainsMono-OFL.txt`).
