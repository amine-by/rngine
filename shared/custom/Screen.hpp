#pragma once

#if __has_include(<NitroModules/JSIConverter.hpp>)
#include <NitroModules/JSIConverter.hpp>
#else
#error NitroModules cannot be found! Are you sure you installed NitroModules properly?
#endif
#if __has_include(<NitroModules/NitroDefines.hpp>)
#include <NitroModules/NitroDefines.hpp>
#else
#error NitroModules cannot be found! Are you sure you installed NitroModules properly?
#endif
#if __has_include(<NitroModules/JSIHelpers.hpp>)
#include <NitroModules/JSIHelpers.hpp>
#else
#error NitroModules cannot be found! Are you sure you installed NitroModules properly?
#endif
#if __has_include(<NitroModules/PropNameIDCache.hpp>)
#include <NitroModules/PropNameIDCache.hpp>
#else
#error NitroModules cannot be found! Are you sure you installed NitroModules properly?
#endif

#include "TileGrid.hpp"
#include "TileNode.hpp"
#include <string>

namespace margelo::nitro::rngine {

struct Screen final {
public:
  double px SWIFT_PRIVATE;
  double py SWIFT_PRIVATE;
  double width SWIFT_PRIVATE;
  double height SWIFT_PRIVATE;
  std::string color SWIFT_PRIVATE;
  bool clip SWIFT_PRIVATE;
  std::variant<TileGrid, TileNode> tile SWIFT_PRIVATE;

public:
  Screen() = default;
  explicit Screen(double px, double py, double width, double height,
                  std::string color, bool clip,
                  std::variant<TileGrid, TileNode> tile)
      : px(px), py(py), width(width), height(height), color(color), clip(clip),
        tile(tile) {}

public:
  friend bool operator==(const Screen &lhs, const Screen &rhs) = default;
};

} // namespace margelo::nitro::rngine

namespace margelo::nitro {

template <> struct JSIConverter<rngine::Screen> final {
  static inline rngine::Screen fromJSI(jsi::Runtime &runtime,
                                       const jsi::Value &arg) {
    jsi::Object obj = arg.asObject(runtime);
    return rngine::Screen(
        JSIConverter<double>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "px"))),
        JSIConverter<double>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "py"))),
        JSIConverter<double>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "width"))),
        JSIConverter<double>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "height"))),
        JSIConverter<std::string>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "color"))),
        JSIConverter<bool>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "clip"))),
        JSIConverter<std::variant<rngine::TileGrid, rngine::TileNode>>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "tile"))));
  }
  static inline jsi::Value toJSI(jsi::Runtime &runtime,
                                 const rngine::Screen &arg) {
    jsi::Object obj(runtime);
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "px"),
                    JSIConverter<double>::toJSI(runtime, arg.px));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "py"),
                    JSIConverter<double>::toJSI(runtime, arg.py));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "width"),
                    JSIConverter<double>::toJSI(runtime, arg.width));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "height"),
                    JSIConverter<double>::toJSI(runtime, arg.height));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "color"),
                    JSIConverter<std::string>::toJSI(runtime, arg.color));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "clip"),
                    JSIConverter<bool>::toJSI(runtime, arg.clip));
    obj.setProperty(
        runtime, PropNameIDCache::get(runtime, "tile"),
        JSIConverter<std::variant<rngine::TileGrid, rngine::TileNode>>::toJSI(
            runtime, arg.tile));
    return obj;
  }
  static inline bool canConvert(jsi::Runtime &runtime,
                                const jsi::Value &value) {
    if (!value.isObject()) {
      return false;
    }
    jsi::Object obj = value.getObject(runtime);
    if (!nitro::isPlainObject(runtime, obj)) {
      return false;
    }
    if (!JSIConverter<double>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "px"))))
      return false;
    if (!JSIConverter<double>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "py"))))
      return false;
    if (!JSIConverter<double>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "width"))))
      return false;
    if (!JSIConverter<double>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "height"))))
      return false;
    if (!JSIConverter<std::string>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "color"))))
      return false;
    if (!JSIConverter<bool>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "clip"))))
      return false;
    if (!JSIConverter<std::variant<rngine::TileGrid, rngine::TileNode>>::
            canConvert(runtime, obj.getProperty(runtime, PropNameIDCache::get(
                                                             runtime, "tile"))))
      return false;
    return true;
  }
};

} // namespace margelo::nitro
