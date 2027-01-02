// Landing on the moon, with one wrong sign: when the ship falls too fast, its computer eases off
// instead of pushing. Press "What if?" while it is still up there, and take the future that lands.
// After @catethos, who mended a lander like this one in mid-fall.

// How hard the engine answers a wrong speed. Less than 0 answers the wrong way round.
Knob answer("Answer", -1, -5, 5);

constexpr double gravity = 1.62, strongest = 14, gentle = 2;

double &height = keep("height", 60.0);
double &speed = keep("speed", -17.0); // less than 0 is down
double &push = keep("push", 0.0);
double &landed_at = keep("landed at", 0.0); // metres a second
bool &down = keep("down", false);

void live_update(double dt) {
  if (down)
    return;
  const double wanted = -(1 + 0.25 * height); // slower and slower on the way down
  push = clamp(gravity + answer * (wanted - speed), 0.0, strongest);
  speed += (push - gravity) * dt;
  height += speed * dt;
  if (height <= 0)
    height = 0, down = true, landed_at = -speed, push = 0;
}

void live_draw(double) {
  constexpr float ground = -0.8, metre = 0.025;
  for (float y = -0.75; y < 0.95f; y += 0.1f)
    line(-4, y, 4, y, 0x10141f, 60);
  for (int i = 0; i < 90; ++i)
    disc(2.2f * sin(i * 12.9f), 0.1f + 0.8f * sin(i * i * 0.7f), 0.003f + 0.002f * (i % 3),
         0x9aa4b2);
  line(-4, ground - 0.1f, 4, ground - 0.1f, 0x6f6a5e, 60);
  const bool broken = down && landed_at > gentle;
  const float y = ground + 0.12f + metre * height;
  const uint32_t hull = broken ? 0xe8615c : 0xf0ead8;
  if (push > 0)
    line(0, y - 0.04f, 0, y - 0.05f - 0.02f * push, 0xffa53a, 9);
  for (int side : {-1, 1})
    line(0.03f * side, y, (broken ? 0.13f : 0.07f) * side, y - 0.08f, hull, 3);
  disc(0, y, 0.055f, hull);
  if (down)
    words(-0.35f, 0.3f, format("{}, {:.1f} m/s", broken ? "Crashed" : "Landed", landed_at), hull,
          22);
}

void live_ui() {
  row([] {
    editor();
    column([] {
      canvas();
      row([] {
        slider(answer);
        if (button("Once more"))
          height = 60, speed = -17, push = 0, landed_at = 0, down = false;
        label(down ? "" : format("{:.0f} m up, falling at {:.1f} m/s", height, -speed));
      });
    });
  });
}
