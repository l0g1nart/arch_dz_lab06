#pragma once

#include <string>
#include <vector>

#include <userver/concurrent/variable.hpp>
#include <userver/formats/json/value.hpp>
#include <userver/urabbitmq/consumer_component_base.hpp>
#include <userver/utest/using_namespace_userver.hpp>

namespace events::bus {

struct ReadModelEvent {
    std::string event_id;
    std::string title;
    int participants{0};
};

class NotificationsConsumer final : public urabbitmq::ConsumerComponentBase {
public:
    static constexpr std::string_view kName = "consumer-notifications";

    NotificationsConsumer(const components::ComponentConfig& config, const components::ComponentContext& context);

    std::vector<std::string> GetLog() const;

protected:
    void Process(std::string message) override;

private:
    concurrent::Variable<std::vector<std::string>> log_;
};

class ReadModelConsumer final : public urabbitmq::ConsumerComponentBase {
public:
    static constexpr std::string_view kName = "consumer-read-model";

    ReadModelConsumer(const components::ComponentConfig& config, const components::ComponentContext& context);

    std::vector<ReadModelEvent> GetEvents() const;

protected:
    void Process(std::string message) override;

private:
    void ApplyEvent(const formats::json::Value& doc);

    concurrent::Variable<std::vector<ReadModelEvent>> events_;
};

NotificationsConsumer& GetNotificationsConsumer();
ReadModelConsumer& GetReadModelConsumer();

}  // namespace events::bus
