class RatePolicy:
    def calculate(self, hours: float, vehicle):
        raise NotImplementedError


class HourlyRatePolicy(RatePolicy):
    def __init__(self, car_rate=20, moto_rate=10):
        self.car_rate = car_rate
        self.moto_rate = moto_rate

    def calculate(self, hours: float, vehicle):
        hours = max(1, hours)
        if vehicle.get_type() == "Car":
            return self.car_rate * hours
        return self.moto_rate * hours


class FlatRatePolicy(RatePolicy):
    def __init__(self, flat_amount=50):
        self.flat_amount = flat_amount

    def calculate(self, hours: float, vehicle):
        return self.flat_amount
