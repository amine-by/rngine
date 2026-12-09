#pragma once
#include "TileGrid.hpp"
#include "TileNode.hpp"
#include "include/core/SkCanvas.h"
#include "modules/svg/include/SkSVGDOM.h"
#include <variant>

namespace margelo::nitro::rngine::AssetUtils {
void drawAsset(SkCanvas *canvas, const std::variant<TileGrid, TileNode> &tile,
               float targetWidth, float targetHeight, double angle, bool clip);
void updateProgress(std::variant<TileGrid, TileNode> &tile,
                    const double deltaTime);
} // namespace margelo::nitro::rngine::AssetUtils
