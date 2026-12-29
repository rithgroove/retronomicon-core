#pragma once

#include "retronomicon/asset/font_asset.h"
#include "retronomicon/asset/image_asset.h"
#include "retronomicon/graphics/texture/i_texture_factory.h"

namespace retronomicon::manager {

// Existing backend managers are texture factories. Keep their public base name.
using TextureManager = graphics::ITextureFactory;

} // namespace retronomicon::manager
