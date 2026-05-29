from models.vehicle import Car, Motorcycle
from models.spot import ParkingSpot
from models.parking_lot import ParkingLot
from models.rates import HourlyRatePolicy, FlatRatePolicy

def build_parking_lot():
    spots = [
        ParkingSpot("A1", "CAR"),
        ParkingSpot("A2", "CAR"),
        ParkingSpot("M1", "MOTO"),
        ParkingSpot("X1", "ANY"),
    ]

    policy = HourlyRatePolicy(car_rate=25, moto_rate=12)
    # policy = FlatRatePolicy(flat_amount=50)

    return ParkingLot(spots, policy)

def main():
    lot = build_parking_lot()

    while True:
        print("\nMENU")
        print("1. Registrar entrada")
        print("2. Registrar salida")
        print("3. Ver ocupación")
        print("4. Ver tickets activos")
        print("5. Salir")

        op = input("Opción: ")

        if op == "1":
            plate = input("Placas: ")
            vtype = input("Tipo (Car/Motorcycle): ")

            try:
                v = Car(plate) if vtype == "Car" else Motorcycle(plate)
                t = lot.enter(v)
                print(f"Entrada registrada. Ticket #{t.get_id()}, spot={t.get_spot().get_id()}")
            except Exception as e:
                print("Error:", e)

        elif op == "2":
            tid = int(input("Ticket ID: "))
            hours = float(input("Horas simuladas: "))

            try:
                cost = lot.exit(tid, hours)
                print(f"Salida registrada. Costo = ${cost}")
            except Exception as e:
                print("Error:", e)

        elif op == "3":
            free, occ = lot.get_occupancy()
            print(f"Lugares libres={free}, ocupados={occ}")

        elif op == "4":
            tickets = lot.get_active_tickets()
            print("Tickets activos:", [t.get_id() for t in tickets])

        elif op == "5":
            print("Saliendo")
            break

        else:
            print("Opción inválida")

if __name__ == "__main__":
    main()
