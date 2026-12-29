#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_exception.hpp>
#include <catch2/matchers/catch_matchers_string.hpp>

#include "retronomicon/component/transform_component.h"
#include "retronomicon/entity/entity.h"

#include <memory>
#include <stdexcept>

using namespace retronomicon;
using component::TransformComponent;

TEST_CASE("Second component of the same type is refused with the name of the entity", "[entity]") {
    using Catch::Matchers::ContainsSubstring;
    using Catch::Matchers::MessageMatches;
    auto entity = std::make_shared<entity::Entity>("hero");
    const auto first = entity->addComponent<TransformComponent>(1.0f, 2.0f);
    REQUIRE(first);
    REQUIRE_THROWS_MATCHES(entity->addComponent<TransformComponent>(3.0f, 4.0f), std::logic_error,
                           MessageMatches(ContainsSubstring("hero") && ContainsSubstring("TransformComponent")));
    // The first one stays as it was.
    REQUIRE(entity->getComponent<TransformComponent>() == first);
    REQUIRE(first->getX() == 1.0f);
}

TEST_CASE("Moving a transform keeps its anchor", "[transform]") {
    TransformComponent transform;
    REQUIRE(transform.getAnchorX() == 0.5f);
    REQUIRE(transform.getAnchorY() == 0.5f);
    transform.setAnchor(0.25f, 1.0f);
    transform.setPosition(10, 20);
    REQUIRE(transform.getX() == 10);
    REQUIRE(transform.getY() == 20);
    REQUIRE(transform.getAnchorX() == 0.25f);
    REQUIRE(transform.getAnchorY() == 1.0f);
}
