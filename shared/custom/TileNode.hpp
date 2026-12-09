#pragma once

#include "TileNodeInitializer.hpp"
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

#include "ObjectFit.hpp"
#include "Repeat.hpp"

namespace margelo::nitro::rngine {
struct TileNode final {
public:
  double asset SWIFT_PRIVATE;
  bool flipH SWIFT_PRIVATE;
  bool flipV SWIFT_PRIVATE;
  ObjectFit objectFit SWIFT_PRIVATE;
  Repeat repeat SWIFT_PRIVATE;
  double progress SWIFT_PRIVATE;
  double speed SWIFT_PRIVATE;
  bool loop SWIFT_PRIVATE;

public:
  TileNode() = default;
  explicit TileNode(double asset, bool flipH, bool flipV, ObjectFit objectFit,
                    Repeat repeat, double progress, double speed, bool loop)
      : asset(asset), flipH(flipH), flipV(flipV), objectFit(objectFit),
        repeat(repeat), progress(progress), speed(speed), loop(loop) {}

public:
  friend bool operator==(const TileNode &lhs, const TileNode &rhs) = default;
};

} // namespace margelo::nitro::rngine

namespace margelo::nitro {

template <> struct JSIConverter<rngine::TileNode> final {
  static inline rngine::TileNode fromJSI(jsi::Runtime &runtime,
                                         const jsi::Value &arg) {
    jsi::Object obj = arg.asObject(runtime);
    return rngine::TileNode(
        JSIConverter<double>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "asset"))),
        JSIConverter<bool>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "flipH"))),
        JSIConverter<bool>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "flipV"))),
        JSIConverter<rngine::ObjectFit>::fromJSI(
            runtime, obj.getProperty(
                         runtime, PropNameIDCache::get(runtime, "objectFit"))),
        JSIConverter<rngine::Repeat>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "repeat"))),
        JSIConverter<double>::fromJSI(
            runtime, obj.getProperty(
                         runtime, PropNameIDCache::get(runtime, "progress"))),
        JSIConverter<double>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "speed"))),
        JSIConverter<bool>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "loop"))));
  }

  static inline jsi::Value toJSI(jsi::Runtime &runtime,
                                 const rngine::TileNode &arg) {
    jsi::Object obj(runtime);
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "asset"),
                    JSIConverter<double>::toJSI(runtime, arg.asset));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "flipH"),
                    JSIConverter<bool>::toJSI(runtime, arg.flipH));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "flipV"),
                    JSIConverter<bool>::toJSI(runtime, arg.flipV));
    obj.setProperty(
        runtime, PropNameIDCache::get(runtime, "objectFit"),
        JSIConverter<rngine::ObjectFit>::toJSI(runtime, arg.objectFit));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "repeat"),
                    JSIConverter<rngine::Repeat>::toJSI(runtime, arg.repeat));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "progress"),
                    JSIConverter<double>::toJSI(runtime, arg.progress));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "speed"),
                    JSIConverter<double>::toJSI(runtime, arg.speed));
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "loop"),
                    JSIConverter<bool>::toJSI(runtime, arg.loop));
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
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "asset"))))
      return false;
    if (!JSIConverter<bool>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "flipH"))))
      return false;
    if (!JSIConverter<bool>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "flipV"))))
      return false;
    if (!JSIConverter<rngine::ObjectFit>::canConvert(
            runtime, obj.getProperty(
                         runtime, PropNameIDCache::get(runtime, "objectFit"))))
      return false;
    if (!JSIConverter<rngine::Repeat>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "repeat"))))
      return false;
    if (!JSIConverter<double>::canConvert(
            runtime, obj.getProperty(
                         runtime, PropNameIDCache::get(runtime, "progress"))))
      return false;
    if (!JSIConverter<double>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "speed"))))
      return false;
    if (!JSIConverter<bool>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "loop"))))
      return false;
    return true;
  }
};

} // namespace margelo::nitro
