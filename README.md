# ДЗ 06 — Event-Driven + CQRS (вариант 22)

Шина событий на **Yandex userver** и **RabbitMQ** (C++ producer/consumers).

## Стек

| Компонент | Технология |
|-----------|------------|
| Message broker | RabbitMQ 3 (topic exchange) |
| Producer / Consumers | **userver::rabbitmq** (C++) |
| Command API | MongoDB + Redis (отдельный сервис, порт 8000) |

## Файлы

| Файл | Описание |
|------|----------|
| `event_driven_design.md` | Архитектура, CQRS, RabbitMQ |
| `event_catalog.md` | Каталог событий и payload |
| `src/event_publisher.*` | Producer (публикация в exchange) |
| `src/consumers.*` | Consumers: уведомления и read-model |
| `src/publish_handler.*` | HTTP `POST /publish` для тестов |
| `docker-compose.yaml` | RabbitMQ + events-bus |

## Подготовка userver (для Docker)

```powershell
git clone --depth 1 --branch v2.8 https://github.com/userver-framework/userver.git third_party/userver
```

## Запуск

```powershell
docker compose up --build -d
```

- Event Bus API: http://127.0.0.1:8096
- RabbitMQ UI: http://127.0.0.1:15672 (guest/guest)

### Публикация события (producer)

```powershell
$body = @{
  event_type = "event.created"
  payload = @{
    event_id = "660e8400-e29b-41d4-a716-446655440101"
    title = "Demo Meetup"
    starts_at = "2026-05-20T18:00:00Z"
    organizer_login = "alice"
    capacity = 50
  }
} | ConvertTo-Json -Depth 5

Invoke-RestMethod -Method Post -Uri http://127.0.0.1:8096/publish -Body $body -ContentType application/json
```

### Read-model (CQRS projection)

```powershell
Invoke-RestMethod http://127.0.0.1:8096/read-model/events
Invoke-RestMethod http://127.0.0.1:8096/notifications/log
```

### Интеграционный тест (HTTP, опционально)

```powershell
pip install requests pytest
python -m pytest tests\test_event_bus.py -v
```
