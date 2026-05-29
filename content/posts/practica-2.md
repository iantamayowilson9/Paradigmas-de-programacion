---
title: "Práctica 02: Simulador de Estacionamiento (POO + Flask)"
date: 2026-04-28
draft: false
---

# Practica 2: Simulador de estacionamiento

**Presenta:** Ian Daniel Tamayo Wilson, 376857  
**Docente:** Jose Carlos Gallegos Mariscal  
**Grupo:** 941  
**Fecha:** Ensenada, B.C. a 28 de Abril de 2026  

---

## 1. Introducción
Este proyecto desarrolla un Simulador de Estacionamiento aplicando los principios esenciales de la Programación Orientada a Objetos (POO). El sistema administra vehículos, lugares y tickets de entrada/salida, garantizando reglas básicas como asignación de espacios, control de ocupación y cálculo de tarifas. El objetivo es construir un modelo orientado a objetos completo —con encapsulación, abstracción, composición, herencia y polimorfismo— y finalmente integrarlo en una interfaz web con Flask siguiendo un patrón MVC simple.

---

## 2. Diseño

### 2.1 Diagrama UML Simple
A continuación se detalla la estructura lógica de las cajas y relaciones implementadas en el sistema:

```text
       ┌───────────────┐                  ┌───────────┐
       │    Vehicle    │◄─────────────────┤    Car    │
       ├───────────────┤                  └───────────┘
       │ - plate: str  │◄─────────────────┐
       │ - type: str   │                  │┌───────────┐
       └───────────────┘                  └┤Motorcycle │
                                           └───────────┘
       ┌───────────────────┐
       │    ParkingSpot    │
       ├───────────────────┤
       │ - spot_id: str    │
       │ - allowed: str    │
       │ - occupied: bool  │
       └───────────────────┘
       
       ┌───────────────────┐
       │      Ticket       │
       ├───────────────────┤
       │ - ticket_id: int  │
       │ - vehicle: Vehicle│
       │ - spot: Spot      │
       │ - entry_time      │
       │ - exit_time       │
       └───────────────────┘

       ┌──────────────────────────────┐
       │          ParkingLot          │          ┌────────────────┐
       ├──────────────────────────────┤          │   RatePolicy   │
       │ - spots: Lista<ParkingSpot>  │─────────►├────────────────┤
       │ - active_tickets: Dict       │          │+calculate(hrs) │
       │ - rate_policy: RatePolicy    │          └────────────────┘
       └──────────────────────────────┘                  ▲
                                                         │
                                              ┌──────────┴─────────┐
                                              │ HourlyRatePolicy   │
                                              └────────────────────┘

          2.2 Clases y Responsabilidades

Vehicle (superclase): Representa un vehículo genérico; sus atributos son placas y tipo, y su responsabilidad es encapsular la información básica del vehículo evitando acceso directo a los atributos internos.  
- Car (subtipo): Es un subtipo de Vehicle cuya responsabilidad es especializar el tipo de vehículo como automóvil y permitir polimorfismo sin duplicar código.  
- Motorcycle (subtipo): Es un subtipo de Vehicle cuya responsabilidad es representar motocicletas y habilitar comportamientos diferenciados en tarifas o compatibilidad de espacios.  
- ParkingSpot: Representa un lugar de estacionamiento; su responsabilidad es validar si un vehículo es compatible con el tipo permitido, administrar su estado (ocupado/libre) y asociarse o liberarse de un vehículo cuando corresponde.  
- Ticket: Representa la estancia de un vehículo dentro del estacionamiento; su responsabilidad es registrar la hora de entrada y salida, mantener el estado del ticket y calcular la duración de la estancia.  
- RatePolicy (interfaz): Define la abstracción para el cálculo de tarifas; su responsabilidad es permitir que distintas políticas de cobro puedan intercambiarse sin modificar el resto del sistema.  
- HourlyRatePolicy (implementación): Implementa RatePolicy calculando el costo según horas y tipo de vehículo; su responsabilidad es aplicar tarifas diferenciadas usando polimorfismo.  
- FlatRatePolicy (implementación): Implementa RatePolicy aplicando una tarifa fija; su responsabilidad es ofrecer una alternativa simple de cobro sin depender de la duración.  
- ParkingLot: Es la clase central del sistema; su responsabilidad es administrar los lugares, asignar spots compatibles, crear y cerrar tickets, calcular costos mediante la política de tarifas y mantener el estado global del estacionamiento.  

3. Evidencia de Conceptos POO
3.1 Encapsulación
Muestra cómo un método valida y protege el estado interno del objeto impidiendo manipulaciones inválidas:  


Python
def park(self, vehicle):
    if not self.is_available_for(vehicle):
        raise ValueError("Spot no disponible para este vehículo")
    self._occupied = True
    self._current_vehicle = vehicle
3.2 Abstracción
Se define una interfaz abstracta (clase base) que establece el contrato para el cálculo de cobros:  

Python
class RatePolicy:
    def calculate(self, hours: float, vehicle):
        raise NotImplementedError
3.3 Composición
La clase central ParkingLot modela una relación de composición al administrar la colección de lugares y el ciclo de vida de los tickets activos:  


Python
class ParkingLot:
    def __init__(self, spots, rate_policy):
        self._spots = spots
        self._active_tickets = {}
        self._next_ticket_id = 1
        self._rate_policy = rate_policy
        self._total_revenue = 0
3.4 Herencia / Subtipos
Se definen jerarquías de clases especializadas que heredan propiedades comunes de la superclase reutilizando lógica:  


Python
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
3.5 Polimorfismo
El cobro invoca la interfaz común sin necesidad de conocer qué algoritmo de cobro específico o tipo de vehículo se está procesando en tiempo de ejecución:  


Python
cost = self._rate_policy.calculate(hours, ticket.get_vehicle())
4. Código Fuente (Módulos del Dominio)
models/vehicle.py
Python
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
models/spot.py
Python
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
models/ticket.py
Python
from datetime import datetime

class Ticket:
    def __init__(self, ticket_id: int, vehicle, spot, entry_time: datetime):
        self._ticket_id = ticket_id
        self._vehicle = vehicle
        self._spot = spot
        self._entry_time = entry_time
        self._exit_time = None
        self.status = "ACTIVE"

    def close(self, exit_time: datetime):
        self._exit_time = exit_time
        self.status = "CLOSED"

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
        return self.status == "ACTIVE"
models/rates.py
Python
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

models/parking_lot.py
Python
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
            
        ticket.close(ticket._entry_time.replace(hour=ticket._entry_time.hour + int(hours)))
        cost = self._rate_policy.calculate(hours, ticket.get_vehicle())
        ticket.get_spot().release()
        self._total_revenue += cost
        del self._active_tickets[ticket_id]
        return cost

    def get_occupancy(self):
        occupied = sum(1 for s in self._spots if s.is_occupied())
        free = len(self._spots) - occupied
        return free, occupied

5. Cuestionario
1. ¿Qué clase concentra la responsabilidad de asignar spots y por qué?
La clase ParkingLot asigna los spots porque es la única entidad que conoce la colección completa de lugares disponibles junto a sus estados, permitiéndole evaluar de forma centralizada cuál de ellos es compatible y se encuentra libre.  

2. ¿Qué invariantes protege tu modelo? (menciona al menos 2).
Exclusividad de Ocupación: Un spot no puede tener asignado más de un vehículo de manera simultánea, dado que solo se procesa el parqueo si pasa la validación de disponibilidad.  
Coherencia de Estancia: Un ticket activo corresponde forzosamente a un vehículo dentro del estacionamiento, impidiendo cerrar el registro contable sin realizar la liberación física del spot asociado.  


3. ¿Dónde se aplica polimorfismo y qué ventaja aporta en tu diseño?
Se aplica en RatePolicy (conmutando entre políticas por hora o fijas) y en las subclases de Vehicle (Car/Motorcycle). La ventaja es la extensibilidad: el sistema puede incorporar nuevas estructuras tarifarias o categorías vehiculares sin alterar la lógica interna del estacionamiento.  

4. ¿Qué parte del sistema pertenece a Model, View y Controller en tu Flask?
Model: Todas las clases del dominio encapsuladas en la carpeta de lógica (Vehicle, ParkingSpot, Ticket, ParkingLot, RatePolicy).  
View: Las plantillas de renderizado HTML dinámico (dashboard.html, entry.html, exit.html, base.html).  
Controller: El módulo ejecutor app.py que administra los endpoints de las rutas Flask (/, /entry, /exit) sirviendo de puente entre el modelo y las vistas.  


6. Referencias
[1] Pallets Projects. Welcome to Flask — Flask Documentation (3.1.x). (2026). URL: https://flask.palletsprojects.com/   
[2] Python Software Foundation. dataclasses — Data Classes. (2026). URL: https://docs.python.org/3/library/dataclasses.html   
[3] M. Fowler. Inversion of Control Containers and the Dependency Injection pattern. (2004). URL: https://martinfowler.com/articles/injection.html   
[4] Python Typing Team. Protocols — typing specification. (2026). URL: https://typing.python.org/en/latest/spec/protocol.html                         