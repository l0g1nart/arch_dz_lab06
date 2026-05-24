#include "consumers.hpp"

#include "event_types.hpp"

#include <userver/formats/json.hpp>
#include <userver/logging/log.hpp>

namespace events::bus {

namespace {

NotificationsConsumer* g_notif = nullptr;
ReadModelConsumer* g_read = nullptr;

}  // namespace

std::vector<std::string> NotificationsConsumer::GetLog() const {
    auto guard = log_.Lock();
    return *guard;
}

NotificationsConsumer::NotificationsConsumer(
    const components::ComponentConfig& config,
    const components::ComponentContext& context)
    : ConsumerComponentBase(config, context) {
    g_notif = this;
}

void NotificationsConsumer::Process(std::string message) {
    LOG_INFO() << "notification: " << message;
    auto guard = log_.Lock();
    guard->push_back(std::move(message));
}

std::vector<ReadModelEvent> ReadModelConsumer::GetEvents() const {
    auto guard = events_.Lock();
    return *guard;
}

void ReadModelConsumer::ApplyEvent(const formats::json::Value& doc) {
    std::string type = doc["event_type"].As<std::string>();
    const auto& pl = doc["payload"];
    auto guard = events_.Lock();

    if (type == std::string{kEventCreated}) {
        ReadModelEvent row;
        row.event_id = pl["event_id"].As<std::string>();
        row.title = pl["title"].As<std::string>();
        row.participants = 0;
        guard->push_back(std::move(row));
    } else if (type == std::string{kRegistrationCreated}) {
        std::string eid = pl["event_id"].As<std::string>();
        for (auto& row : *guard) {
            if (row.event_id == eid) {
                row.participants += 1;
                break;
            }
        }
    } else if (type == std::string{kRegistrationCancelled}) {
        std::string eid = pl["event_id"].As<std::string>();
        for (auto& row : *guard) {
            if (row.event_id == eid && row.participants > 0) {
                row.participants -= 1;
                break;
            }
        }
    }
}

ReadModelConsumer::ReadModelConsumer(const components::ComponentConfig& config, const components::ComponentContext& context)
    : ConsumerComponentBase(config, context) {
    g_read = this;
}

void ReadModelConsumer::Process(std::string message) {
    LOG_INFO() << "read-model: " << message;
    try {
        ApplyEvent(formats::json::FromString(message));
    } catch (const std::exception& ex) {
        LOG_ERROR() << "read-model parse error: " << ex.what();
        throw;
    }
}

NotificationsConsumer& GetNotificationsConsumer() { return *g_notif; }

ReadModelConsumer& GetReadModelConsumer() { return *g_read; }

}  // namespace events::bus
