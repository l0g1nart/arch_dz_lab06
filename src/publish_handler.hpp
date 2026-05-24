#pragma once

#include <userver/components/component.hpp>
#include <userver/server/handlers/http_handler_base.hpp>
#include <userver/utest/using_namespace_userver.hpp>

#include "consumers.hpp"
#include "event_publisher.hpp"

namespace events::bus {

class PublishHandler final : public server::handlers::HttpHandlerBase {
public:
    static constexpr std::string_view kName = "handler-publish";

    PublishHandler(const components::ComponentConfig& config, const components::ComponentContext& context);

    std::string HandleRequest(server::http::HttpRequest& request, server::request::RequestContext&) const override;

private:
    EventPublisher& publisher_;
};

class ReadModelHandler final : public server::handlers::HttpHandlerBase {
public:
    static constexpr std::string_view kName = "handler-read-model";

    ReadModelHandler(const components::ComponentConfig& config, const components::ComponentContext& context);

    std::string HandleRequest(server::http::HttpRequest& request, server::request::RequestContext&) const override;

private:
    ReadModelConsumer& read_model_;
};

class NotificationsLogHandler final : public server::handlers::HttpHandlerBase {
public:
    static constexpr std::string_view kName = "handler-notifications";

    NotificationsLogHandler(const components::ComponentConfig& config, const components::ComponentContext& context);

    std::string HandleRequest(server::http::HttpRequest& request, server::request::RequestContext&) const override;

private:
    NotificationsConsumer& notifications_;
};

}  // namespace events::bus
