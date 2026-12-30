# Can you land it?

A toy Moon lander with one wrong sign. It falls too fast, and its computer cuts the thrust.
After [@catethos](https://x.com/catethos), who mended a lander like this one in mid-fall.

[Fly the lander](https://tryinget.github.io/lander/)

- One second in, the flight pauses. Press **What if?** to see three copies of the same flight.
  The first keeps your setting. The others try different numbers for `Answer`.
- **Take it** flies your choice from that instant, checking the result against the prediction.
  **Take none** leaves your flight as it was. You can also move the slider while flying.
- Try changing the C++ and pressing **Compile & restart**. The first edit downloads the compiler
  (about 7.7 MB). **Once more** repeats your version. **Original code** restores the original flight.

## Run locally

Serve these static files over HTTP, for example `python3 -m http.server 8000 --bind 127.0.0.1`,
then open `http://127.0.0.1:8000/` in a recent Chromium browser. No backend. No source upload.
The page needs WebAssembly with 64-bit memory support, workers and gzip decompression.

The original flight and your edits run as WebAssembly built by FTLC 0.5.1. The canvas draws the
commands from `live_draw`. The page supplies its own controls instead of interpreting `live_ui`.
Keep the lander's state names, the `gentle` threshold and the `Answer` knob with its −5 to 5 range.
Forecasts stop at touchdown or 20 seconds. Editing or moving the slider during a replay cancels
its comparison. Changes stay in this tab only.

The compiler's notices are in [ftlc-license.txt](ftlc-license.txt) and [apache-2.0.txt](apache-2.0.txt).
