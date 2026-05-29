class Vehicle:
    def __init__(self, plate: str, vtype: str):
        if not plate or "-" not in plate:
            raise ValueError("Placas inválidas")
        if vtype not in ("Car", "Motorcycle"):
            raise ValueError("Tipo inválido")

        self._plate = plate
        self._type = vtype

    def get_plate(self):
        return self._plate

    def get_type(self):
        return self._type


class Car(Vehicle):
    def __init__(self, plate: str):
        super().__init__(plate, "Car")


class Motorcycle(Vehicle):
    def __init__(self, plate: str):
        super().__init__(plate, "Motorcycle")
