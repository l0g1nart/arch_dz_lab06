#pragma once

#include <memory>
#include <string>
#include <string_view>

#include <userver/components/component.hpp>
#include <userver/components/loggable_component_base.hpp>
#include <userver/rabbitmq.hpp>
#include <userver/utest/using_namespace_userver.hpp>

namespace events::bus {

class EventPublisher final : public components::LoggableComponentBase {
public:
    static constexpr std::string_view kName = "events-publisher";

    EventPublisher(const components::ComponentConfig& config, const components::ComponentContext& context);

    void Publish(std::string_view routing_key, std::string body);

    static yaml_config::Schema GetStaticConfigSchema();

private:
    std::shared_ptr<urabbitmq::Client> client_;
};

EventPublisher& GetPublisher();

}  // namespace events::bus
