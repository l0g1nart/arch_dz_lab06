#include "event_publisher.hpp"

#include <chrono>

#include "event_types.hpp"

#include <userver/components/component_context.hpp>
#include <userver/engine/deadline.hpp>
#include <userver/rabbitmq.hpp>
#include <userver/yaml_config/merge_schemas.hpp>

namespace events::bus {

namespace {

EventPublisher* g_publisher = nullptr;

}  // namespace

EventPublisher::EventPublisher(const components::ComponentConfig& config, const components::ComponentContext& context)
    : LoggableComponentBase(config, context),
      client_{context.FindComponent<components::RabbitMQ>(config["rabbit_name"].As<std::string>("events-rabbit"))
                    .GetClient()} {
    g_publisher = this;
}

void EventPublisher::Publish(std::string_view routing_key, std::string body) {
    urabbitmq::Exchange ex{std::string{kExchange}};
    client_->PublishReliable(
        ex,
        std::string{routing_key},
        std::move(body),
        urabbitmq::MessageType::kPersistent,
        engine::Deadline::FromDuration(std::chrono::seconds{5}));
}

EventPublisher& GetPublisher() { return *g_publisher; }

yaml_config::Schema EventPublisher::GetStaticConfigSchema() {
    return yaml_config::MergeSchemas<components::LoggableComponentBase>(R"(
type: object
description: Publish domain events to RabbitMQ
additionalProperties: false
properties:
    rabbit_name:
        type: string
        description: Name of components::RabbitMQ instance
)");
}

}  // namespace events::bus
