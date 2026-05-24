# Event-Driven архитектура (вариант 22)

## Компоненты

```
┌─────────────────┐     команды      ┌──────────────────┐
│  Command API    │ ───────────────► │  MongoDB (write) │
│  (lab5 userver) │                  └────────┬─────────┘
└────────┬────────┘                           │
         │ publish domain events              │
         ▼                                    │
┌─────────────────┐      topic exchange      │
│    RabbitMQ     │ ◄── events.topic ────────┘
│  (lab6 bus)     │
└────────┬────────┘
         │
    ┌────┴────┐
    ▼         ▼
┌─────────┐ ┌──────────────┐
│ Notif.  │ │ Read-model   │  ← CQRS read side (lab6)
│Consumer │ │ Consumer     │
└─────────┘ └──────────────┘
```

- **Command Service (lab5):** REST + MongoDB + Redis cache — write model и синхронные запросы.
- **Event Bus (lab6):** `userver::rabbitmq` — producer и consumers.
- **Read model (lab6):** проекция в памяти (демо); в проде — отдельная MongoDB/Redis коллекция.

## События и подписчики

| Событие | Кто публикует | Кто слушает | Зачем |
|---------|---------------|-------------|-------|
| `user.registered` | API после `POST /users` | Notifications | email/push welcome |
| `event.created` | API после `POST /events` | Read-model | обновить витрину `GET /events` |
| `registration.created` | API после регистрации | Notifications + Read-model | письмо + счётчик мест |
| `registration.cancelled` | API после отмены | Notifications + Read-model | освобождение места |

## RabbitMQ

| Элемент | Значение |
|---------|----------|
| Exchange | `events.topic`, type **topic** |
| Очередь `events.notifications` | binding: `user.registered`, `registration.created`, `registration.cancelled` |
| Очередь `events.read-model` | binding: `event.created`, `registration.created`, `registration.cancelled` |
| Гарантия | **at-least-once** (ack после `Process`; при сбое — requeue) |
| Идемпотентность | consumer проверяет `event_id` (в проде) |

Topic exchange выбран, чтобы маршрутизировать разные типы событий одним каналом без дублирования fanout всем подписчикам.

## CQRS

| Сторона | Где | Операции |
|---------|-----|----------|
| **Command (write)** | lab5 API + MongoDB | `POST /users`, `POST /events`, регистрация |
| **Query (read)** | lab5 API + Redis cache | `GET /events`, `GET /users/{login}` |
| **Async read projection** | lab6 ReadModelConsumer | агрегат `participants` по `event_id` для аналитики/витрины |

События **синхронизируют** read-модель асинхронно: после `event.created` consumer добавляет карточку; после `registration.*` — меняет `participants`.

Команды не читают read-model напрямую — только публикуют факты.

## Метрики

- `rabbitmq` / userver: `redis.timings`-аналог для AMQP
- Lag очереди: RabbitMQ Management UI (`:15672`)
- Hit rate read API — lab5 `X-Cache`
