# Hospital Appointment Scheduler

Console program for Project A3. It books patients with three doctors across eight daily time slots, stops two people from taking the same slot, and keeps each patient's bill.

Slots run from 1 to 8:

| Slot | Time |
| --- | --- |
| 1 | 09:00 |
| 2 | 10:00 |
| 3 | 11:00 |
| 4 | 12:00 |
| 5 | 13:00 |
| 6 | 14:00 |
| 7 | 15:00 |
| 8 | 16:00 |

## Rules

- Three doctors, types `G` (General), `C` (Child), and `H` (Heart).
- Up to 30 patients. Patient IDs cannot be duplicated, and `0` means a free slot.
- Age must be 0 to 120. A child doctor accepts patients under 15 only.
- Patients aged 60 or more pay 25% less. Cancelling removes that same fee.
- A patient cannot hold the same slot number with two doctors.
- Slot numbers must be 1 to 8. The doctor must exist, and the patient must be registered first.

## Build and run

Open `HospitalAppointmentScheduler.slnx` in Visual Studio and run the console app.

Or from a terminal, with g++:

```bash
g++ -std=c++20 -o HospitalAppointmentScheduler main.cpp
```

Start with **Registration**: set up the 3 doctors, then register patients, then use **Booking and Cancelling** and **Billing and Reports**.
