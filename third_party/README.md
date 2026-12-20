# Third-party code

Code written by other people. Don't edit these files. To update a library, copy in a newer version and update its entry below.

## datachannel-wasm (web build)

The web version of libdatachannel's `rtc::WebSocket`. It has the same API as the desktop library, so `src/` uses one version of the network code for both builds.

- **Source:** https://github.com/paullouisageneau/datachannel-wasm
- **Version:** v0.4.0, commit `3d88eb88fb7d6729e498079477dd3ae46d30ac38` (2025-09-13)
- **License:** MIT, in `datachannel-wasm/LICENSE`
- **What was copied:** the `wasm/` folder and `LICENSE`, unchanged. The rest of the repo (its CMake file and README) was left out.
- **Used by:** `make web`, through the `DATACHANNEL_WASM_*` variables in the `Makefile`.

## libdatachannel (desktop build)

The desktop version of `rtc::WebSocket`. It isn't in this folder: it's installed on the machine, like SDL2, because Ubuntu 22.04's `apt` doesn't have it.

- **Source:** https://github.com/paullouisageneau/libdatachannel
- **Version:** v0.25.0
- **License:** MPL 2.0
- **Used by:** `make desktop`, through `-ldatachannel` in the `Makefile`.

To install it on a new machine (about 20 seconds to build; the last two commands need `sudo`):

```
git clone --depth 1 --branch v0.25.0 --recurse-submodules --shallow-submodules https://github.com/paullouisageneau/libdatachannel.git ~/libdatachannel
cd ~/libdatachannel
cmake -B build -DCMAKE_BUILD_TYPE=Release -DNO_MEDIA=ON -DNO_EXAMPLES=ON -DNO_TESTS=ON
cmake --build build -j8
sudo cmake --install build
sudo ldconfig
```

This adds `/usr/local/include/rtc/`, `/usr/local/lib/libdatachannel.so*`, and `/usr/local/lib/cmake/LibDataChannel/`.
