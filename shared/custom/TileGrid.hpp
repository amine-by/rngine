#pragma once

#include "TileNode.hpp"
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

#include "TileNode.hpp"
#include <vector>

namespace margelo::nitro::rngine {

struct TileGrid final {
public:
  double cols SWIFT_PRIVATE;
  std::vector<TileNode> cells SWIFT_PRIVATE;

public:
  TileGrid() = default;
  explicit TileGrid(double cols, std::vector<TileNode> cells)
      : cols(cols), cells(cells) {}

public:
  friend bool operator==(const TileGrid &lhs, const TileGrid &rhs) = default;
};

} // namespace margelo::nitro::rngine

namespace margelo::nitro {

template <> struct JSIConverter<rngine::TileGrid> final {
  static inline rngine::TileGrid fromJSI(jsi::Runtime &runtime,
                                         const jsi::Value &arg) {
    jsi::Object obj = arg.asObject(runtime);
    return rngine::TileGrid(
        JSIConverter<double>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "cols"))),
        JSIConverter<std::vector<rngine::TileNode>>::fromJSI(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "cells"))));
  }
  static inline jsi::Value toJSI(jsi::Runtime &runtime,
                                 const rngine::TileGrid &arg) {
    jsi::Object obj(runtime);
    obj.setProperty(runtime, PropNameIDCache::get(runtime, "cols"),
                    JSIConverter<double>::toJSI(runtime, arg.cols));
    obj.setProperty(
        runtime, PropNameIDCache::get(runtime, "cells"),
        JSIConverter<std::vector<rngine::TileNode>>::toJSI(runtime, arg.cells));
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
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "cols"))))
      return false;
    if (!JSIConverter<std::vector<rngine::TileNode>>::canConvert(
            runtime,
            obj.getProperty(runtime, PropNameIDCache::get(runtime, "cells"))))
      return false;
    return true;
  }
};

} // namespace margelo::nitro
