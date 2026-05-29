from flask import Flask, render_template, request
from models.vehicle import Car, Motorcycle
from models.spot import ParkingSpot
from models.parking_lot import ParkingLot
from models.rates import HourlyRatePolicy

app = Flask(__name__)

# --- MODEL ---
def build_parking_lot():
    spots = [
        ParkingSpot("A1", "CAR"),
        ParkingSpot("A2", "CAR"),
        ParkingSpot("M1", "MOTO"),
        ParkingSpot("X1", "ANY"),
    ]
    policy = HourlyRatePolicy(car_rate=25, moto_rate=12)
    return ParkingLot(spots, policy)

lot = build_parking_lot()


# --- CONTROLLER (RUTAS) ---

@app.route("/")
def dashboard():
    free, occ = lot.get_occupancy()
    tickets = lot.get_active_tickets()
    return render_template("dashboard.html", free=free, occ=occ, tickets=tickets)


@app.route("/entry", methods=["GET"])
def entry_get():
    return render_template("entry.html")


@app.route("/entry", methods=["POST"])
def entry_post():
    plate = request.form.get("plate")
    vtype = request.form.get("type")

    try:
        v = Car(plate) if vtype == "Car" else Motorcycle(plate)
        t = lot.enter(v)
        return render_template("dashboard.html",
                               free=lot.get_occupancy()[0],
                               occ=lot.get_occupancy()[1],
                               tickets=lot.get_active_tickets(),
                               message=f"Entrada registrada. Ticket #{t.get_id()}")
    except Exception as e:
        return render_template("entry.html", error=str(e))


@app.route("/exit", methods=["GET"])
def exit_get():
    return render_template("exit.html")


@app.route("/exit", methods=["POST"])
def exit_post():
    tid = request.form.get("ticket_id")
    hours = request.form.get("hours")

    try:
        tid = int(tid)
        hours = float(hours)
        cost = lot.exit(tid, hours)

        return render_template("dashboard.html",
                               free=lot.get_occupancy()[0],
                               occ=lot.get_occupancy()[1],
                               tickets=lot.get_active_tickets(),
                               message=f"Salida registrada. Costo = ${cost}")
    except Exception as e:
        return render_template("exit.html", error=str(e))


if __name__ == "__main__":
    app.run(debug=True)
