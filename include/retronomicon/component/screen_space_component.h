#pragma once

#include "retronomicon/component/component.h"

namespace retronomicon::component {

// Marks an entity and its children as UI. They ignore cameras and draw over
// the world. Positions still add up through parents, so attach UI to an entity
// that does not move with the world.
class ScreenSpaceComponent : public Component {};

} // namespace retronomicon::component
