// LibreSprite
// Copyright (C) 2021-2026  LibreSprite contributors
//
// This program is free software; you can redistribute it and/or modify
// it under the terms of the GNU General Public License version 2 as
// published by the Free Software Foundation.

#include "delta/Extension.hpp"
#include "delta/JSON.hpp"
#include "di.hpp"
#include "app/script/api/script_api_common.h"
#include "app/script/app_scripting.h"

#include "app/modules/palettes.h"
#include "doc/color.h"
#include "doc/palette.h"
#include "ui/manager.h"

#include <memory>
#include <utility>

class PaletteExtension : public Extension {
public:
  PaletteExtension() {
    auto& clazz = addClass<void, doc::Palette>("Palette");
    clazz.setConstructor() = []() -> std::shared_ptr<void> {
      throw std::runtime_error{"Palette cannot be constructed directly"};
    };

    clazz.addGetter("length") = [](doc::Palette& pal) -> JSON::Value {
      return (double)pal.size();
    };
    clazz.addSetter("length") = [](doc::Palette& pal, JSON::Value& v) {
      pal.resize(static_cast<int>(v));
      schedulePaletteUpdate(&pal);
    };

    clazz.addMethod("get") = [](doc::Palette& pal, double i) -> JSON::Value {
      return (double)pal.getEntry((int)i);
    };

    // `set` is variadic: `set(i, color)`, `set(i, r, g, b)`, or `set(i, r, g, b, a)`.
    // Missing trailing args are padded with `undefined`; the form is disambiguated
    // by which trailing args are defined.
    clazz.addMethod("set") = [](doc::Palette& pal, int i,
                                JSON::Value& a, JSON::Value& b, JSON::Value& c, JSON::Value& d) -> JSON::Value {
      if (i < 0 || i >= pal.size())
        return {};
      doc::color_t color;
      if (b.isUndefined()) {
        // set(i, color)
        color = (doc::color_t)static_cast<int>(a);
      } else if (d.isUndefined()) {
        // set(i, r, g, b)
        color = doc::rgba((uint8_t)static_cast<int>(a), (uint8_t)static_cast<int>(b),
                          (uint8_t)static_cast<int>(c), 0xFF);
      } else {
        // set(i, r, g, b, a)
        color = doc::rgba((uint8_t)static_cast<int>(a), (uint8_t)static_cast<int>(b),
                          (uint8_t)static_cast<int>(c), (uint8_t)static_cast<int>(d));
      }
      pal.setEntry(i, color);
      schedulePaletteUpdate(&pal);
      return {};
    };

    // `ramp(i1, i2)`: fills the range [i1, i2] with a linear interpolation
    // between the current colors of entries i1 and i2 (inclusive).
    clazz.addMethod("ramp") = [](doc::Palette& pal, int i1, int i2) -> JSON::Value {
      if (i1 > i2)
        std::swap(i1, i2);
      if (i1 < 0 || i2 >= pal.size() || i2 <= i1)
        return {};
      const doc::color_t first = pal.getEntry(i1);
      const doc::color_t last = pal.getEntry(i2);
      const int steps = i2 - i1;
      for (int i = i1; i <= i2; ++i) {
        const double t = double(i - i1) / double(steps);
        const int r = int(doc::rgba_getr(first) + t * (double(doc::rgba_getr(last)) - double(doc::rgba_getr(first))));
        const int g = int(doc::rgba_getg(first) + t * (double(doc::rgba_getg(last)) - double(doc::rgba_getg(first))));
        const int b = int(doc::rgba_getb(first) + t * (double(doc::rgba_getb(last)) - double(doc::rgba_getb(first))));
        const int a = int(doc::rgba_geta(first) + t * (double(doc::rgba_geta(last)) - double(doc::rgba_geta(first))));
        pal.setEntry(i, doc::rgba((uint8_t)r, (uint8_t)g, (uint8_t)b, (uint8_t)a));
      }
      schedulePaletteUpdate(&pal);
      return {};
    };
  }

private:
  // Defer the version increment until after the script's eval so that several
  // palette changes in one run coalesce into a single UI refresh (matching the
  // old engine's afterEval behavior).
  static void schedulePaletteUpdate(doc::Palette* pal) {
    app::AppScripting::afterEval([pal] {
      pal->incrementVersion();
      app::set_current_palette(pal, true);
      if (auto* mgr = ui::Manager::getDefault())
        mgr->invalidate();
    });
  }
};

static di::provide<Extension, PaletteExtension> x{"palette"};
