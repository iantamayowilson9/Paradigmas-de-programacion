from datetime import datetime

class Ticket:
    def __init__(self, ticket_id: int, vehicle, spot, entry_time: datetime):
        self._ticket_id = ticket_id
        self._vehicle = vehicle
        self._spot = spot
        self._entry_time = entry_time
        self._exit_time = None
        self._status = "ACTIVE"

    def close(self, exit_time: datetime):
        self._exit_time = exit_time
        self._status = "CLOSED"

    def get_duration_hours(self):
        if not self._exit_time:
            return 0
        delta = self._exit_time - self._entry_time
        return round(delta.total_seconds() / 3600, 2)

    def get_id(self):
        return self._ticket_id

    def get_vehicle(self):
        return self._vehicle

    def get_spot(self):
        return self._spot

    def is_active(self):
        return self._status == "ACTIVE"
