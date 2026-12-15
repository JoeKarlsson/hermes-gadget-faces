// Drives the real App + Ui through the gadget's states on a 466 px round AMOLED and
// writes each frame as a PPM. Includes the test harness for FakeHal and Rig.
#include "test_app.cpp"

#include <cstdio>

static void dump(Rig& r, const std::string& name) {
  r.app.tick();
  FILE* f = std::fopen((name + ".ppm").c_str(), "wb");
  std::fprintf(f, "P6\n%d %d\n255\n", r.fake.width, r.fake.height);
  for (uint16_t p : r.fake.fb) {
    const unsigned char rgb[3] = {static_cast<unsigned char>(((p >> 11) & 0x1F) * 255 / 31),
                                  static_cast<unsigned char>(((p >> 5) & 0x3F) * 255 / 63),
                                  static_cast<unsigned char>((p & 0x1F) * 255 / 31)};
    std::fwrite(rgb, 1, 3, f);
  }
  std::fclose(f);
}

static void run(const std::string& face) {
  hg::DeviceProfile p = Rig::profile("ws://hermes.local:8765/gadget");
  Rig r(p);
  r.fake.make_round(466);
  r.fake.emissive = true;
  r.bring_online(true);
  r.app.console("set face " + face);
  r.app.console("set name Desk Gadget");
  r.advance(3000);
  for (int i = 0; i < 4; ++i) { dump(r, face + "-ready-" + std::to_string(i)); r.advance(900); }
  r.app.on_button(hg::Button::Talk, true);
  r.advance(600);
  dump(r, face + "-listening");
  r.app.on_button(hg::Button::Talk, false);
  r.server(R"({"type":"turn.start","turn":"a1"})");
  r.server(R"({"type":"status","text":"using mcp__homeassistant__get_state…"})");
  r.advance(400);
  dump(r, face + "-thinking-0");
  r.advance(700);
  dump(r, face + "-thinking-1");
  r.server(R"({"type":"reply.delta","turn":"a1","text":"The living room lights are on."})");
  r.server(R"({"type":"reply","turn":"a1","text":"The living room lights are on. The front door is locked, and it is 68 degrees inside."})");
  r.advance(300);
  dump(r, face + "-reply");
  r.server(R"({"type":"turn.end","turn":"a1"})");
  r.advance(200);
  dump(r, face + "-reply-end");
}

int main() {
  run("cat");
  run("hermes");
  run("radar");
  return 0;
}
