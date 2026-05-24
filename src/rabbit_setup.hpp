#pragma once

#include <userver/components/component.hpp>
#include <userver/components/loggable_component_base.hpp>
#include <userver/utest/using_namespace_userver.hpp>

namespace events::bus {

class EventsRabbitSetup final : public components::LoggableComponentBase {
public:
    static constexpr std::string_view kName = "events-rabbit-setup";

    EventsRabbitSetup(const components::ComponentConfig& config, const components::ComponentContext& context);

    static yaml_config::Schema GetStaticConfigSchema();
};

}  // namespace events::bus
