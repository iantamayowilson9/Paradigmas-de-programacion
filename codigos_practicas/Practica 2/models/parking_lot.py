from datetime import datetime
from .ticket import Ticket

class ParkingLot:
    def __init__(self, spots, rate_policy):
        self._spots = spots
        self._active_tickets = {}
        self._next_ticket_id = 1
        self._rate_policy = rate_policy
        self._total_revenue = 0

    def enter(self, vehicle):
        for spot in self._spots:
            if spot.is_available_for(vehicle):
                spot.park(vehicle)
                t = Ticket(self._next_ticket_id, vehicle, spot, datetime.now())
                self._active_tickets[self._next_ticket_id] = t
                self._next_ticket_id += 1
                return t

        raise ValueError("Estacionamiento lleno o sin lugares compatibles")

    def exit(self, ticket_id: int, hours: float):
        if ticket_id not in self._active_tickets:
            raise ValueError("Ticket no encontrado")

        ticket = self._active_tickets[ticket_id]
        if not ticket.is_active():
            raise ValueError("Ticket ya cerrado")

        # simular tiempo
        ticket.close(ticket._entry_time.replace(hour=ticket._entry_time.hour + int(hours)))

        cost = self._rate_policy.calculate(vehicle, hours)

        cost = self._rate_policy.calculate(hours, ticket.get_vehicle())
        ticket.get_spot().release()

        self._total_revenue += cost
        del self._active_tickets[ticket_id]

        return cost

    def get_occupancy(self):
        occupied = sum(1 for s in self._spots if s.is_occupied())
        free = len(self._spots) - occupied
        return free, occupied

    def get_active_tickets(self):
        return list(self._active_tickets.values())
