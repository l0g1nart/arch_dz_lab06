# Каталог событий (вариант 22 — Eventbrite)

Формат envelope (JSON):

```json
{
  "event_id": "uuid",
  "event_type": "event.created",
  "occurred_at": "2026-05-15T12:00:00+00:00",
  "payload": { }
}
```

Брокер: **RabbitMQ**, exchange `events.topic` (type **topic**), доставка **at-least-once**.

| event_type | routing key | Producer | Consumers | Payload |
|------------|-------------|----------|-----------|---------|
| `user.registered` | `user.registered` | Command API (lab5) | `events.notifications` | `user_id`, `login`, `first_name`, `last_name` |
| `event.created` | `event.created` | Command API | `events.read-model` | `event_id`, `title`, `starts_at`, `organizer_login`, `capacity` |
| `registration.created` | `registration.created` | Command API | `events.notifications`, `events.read-model` | `registration_id`, `event_id`, `user_login` |
| `registration.cancelled` | `registration.cancelled` | Command API | `events.notifications`, `events.read-model` | `registration_id`, `event_id`, `user_login` |

## Команды → события

| Команда (HTTP) | Событие |
|----------------|---------|
| `POST /users` | `user.registered` |
| `POST /events` | `event.created` |
| `POST /events/{id}/registrations` | `registration.created` |
| `DELETE /events/{id}/registrations/me` | `registration.cancelled` |

## Примеры payload

**user.registered**

```json
{
  "user_id": "550e8400-e29b-41d4-a716-446655440099",
  "login": "alice",
  "first_name": "Алиса",
  "last_name": "Иванова"
}
```

**event.created**

```json
{
  "event_id": "660e8400-e29b-41d4-a716-446655440101",
  "title": "Python Meetup",
  "starts_at": "2026-05-20T18:00:00Z",
  "organizer_login": "alice",
  "capacity": 100
}
```

**registration.created**

```json
{
  "registration_id": "770e8400-e29b-41d4-a716-446655440201",
  "event_id": "660e8400-e29b-41d4-a716-446655440101",
  "user_login": "bob"
}
```
