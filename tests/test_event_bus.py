"""HTTP-тест шины событий lab6 (не producer — только проверка API)."""
import os
import time
import uuid

import pytest
import requests

BASE = os.environ.get("EVENTS_BUS_BASE", "http://127.0.0.1:8096").rstrip("/")
EVENT_ID = f"660e8400-e29b-41d4-a716-{uuid.uuid4().hex[:12]}"


def _wait_read_model(predicate, timeout=10.0):
    deadline = time.time() + timeout
    while time.time() < deadline:
        r = requests.get(f"{BASE}/read-model/events", timeout=2)
        if r.status_code == 200 and predicate(r.json()):
            return r.json()
        time.sleep(0.3)
    raise AssertionError("read-model condition not met in time")


def test_event_created_updates_read_model():
    r = requests.post(
        f"{BASE}/publish",
        json={
            "event_type": "event.created",
            "payload": {
                "event_id": EVENT_ID,
                "title": "Bus Test",
                "starts_at": "2026-05-20T18:00:00Z",
                "organizer_login": "tester",
                "capacity": 10,
            },
        },
        timeout=5,
    )
    assert r.status_code == 202

    data = _wait_read_model(lambda items: any(e.get("event_id") == EVENT_ID for e in items))
    row = next(e for e in data if e["event_id"] == EVENT_ID)
    assert row["title"] == "Bus Test"
    assert row["participants"] == 0


def test_registration_created_increments_participants():
    requests.post(
        f"{BASE}/publish",
        json={
            "event_type": "registration.created",
            "payload": {
                "registration_id": str(uuid.uuid4()),
                "event_id": EVENT_ID,
                "user_login": "bob",
            },
        },
        timeout=5,
    )

    data = _wait_read_model(
        lambda items: any(
            e.get("event_id") == EVENT_ID and e.get("participants", 0) >= 1 for e in items
        )
    )
    row = next(e for e in data if e["event_id"] == EVENT_ID)
    assert row["participants"] >= 1
