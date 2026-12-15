// Push buttons (active-low, or active-high for the Joe edition's talk key), polled from the app task with a short debounce.
#include "port.hpp"  // first: pulls in FreeRTOS.h ahead of task.h/queue.h

#include "driver/gpio.h"

namespace hgp {
namespace {
constexpr uint8_t kDebounceTicks = 3;  // 3 polls at ~10 ms
}

void Buttons::begin(const ButtonConfig& cfg) {
  const int gpios[4] = {cfg.talk, cfg.cancel, cfg.up, cfg.down};
  const hg::Button ids[4] = {hg::Button::Talk, hg::Button::Cancel, hg::Button::Up, hg::Button::Down};
  for (int i = 0; i < 4; ++i) {
    buttons_[i].gpio = gpios[i];
    buttons_[i].id = ids[i];
    buttons_[i].active_high = i == 0 && cfg.talk_active_high;
    buttons_[i].sleeps = i == 1 && cfg.cancel_sleeps;
    if (gpios[i] < 0) continue;
    gpio_config_t io = {};
    io.pin_bit_mask = 1ULL << gpios[i];
    io.mode = GPIO_MODE_INPUT;
    if (buttons_[i].active_high) {
      io.pull_down_en = GPIO_PULLDOWN_ENABLE;
    } else {
      io.pull_up_en = GPIO_PULLUP_ENABLE;
    }
    gpio_config(&io);
  }
}

void Buttons::poll(hg::App& app) {
  for (auto& b : buttons_) {
    if (b.gpio < 0) continue;
    bool down = gpio_get_level(static_cast<gpio_num_t>(b.gpio)) == (b.active_high ? 1 : 0);
    if (down == b.pressed) {
      b.stable = 0;
      continue;
    }
    if (++b.stable >= kDebounceTicks) {
      b.pressed = down;
      b.stable = 0;
      if (b.sleeps) app.on_cancel_key(down);
      else app.on_button(b.id, down);
    }
  }
}

}  // namespace hgp
