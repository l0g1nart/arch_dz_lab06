#include <userver/clients/dns/component.hpp>
#include <userver/rabbitmq.hpp>
#include <userver/components/minimal_server_component_list.hpp>
#include <userver/storages/secdist/component.hpp>
#include <userver/storages/secdist/provider_component.hpp>
#include <userver/testsuite/testsuite_support.hpp>
#include <userver/utils/daemon_run.hpp>
#include <userver/utest/using_namespace_userver.hpp>

#include "consumers.hpp"
#include "event_publisher.hpp"
#include "publish_handler.hpp"
#include "rabbit_setup.hpp"

int main(int argc, char* argv[]) {
    const auto component_list =
        components::MinimalServerComponentList()
            .Append<clients::dns::Component>()
            .Append<components::Secdist>()
            .Append<components::DefaultSecdistProvider>()
            .Append<components::RabbitMQ>("events-rabbit")
            .Append<components::TestsuiteSupport>()
            .Append<events::bus::EventsRabbitSetup>()
            .Append<events::bus::EventPublisher>()
            .Append<events::bus::NotificationsConsumer>()
            .Append<events::bus::ReadModelConsumer>()
            .Append<events::bus::PublishHandler>()
            .Append<events::bus::ReadModelHandler>()
            .Append<events::bus::NotificationsLogHandler>();

    return utils::DaemonMain(argc, argv, component_list);
}
