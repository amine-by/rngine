#include "AssetUtils.hpp"
#include "FitTransform.hpp"
#include "GameRenderer.hpp"
#include "TileGrid.hpp"
#include "TileNode.hpp"
#include "include/core/SkPictureRecorder.h"
#include <android/log.h>
#include <numbers>
#include <variant>

namespace margelo::nitro::rngine::AssetUtils {
static FitTransform computeFitTransform(float srcW, float srcH,
                                        float targetWidth, float targetHeight,
                                        ObjectFit objectFit) {
  FitTransform tf;
  if (srcW <= 0.0f || srcH <= 0.0f || targetWidth <= 0.0f ||
      targetHeight <= 0.0f) {
    return tf;
  }

  switch (objectFit) {
  case ObjectFit::FILL: {
    tf.scaleX = targetWidth / srcW;
    tf.scaleY = targetHeight / srcH;
    break;
  }

  case ObjectFit::CONTAIN: {
    float scale = std::min(targetWidth / srcW, targetHeight / srcH);
    tf.scaleX = scale;
    tf.scaleY = scale;

    float drawW = srcW * scale;
    float drawH = srcH * scale;
    tf.translateX = (targetWidth - drawW) * 0.5f;
    tf.translateY = (targetHeight - drawH) * 0.5f;
    break;
  }

  case ObjectFit::COVER: {
    float scale = std::max(targetWidth / srcW, targetHeight / srcH);
    tf.scaleX = scale;
    tf.scaleY = scale;

    float drawW = srcW * scale;
    float drawH = srcH * scale;
    tf.translateX = (targetWidth - drawW) * 0.5f;
    tf.translateY = (targetHeight - drawH) * 0.5f;
    break;
  }

  case ObjectFit::NONE: {
    tf.scaleX = 1.0f;
    tf.scaleY = 1.0f;
    tf.translateX = (targetWidth - srcW) * 0.5f;
    tf.translateY = (targetHeight - srcH) * 0.5f;
    break;
  }
  }

  return tf;
}

static float computeCenteredTileStart(float targetSize, float tileSize) {
  if (tileSize <= 0.0f)
    return 0.0f;
  float center = targetSize * 0.5f;
  float offset = std::fmod(center, tileSize);
  return offset - tileSize;
}

static void drawSVG(SkCanvas *canvas, const sk_sp<SkSVGDOM> &svg,
                    float targetWidth, float targetHeight, ObjectFit objectFit,
                    bool clip, Repeat repeat) {
  SkSize intrinsicSize = svg->containerSize();
  if (intrinsicSize.isEmpty()) {
    svg->setContainerSize(SkSize::Make(targetWidth, targetHeight));
    intrinsicSize = SkSize::Make(targetWidth, targetHeight);
  }

  FitTransform tf =
      computeFitTransform(intrinsicSize.width(), intrinsicSize.height(),
                          targetWidth, targetHeight, objectFit);

  float tileW = intrinsicSize.width() * tf.scaleX;
  float tileH = intrinsicSize.height() * tf.scaleY;
  if (tileW <= 0.0f || tileH <= 0.0f)
    return;

  SkAutoCanvasRestore restore(canvas, true);

  bool isRepeating = (repeat != Repeat::NO_REPEAT) &&
                     (objectFit != ObjectFit::FILL) &&
                     (objectFit != ObjectFit::COVER);

  bool shouldClip = clip && (objectFit == ObjectFit::COVER ||
                             objectFit == ObjectFit::NONE || isRepeating);

  if (shouldClip) {
    canvas->clipRect(SkRect::MakeWH(targetWidth, targetHeight));
  }

  if (!isRepeating) {
    canvas->translate(tf.translateX, tf.translateY);
    canvas->scale(tf.scaleX, tf.scaleY);
    svg->render(canvas);
    return;
  }

  SkPictureRecorder recorder;
  SkCanvas *recordingCanvas =
      recorder.beginRecording(intrinsicSize.width(), intrinsicSize.height());
  svg->render(recordingCanvas);
  sk_sp<SkPicture> picture = recorder.finishRecordingAsPicture();

  bool repX = (repeat == Repeat::REPEAT || repeat == Repeat::REPEAT_X);
  bool repY = (repeat == Repeat::REPEAT || repeat == Repeat::REPEAT_Y);

  SkTileMode tileX = repX ? SkTileMode::kRepeat : SkTileMode::kDecal;
  SkTileMode tileY = repY ? SkTileMode::kRepeat : SkTileMode::kDecal;

  float offsetX =
      repX ? computeCenteredTileStart(targetWidth, tileW) : tf.translateX;
  float offsetY =
      repY ? computeCenteredTileStart(targetHeight, tileH) : tf.translateY;

  SkMatrix localMatrix;
  localMatrix.setScale(tf.scaleX, tf.scaleY);
  localMatrix.postTranslate(offsetX, offsetY);

  SkRect tileBounds =
      SkRect::MakeWH(intrinsicSize.width(), intrinsicSize.height());
  sk_sp<SkShader> shader = picture->makeShader(
      tileX, tileY, SkFilterMode::kLinear, &localMatrix, &tileBounds);

  SkPaint paint;
  paint.setShader(shader);
  canvas->drawRect(SkRect::MakeWH(targetWidth, targetHeight), paint);
}

static void drawRaster(SkCanvas *canvas, const sk_sp<SkImage> &raster,
                       float targetWidth, float targetHeight,
                       ObjectFit objectFit, bool clip, Repeat repeat) {
  float intrinsicW = static_cast<float>(raster->width());
  float intrinsicH = static_cast<float>(raster->height());
  if (intrinsicW <= 0.0f || intrinsicH <= 0.0f)
    return;

  FitTransform tf = computeFitTransform(intrinsicW, intrinsicH, targetWidth,
                                        targetHeight, objectFit);

  SkAutoCanvasRestore restore(canvas, true);

  bool isRepeating = (repeat != Repeat::NO_REPEAT) &&
                     (objectFit != ObjectFit::FILL) &&
                     (objectFit != ObjectFit::COVER);

  bool shouldClip = clip && (objectFit == ObjectFit::COVER ||
                             objectFit == ObjectFit::NONE || isRepeating);

  if (shouldClip) {
    canvas->clipRect(SkRect::MakeWH(targetWidth, targetHeight));
  }

  SkSamplingOptions sampling(SkFilterMode::kLinear, SkMipmapMode::kLinear);

  if (!isRepeating) {
    canvas->translate(tf.translateX, tf.translateY);
    canvas->scale(tf.scaleX, tf.scaleY);
    canvas->drawImage(raster, 0.0f, 0.0f, sampling);
    return;
  }

  bool repX = (repeat == Repeat::REPEAT || repeat == Repeat::REPEAT_X);
  bool repY = (repeat == Repeat::REPEAT || repeat == Repeat::REPEAT_Y);

  SkTileMode tileX = repX ? SkTileMode::kRepeat : SkTileMode::kDecal;
  SkTileMode tileY = repY ? SkTileMode::kRepeat : SkTileMode::kDecal;

  float tileW = intrinsicW * tf.scaleX;
  float tileH = intrinsicH * tf.scaleY;

  float offsetX =
      repX ? computeCenteredTileStart(targetWidth, tileW) : tf.translateX;
  float offsetY =
      repY ? computeCenteredTileStart(targetHeight, tileH) : tf.translateY;

  SkMatrix localMatrix = SkMatrix::Scale(tf.scaleX, tf.scaleY);
  localMatrix.postTranslate(offsetX, offsetY);

  SkPaint paint;
  paint.setShader(raster->makeShader(tileX, tileY, sampling, localMatrix));
  canvas->drawRect(SkRect::MakeWH(targetWidth, targetHeight), paint);
}

static void drawLottie(SkCanvas *canvas,
                       const sk_sp<skottie::Animation> &lottie,
                       float targetWidth, float targetHeight,
                       ObjectFit objectFit, bool clip, Repeat repeat,
                       double progress) {
  lottie->seek(progress);

  SkSize intrinsicSize = lottie->size();
  float intrinsicWidth = intrinsicSize.width();
  float intrinsicHeight = intrinsicSize.height();

  if (intrinsicWidth <= 0.0f || intrinsicHeight <= 0.0f)
    return;

  FitTransform tf = computeFitTransform(intrinsicWidth, intrinsicHeight,
                                        targetWidth, targetHeight, objectFit);

  float tileW = intrinsicWidth * tf.scaleX;
  float tileH = intrinsicHeight * tf.scaleY;
  if (tileW <= 0.0f || tileH <= 0.0f)
    return;

  SkAutoCanvasRestore restore(canvas, true);

  bool isRepeating = (repeat != Repeat::NO_REPEAT) &&
                     (objectFit != ObjectFit::FILL) &&
                     (objectFit != ObjectFit::COVER);

  bool shouldClip = clip && (objectFit == ObjectFit::COVER ||
                             objectFit == ObjectFit::NONE || isRepeating);

  if (shouldClip) {
    canvas->clipRect(SkRect::MakeWH(targetWidth, targetHeight));
  }

  SkRect dstBounds = SkRect::MakeWH(intrinsicWidth, intrinsicHeight);

  if (!isRepeating) {
    canvas->translate(tf.translateX, tf.translateY);
    canvas->scale(tf.scaleX, tf.scaleY);
    lottie->render(canvas, &dstBounds);
    return;
  }

  SkPictureRecorder recorder;
  SkCanvas *recordingCanvas =
      recorder.beginRecording(intrinsicWidth, intrinsicHeight);
  lottie->render(recordingCanvas, &dstBounds);
  sk_sp<SkPicture> picture = recorder.finishRecordingAsPicture();

  bool repX = (repeat == Repeat::REPEAT || repeat == Repeat::REPEAT_X);
  bool repY = (repeat == Repeat::REPEAT || repeat == Repeat::REPEAT_Y);

  SkTileMode tileX = repX ? SkTileMode::kRepeat : SkTileMode::kDecal;
  SkTileMode tileY = repY ? SkTileMode::kRepeat : SkTileMode::kDecal;

  float offsetX =
      repX ? computeCenteredTileStart(targetWidth, tileW) : tf.translateX;
  float offsetY =
      repY ? computeCenteredTileStart(targetHeight, tileH) : tf.translateY;

  SkMatrix localMatrix;
  localMatrix.setScale(tf.scaleX, tf.scaleY);
  localMatrix.postTranslate(offsetX, offsetY);

  SkRect tileBounds = SkRect::MakeWH(intrinsicWidth, intrinsicHeight);
  sk_sp<SkShader> shader = picture->makeShader(
      tileX, tileY, SkFilterMode::kLinear, &localMatrix, &tileBounds);

  SkPaint paint;
  paint.setShader(shader);
  canvas->drawRect(SkRect::MakeWH(targetWidth, targetHeight), paint);
}

static void drawTileNode(SkCanvas *canvas, const TileNode &node,
                         float targetWidth, float targetHeight, double angle,
                         bool clip) {
  if (node.asset == 0 || targetWidth <= 0.0f || targetHeight <= 0.0f) {
    return;
  }

  SkAutoCanvasRestore restoreGuard(canvas, true);

  if (node.flipH || node.flipV || angle != 0.0) {
    canvas->translate(targetWidth * 0.5f, targetHeight * 0.5f);

    if (angle != 0.0) {
      canvas->rotate(static_cast<float>(angle * (180.0 / std::numbers::pi)));
    }

    if (node.flipH || node.flipV) {
      canvas->scale(node.flipH ? -1.0f : 1.0f, node.flipV ? -1.0f : 1.0f);
    }

    canvas->translate(-targetWidth * 0.5f, -targetHeight * 0.5f);
  }

  auto &gameRenderer = GameRenderer::getInstance();

  if (node.asset > 0) {
    auto &imageCache = gameRenderer.getImageCacheInternal();
    const auto imageIt = imageCache.find(node.asset);
    if (imageIt != imageCache.end()) {
      std::visit(
          [&](const auto &image) {
            using T = std::decay_t<decltype(image)>;
            if constexpr (std::is_same_v<T, sk_sp<SkSVGDOM>>) {
              drawSVG(canvas, image, targetWidth, targetHeight, node.objectFit,
                      clip, node.repeat);
            } else {
              drawRaster(canvas, image, targetWidth, targetHeight,
                         node.objectFit, clip, node.repeat);
            }
          },
          imageIt->second);
      return;
    }
  }

  auto &lottieCache = gameRenderer.getLottieCacheInternal();
  const auto lottieIt = lottieCache.find(node.asset);
  if (lottieIt != lottieCache.end() && lottieIt->second) {
    drawLottie(canvas, lottieIt->second, targetWidth, targetHeight,
               node.objectFit, clip, node.repeat, node.progress);
  }
}

static void drawTileGrid(SkCanvas *canvas, const TileGrid &tile,
                         float targetWidth, float targetHeight, double angle,
                         bool clip) {

  __android_log_print(ANDROID_LOG_INFO, "GameMethods", "drawTileGrid: begin");

  if (tile.cols < 1.0 || tile.cells.empty()) {
    return;
  }

  SkAutoCanvasRestore outerRestore(canvas, true);

  if (angle != 0.0) {
    canvas->translate(targetWidth * 0.5f, targetHeight * 0.5f);
    canvas->rotate(static_cast<float>(angle * (180.0 / std::numbers::pi)));
    canvas->translate(-targetWidth * 0.5f, -targetHeight * 0.5f);
  }

  const size_t cols = static_cast<size_t>(tile.cols);
  const size_t totalCells = tile.cells.size();
  const size_t rows = (totalCells + cols - 1) / cols;
  const float cellHeight = targetHeight / static_cast<float>(rows);

  __android_log_print(
      ANDROID_LOG_INFO, "GameMethods",
      "drawTileGrid: cols=%.0f cells=%zu rows=%zu w=%.1f h=%.1f", tile.cols,
      tile.cells.size(), rows, targetWidth, targetHeight);

  for (size_t rowIdx = 0; rowIdx < rows; ++rowIdx) {
    const size_t rowStart = rowIdx * cols;
    const size_t rowCount = std::min(cols, totalCells - rowStart);
    const float cellWidth = targetWidth / static_cast<float>(rowCount);
    const float y = static_cast<float>(rowIdx) * cellHeight;

    for (size_t colIdx = 0; colIdx < rowCount; ++colIdx) {
      const TileNode &node = tile.cells[rowStart + colIdx];
      if (node.asset == 0.0) {
        continue;
      }

      SkAutoCanvasRestore cellRestore(canvas, true);
      canvas->translate(static_cast<float>(colIdx) * cellWidth, y);

      __android_log_print(ANDROID_LOG_INFO, "GameMethods",
                          "drawTileGrid -> drawTileNode: r=%zu c=%zu "
                          "asset=%.0f cw=%.1f ch=%.1f",
                          rowIdx, colIdx, node.asset, cellWidth, cellHeight);

      drawTileNode(canvas, node, cellWidth, cellHeight, 0.0, clip);
    }
  }
}

void drawAsset(SkCanvas *canvas, const std::variant<TileGrid, TileNode> &tile,
               float targetWidth, float targetHeight, double angle, bool clip) {
  std::visit(
      [=](const auto &item) {
        using T = std::decay_t<decltype(item)>;
        if constexpr (std::is_same_v<T, TileGrid>) {
          drawTileGrid(canvas, item, targetWidth, targetHeight, angle, clip);
        } else if constexpr (std::is_same_v<T, TileNode>) {
          drawTileNode(canvas, item, targetWidth, targetHeight, angle, clip);
        }
      },
      tile);
}

static void updateNodeProgress(TileNode &node, const double deltaTime) {
  if (node.asset < 0) {
    auto &lottieCache = GameRenderer::getInstance().getLottieCacheInternal();
    const auto it = lottieCache.find(node.asset);

    if (it != lottieCache.end() && it->second && node.speed > 0.0) {
      const double duration = it->second->duration();
      if (duration <= 0.0) {
        return;
      }

      const double nextProgress =
          node.progress + (deltaTime * node.speed) / duration;

      if (node.loop) {
        node.progress = std::fmod(nextProgress, 1.0);
        if (node.progress < 0.0) {
          node.progress += 1.0;
        }
      } else {
        node.progress = std::min(nextProgress, 1.0);
      }
    }
  } else if (node.progress != 0.0) {
    node.progress = 0.0;
  }
}

void updateProgress(std::variant<TileGrid, TileNode> &tile,
                    const double deltaTime) {
  std::visit(
      [deltaTime](auto &item) {
        using T = std::decay_t<decltype(item)>;
        if constexpr (std::is_same_v<T, TileNode>) {
          updateNodeProgress(item, deltaTime);
        } else if constexpr (std::is_same_v<T, TileGrid>) {
          for (TileNode &cell : item.cells) {
            updateNodeProgress(cell, deltaTime);
          }
        }
      },
      tile);
}
} // namespace margelo::nitro::rngine::AssetUtils
