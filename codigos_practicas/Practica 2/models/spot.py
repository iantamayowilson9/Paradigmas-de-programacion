class ParkingSpot:
    def __init__(self, spot_id: str, allowed: str):
        self._spot_id = spot_id
        self._allowed = allowed  # "CAR", "MOTO", "ANY"
        self._occupied = False
        self._current_vehicle = None

    def is_available_for(self, vehicle):
        if self._occupied:
            return False
        vtype = vehicle.get_type().upper()
        return self._allowed == "ANY" or self._allowed == vtype

    def park(self, vehicle):
        if not self.is_available_for(vehicle):
            raise ValueError("Spot no disponible para este vehículo")
        self._occupied = True
        self._current_vehicle = vehicle

    def release(self):
        self._occupied = False
        self._current_vehicle = None

    def is_occupied(self):
        return self._occupied

    def get_id(self):
        return self._spot_id
