#pragma once

#include <string_view>

namespace events::bus {

inline constexpr std::string_view kExchange = "events.topic";

inline constexpr std::string_view kQueueNotifications = "events.notifications";
inline constexpr std::string_view kQueueReadModel = "events.read-model";

inline constexpr std::string_view kUserRegistered = "user.registered";
inline constexpr std::string_view kEventCreated = "event.created";
inline constexpr std::string_view kRegistrationCreated = "registration.created";
inline constexpr std::string_view kRegistrationCancelled = "registration.cancelled";

}  // namespace events::bus
