#pragma once

#include "TileGrid.hpp"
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

#include "Circle.hpp"
#include "Rect.hpp"
#include "TileNode.hpp"
#include <string>
#include <variant>

namespace margelo::nitro::rngine {
struct Entity final {
public:
  std::string id SWIFT_PRIVATE;
  double px SWIFT_PRIVATE;
  double py SWIFT_PRIVATE;
  std::variant<Rect, Circle> shape SWIFT_PRIVATE;
  double angle SWIFT_PRIVATE;
  bool isSensor SWIFT_PRIVATE;
  std::string color SWIFT_PRIVATE;
  bool clip SWIFT_PRIVATE;
  std::variant<TileGrid, TileNode> tile SWIFT_PRIVATE;
  double vx SWIFT_PRIVATE;
  double vy SWIFT_PRIVATE;
  double ax SWIFT_PRIVATE;
  double ay SWIFT_PRIVATE;
  double mass SWIFT_PRIVATE;
  double restitution SWIFT_PRIVATE;

public:
  Entity() = default;
  explicit Entity(std::string id, double px, double py,
                  std::variant<Rect, Circle> shape, double angle, bool isSensor,
                  std::string color, bool clip,
                  std::variant<TileGrid, TileNode> tile, double vx, double vy,
                  double ax, double ay, double mass, double restitution)
      : id(id), px(px), py(py), shape(shape), angle(angle), isSensor(isSensor),
        color(color), clip(clip), tile(tile), vx(vx), vy(vy), ax(ax), ay(ay),
        mass(mass), restitution(restitution) {}

public:
  friend bool operator==(const Entity &lhs, const Entity &rhs) = default;
};

} // namespace margelo::nitro::rngine

namespace margelo::nitro {

template <> struct JSIConverter<rngine::Entity> final {
  static inline rngine::Entity fromJSI(jsi::Runtime &runtime,
                                       const jsi::Value &arg) {
    jsi::Object obj = arg.asObject(runtime);
    return rngine::Entity(
        JSIConverter<std::string>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "id"))),
        JSIConverter<double>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "px"))),
        JSIConverter<double>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "py"))),
        JSIConverter<std::variant<rngine::Rect, rngine::Circle>>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "shape"))),
        JSIConverter<double>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "angle"))),
        JSIConverter<bool>::fromJSI(
            runtime, obj.getProperty(
                         runtime, PropNameIDCache::get(runtime, "isSensor"))),
        JSIConverter<std::string>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "color"))),
        JSIConverter<bool>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "clip"))),
        JSIConverter<std::variant<rngine::TileGrid, rngine::TileNode>>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "tile"))),
        JSIConverter<double>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "vx"))),
        JSIConverter<double>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "vy"))),
        JSIConverter<double>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "ax"))),
        JSIConverter<double>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "ay"))),
        JSIConverter<double>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "mass"))),
        JSIConverter<double>::fromJSI(
            runtime, obj.getProperty(runtime, PropNameIDCache::get(
                                                  runtime, "restitution"))));
  }

  static inline jsi::Value toJSI(jsi::Runtime &runtime,
                                 const rngine::Entity &arg) {
    jsi::Object obj(runtime);
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "id"),
                    JSIConverter<std::string>::toJSI(runtime, arg.id));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "px"),
                    JSIConverter<double>::toJSI(runtime, arg.px));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "py"),
                    JSIConverter<double>::toJSI(runtime, arg.py));
    obj.setProperty(
        runtime, PropNameIDCache::get(runtime, "shape"),
        JSIConverter<std::variant<rngine::Rect, rngine::Circle>>::toJSI(
            runtime, arg.shape));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "angle"),
                    JSIConverter<double>::toJSI(runtime, arg.angle));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "isSensor"),
                    JSIConverter<bool>::toJSI(runtime, arg.isSensor));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "color"),
                    JSIConverter<std::string>::toJSI(runtime, arg.color));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "clip"),
                    JSIConverter<bool>::toJSI(runtime, arg.clip));
    obj.setProperty(
        runtime, PropNameIDCache::get(runtime, "tile"),
        JSIConverter<std::variant<rngine::TileGrid, rngine::TileNode>>::toJSI(
            runtime, arg.tile));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "vx"),
                    JSIConverter<double>::toJSI(runtime, arg.vx));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "vy"),
                    JSIConverter<double>::toJSI(runtime, arg.vy));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "ax"),
                    JSIConverter<double>::toJSI(runtime, arg.ax));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "ay"),
                    JSIConverter<double>::toJSI(runtime, arg.ay));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "mass"),
                    JSIConverter<double>::toJSI(runtime, arg.mass));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "restitution"),
                    JSIConverter<double>::toJSI(runtime, arg.restitution));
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
    if (!JSIConverter<std::string>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "id"))))
      return false;
    if (!JSIConverter<double>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "px"))))
      return false;
    if (!JSIConverter<double>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "py"))))
      return false;
    if (!JSIConverter<std::variant<rngine::Rect, rngine::Circle>>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "shape"))))
      return false;
    if (!JSIConverter<double>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "angle"))))
      return false;
    if (!JSIConverter<bool>::canConvert(
            runtime, obj.getProperty(
                         runtime, PropNameIDCache::get(runtime, "isSensor"))))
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
    if (!JSIConverter<double>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "vx"))))
      return false;
    if (!JSIConverter<double>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "vy"))))
      return false;
    if (!JSIConverter<double>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "ax"))))
      return false;
    if (!JSIConverter<double>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "ay"))))
      return false;
    if (!JSIConverter<double>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "mass"))))
      return false;
    if (!JSIConverter<double>::canConvert(
            runtime, obj.getProperty(runtime, PropNameIDCache::get(
                                                  runtime, "restitution"))))
      return false;
    return true;
  }
};

} // namespace margelo::nitro
