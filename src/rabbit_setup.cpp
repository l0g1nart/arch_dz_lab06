#include "rabbit_setup.hpp"

#include <chrono>

#include "event_types.hpp"

#include <userver/components/component_context.hpp>
#include <userver/engine/deadline.hpp>
#include <userver/rabbitmq.hpp>
#include <userver/urabbitmq/admin_channel.hpp>
#include <userver/yaml_config/merge_schemas.hpp>

namespace events::bus {

EventsRabbitSetup::EventsRabbitSetup(
    const components::ComponentConfig& config,
    const components::ComponentContext& context)
    : LoggableComponentBase(config, context) {
    const auto rabbit_name = config["rabbit_name"].As<std::string>("events-rabbit");
    auto& rabbit = context.FindComponent<components::RabbitMQ>(rabbit_name);
    auto client = rabbit.GetClient();

    const auto deadline = engine::Deadline::FromDuration(std::chrono::seconds{10});
    auto admin = client->GetAdminChannel(deadline);

    const urabbitmq::Exchange exchange{std::string{kExchange}};
  admin.DeclareExchange(exchange, urabbitmq::Exchange::Type::kTopic, deadline);

    const urabbitmq::Queue q_notifications{std::string{kQueueNotifications}};
    const urabbitmq::Queue q_read_model{std::string{kQueueReadModel}};
    admin.DeclareQueue(q_notifications, deadline);
    admin.DeclareQueue(q_read_model, deadline);

    admin.BindQueue(exchange, q_notifications, std::string{kUserRegistered}, deadline);
    admin.BindQueue(exchange, q_notifications, std::string{kRegistrationCreated}, deadline);
    admin.BindQueue(exchange, q_notifications, std::string{kRegistrationCancelled}, deadline);

    admin.BindQueue(exchange, q_read_model, std::string{kEventCreated}, deadline);
    admin.BindQueue(exchange, q_read_model, std::string{kRegistrationCreated}, deadline);
    admin.BindQueue(exchange, q_read_model, std::string{kRegistrationCancelled}, deadline);
}

yaml_config::Schema EventsRabbitSetup::GetStaticConfigSchema() {
    return yaml_config::MergeSchemas<components::LoggableComponentBase>(R"(
type: object
description: Declare RabbitMQ topology for events bus
additionalProperties: false
properties:
    rabbit_name:
        type: string
        description: Name of components::RabbitMQ instance
)");
}

}  // namespace events::bus
