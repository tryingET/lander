// Two lines | Paste into https://tryinget.github.io/lander/ and compile.
// A full-thrust experiment after @catethos. Compare the order in live_update.
Knob answer("Answer", -1, -5, 5); // Required by the page. Full thrust bypasses it.
constexpr double gravity = 1.62, strongest = 14, gentle = 2;

double &height = keep("height", 11.37);
double &speed = keep("speed", -17.0); // Negative means down.
double &push = keep("push", 0.0);
double &landed_at = keep("landed at", 0.0);
bool &down = keep("down", false);

void live_update(double dt) {
  if (down)
    return;
  push = strongest;
  height += speed * dt;
  speed += (push - gravity) * dt;
  if (height <= 0)
    height = 0, down = true, landed_at = -speed, push = 0;
}

// Draw around the point where the feet meet the ground. No state changes here.
void capsule(float y, float ground, bool broken) {
  const uint32_t ivory = broken ? 0xff8974 : 0xfff4da;
  const uint32_t gold = broken ? 0xf45c49 : 0xffbb4e;
  const uint32_t ink = 0x11283f;
  const float port = y + 0.24f;
  if (push > 0) {
    line(0, y + .091f, 0, clamp(y - .207f, ground, y), 0xff7739, 6);
    line(0, y + .091f, 0, clamp(y - .116f, ground, y), 0xffc549, 10);
    line(0, y + .091f, 0, clamp(y - .052f, ground, y), 0xfff7be, 5);
  }
  // Antenna and engine bell.
  line(.065f, port + .06f, .117f, port + .163f, ivory, 4);
  disc(.117f, port + .163f, .019f, gold);
  line(-.046f, y + .116f, .046f, y + .116f, 0x31475b, 16);
  line(-.052f, y + .084f, .052f, y + .084f, 0x91bac7, 5);
  for (int s : {-1, 1}) {
    const float foot = (broken ? .218f : .171f) * s;
    // Gold shock absorbers, joint, boot and pad.
    line(.092f * s, y + .175f, foot, y + .018f, ivory, 7);
    line(.052f * s, y + .14f, foot, y + .049f, gold, 4);
    disc(.133f * s, y + .098f, .016f, 0x7299b0);
    line(foot - .034f, y + .013f, foot + .034f, y + .013f, gold, 6);
    disc(.117f * s, y + .23f, .033f, gold);
  }
  // Ceramic cabin, heat shield, and a glass porthole catching the light.
  disc(0, port, .125f, 0x99b3bd);
  disc(-.007f, port + .009f, .117f, ivory);
  line(-.107f, y + .155f, .107f, y + .155f, ink, 12);
  line(-.111f, y + .164f, .111f, y + .164f, gold, 7);
  disc(0, port + .016f, .081f, ink);
  disc(0, port + .016f, .065f, 0x156685);
  disc(.009f, port + .006f, .052f, 0x0b3854);
  disc(-.025f, port + .044f, .019f, 0xadf2ff);
  disc(.013f, port + .058f, .008f, 0xffffff);
  disc(-.076f, y + .16f, .012f, down ? (broken ? 0xff4b37 : 0x42ffb2) : ivory);
}

void live_draw(double) {
  constexpr float ground = -.74f;
  for (float y = -.9f; y < 1.1f; y += .1f)
    line(-4, y, 4, y, 0x0b172a, 56);
  for (int i = 0; i < 82; ++i)
    disc(2.2f * sin(i * 12.9f), .1f + .8f * sin(i * i * .7f), .002f + .002f * (i % 3), 0x96aabb);
  // A blue crescent over the ridge.
  disc(-.50f, .57f, .151f, 0x84e7ef);
  disc(-.494f, .566f, .147f, 0x3989b0);
  disc(-.433f, .537f, .138f, 0x11263e);
  for (int i = -40; i < 40; ++i)
    line(.08f * i, ground, .08f * i, ground + .105f + .041f * sin(i * .83f) + .067f * sin(i * .29f), 0x263e59, 19);
  line(-4, ground - .16f, 4, ground - .16f, 0x3e5368, 74);
  line(-4, ground, 4, ground, 0xa5bcce, 2);
  line(-.32f, ground, .32f, ground, 0xffe6af, 5);
  const bool broken = down && landed_at > gentle;
  capsule(ground + .091f * height, ground, broken);
  if (down)
    words(-.38f, .19f, format("{}, {:.1f} m/s", broken ? "Crashed" : "Landed", landed_at),
          broken ? 0xff8974 : 0x73edbf, 22);
}
