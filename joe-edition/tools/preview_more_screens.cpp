// The screens preview_screens.cpp doesn't reach: settings and pairing through the real App,
// the clock and battery faces through Ui with the model the App would build. Every look,
// a 466 px round emissive panel. Includes the test harness for FakeHal and Rig.
#include "test_app.cpp"

#include <cstdio>

static void dump_fb(const std::vector<uint16_t>& fb, int w, int h, const std::string& name) {
  FILE* f = std::fopen((name + ".ppm").c_str(), "wb");
  std::fprintf(f, "P6\n%d %d\n255\n", w, h);
  for (uint16_t p : fb) {
    const unsigned char rgb[3] = {static_cast<unsigned char>(((p >> 11) & 0x1F) * 255 / 31),
                                  static_cast<unsigned char>(((p >> 5) & 0x3F) * 255 / 63),
                                  static_cast<unsigned char>((p & 0x1F) * 255 / 31)};
    std::fwrite(rgb, 1, 3, f);
  }
  std::fclose(f);
}

static void app_screens(const std::string& face) {
  {
    Rig r;
    r.fake.make_round(466);
    r.fake.emissive = true;
    r.bring_online(true);
    r.app.console("set face " + face);
    r.advance(500);
    r.app.open_settings();
    r.advance(300);
    dump_fb(r.fake.fb, 466, 466, face + "-settings");
  }
  {
    Rig r;
    r.fake.make_round(466);
    r.fake.emissive = true;
    r.app.console("set face " + face);
    r.bring_online(false);
    r.server(R"({"type":"pairing","code":"ABCD2345","command":"hermes pairing approve gadget ABCD2345"})");
    r.advance(300);
    dump_fb(r.fake.fb, 466, 466, face + "-pairing");
  }
}

static void ui_screen(const std::string& face, const std::string& name, hg::UiModel m) {
  FakeHal d;
  d.make_round(466);
  d.emissive = true;
  hg::Ui ui(d);
  m.cat_face = face == "cat";
  m.radar_face = face == "radar";
  ui.render(m);
  dump_fb(d.fb, 466, 466, face + "-" + name);
}

int main() {
  for (const std::string face : {"cat", "radar", "hermes"}) {
    app_screens(face);
    hg::UiModel m;
    m.screen = hg::Screen::Clock;
    m.clock_time = "09:41";
    m.clock_date = "MON NOV 9";
    m.clock_minute = 41;
    ui_screen(face, "clock", m);
    m = hg::UiModel{};
    m.screen = hg::Screen::LowBattery;
    m.headline = "10%";
    m.detail = "Plug in soon";
    m.face_battery = 10;
    ui_screen(face, "lowbattery", m);
    m.screen = hg::Screen::Charging;
    m.headline = "42%";
    m.detail = "Charging";
    m.face_battery = 42;
    ui_screen(face, "charging", m);
  }
  return 0;
}
