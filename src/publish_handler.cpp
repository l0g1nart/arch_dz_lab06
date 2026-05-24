#include "publish_handler.hpp"

#include "consumers.hpp"
#include "event_publisher.hpp"
#include "event_types.hpp"

#include <userver/components/component_context.hpp>
#include <userver/formats/json.hpp>
#include <userver/formats/json/serialize.hpp>
#include <userver/formats/json/value_builder.hpp>
#include <userver/http/common_headers.hpp>
#include <userver/server/handlers/exceptions.hpp>
#include <userver/utils/datetime.hpp>
#include <userver/utils/uuid4.hpp>

namespace events::bus {

namespace {

void JsonResp(server::http::HttpRequest& req) {
    req.GetHttpResponse().SetContentType(http::content_type::kApplicationJson);
}

std::string ErrMsg(std::string_view msg) {
    formats::json::ValueBuilder jb;
    jb["detail"] = msg;
    return formats::json::ToString(jb.ExtractValue());
}

}  // namespace

PublishHandler::PublishHandler(const components::ComponentConfig& config, const components::ComponentContext& context)
    : HttpHandlerBase(config, context), publisher_{context.FindComponent<EventPublisher>()} {}

ReadModelHandler::ReadModelHandler(const components::ComponentConfig& config, const components::ComponentContext& context)
    : HttpHandlerBase(config, context), read_model_{context.FindComponent<ReadModelConsumer>()} {}

NotificationsLogHandler::NotificationsLogHandler(
    const components::ComponentConfig& config,
    const components::ComponentContext& context)
    : HttpHandlerBase(config, context), notifications_{context.FindComponent<NotificationsConsumer>()} {}

std::string PublishHandler::HandleRequest(server::http::HttpRequest& request, server::request::RequestContext&) const {
    JsonResp(request);
    formats::json::Value body;
    try {
        body = formats::json::FromString(request.RequestBody());
    } catch (...) {
        throw server::handlers::ClientError{server::handlers::ExternalBody{ErrMsg("Некорректный JSON")}};
    }

    const auto event_type = body["event_type"].As<std::string>();
    if (event_type.empty()) {
        throw server::handlers::ClientError{server::handlers::ExternalBody{ErrMsg("Обязателен event_type")}};
    }

    formats::json::ValueBuilder envelope(formats::json::Type::kObject);
    envelope["event_id"] = body["event_id"].As<std::string>(utils::generators::GenerateUuid());
    envelope["event_type"] = event_type;
    envelope["occurred_at"] = utils::datetime::Timestring(utils::datetime::Now());
    envelope["payload"] = body["payload"];

    const auto json = formats::json::ToString(envelope.ExtractValue());
    publisher_.Publish(event_type, json);

    request.SetResponseStatus(static_cast<server::http::HttpStatus>(202));
    formats::json::ValueBuilder ok;
    ok["status"] = "published";
    ok["routing_key"] = event_type;
    return formats::json::ToString(ok.ExtractValue());
}

std::string ReadModelHandler::HandleRequest(server::http::HttpRequest& request, server::request::RequestContext&) const {
    JsonResp(request);
    formats::json::ValueBuilder arr(formats::json::Type::kArray);
    for (const auto& ev : read_model_.GetEvents()) {
        formats::json::ValueBuilder o;
        o["event_id"] = ev.event_id;
        o["title"] = ev.title;
        o["participants"] = ev.participants;
        arr.PushBack(std::move(o));
    }
    return formats::json::ToString(arr.ExtractValue());
}

std::string NotificationsLogHandler::HandleRequest(
    server::http::HttpRequest& request,
    server::request::RequestContext&) const {
    JsonResp(request);
    formats::json::ValueBuilder arr(formats::json::Type::kArray);
    for (const auto& line : notifications_.GetLog()) {
        arr.PushBack(line);
    }
    return formats::json::ToString(arr.ExtractValue());
}

}  // namespace events::bus
