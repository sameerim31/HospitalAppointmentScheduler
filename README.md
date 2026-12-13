# Hospital Appointment Scheduler

A console application that runs a small hospital clinic for one day. It registers three doctors and up to 30 patients, books each patient into a timed slot, stops two patients from taking the same slot, and keeps a running bill for every patient.

The program is written in C++ as a single menu-driven file, `main.cpp`. All clinic data is kept in parallel arrays for the life of the program. Nothing is saved to disk, so the schedule and bills start empty each time the program runs.

## What the program does

The work is split into three modules, matching the menus in the program.

### 1. Registration

- Sets up all three doctors in one step. Each doctor has an ID, a type, and a fee per visit.
- Doctor types are `G` (General), `C` (Child), and `H` (Heart).
- Registers a patient with an ID and an age, up to 30 patients.
- Rejects a duplicate patient ID, an ID of `0`, and an age outside 0 to 120.
- Lists every doctor with type and fee, and every patient with age and current bill.
- Shows one doctor's day: each of the eight slots is either `Free` or the patient ID booked there.

### 2. Booking and cancelling

- Books an appointment from a patient ID, a doctor ID, and a slot number.
- If that slot is already taken, the booking is refused and the free slots for that doctor are listed.
- A child doctor (`C`) accepts only patients under 15.
- A patient aged 60 or older is charged 75% of the doctor's fee (25% off). The charged amount is added to that patient's bill.
- Cancelling clears the slot and subtracts the same fee that was added, including the senior discount when it applies.
- An appointment can be moved to another free slot of the same doctor. The bill does not change, because the doctor and the fee stay the same.
- A patient cannot hold the same slot number with two different doctors. That check runs on both booking and moving.

### 3. Billing and reports

- Shows one patient's bill together with every appointment behind it: doctor, type, slot, time, and the fee charged.
- Prints the full day for all three doctors in one table.
- Finds the busiest doctor, meaning the doctor with the most booked slots. A tie lists every doctor who shares that count.
- Totals the money expected from the appointments currently on the schedule.
- Counts the free slots left for each doctor.
- Searches and lists every appointment for one patient.

## Data stored

The clinic is stored in fixed-size arrays. A slot value of `0` means the slot is free, which is why a patient ID of `0` is not allowed.

| Data | Array | Meaning |
| --- | --- | --- |
| Doctor ID | `docId[3]` | ID of each of the 3 doctors |
| Doctor type | `docType[3]` | `G`, `C`, or `H` |
| Doctor fee | `docFee[3]` | Fee charged for one visit |
| Slot table | `slots[3][8]` | Patient ID in that slot, or `0` if free |
| Patient ID | `patId[30]` | ID of each registered patient |
| Patient age | `patAge[30]` | Age stored in the same position as the patient ID |
| Patient bill | `patBill[30]` | Total charged to that patient so far |

`doctorCount` and `patientCount` record how many doctors and patients have been entered. Doctor and patient IDs are found by scanning these arrays.

## Daily timetable

Slots are numbered 1 to 8. Slot 1 is 09:00 and each later slot is one hour later.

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

## Checks before a booking is saved

A booking is accepted only after these checks, in order:

1. All three doctors are set up, and the patient is already registered.
2. The doctor ID exists, and the slot number is from 1 to 8.
3. If the doctor is type `C`, the patient is under 15.
4. The patient does not already have that same slot number with any doctor.
5. The chosen slot is free. If it is not, the program prints an error and the free slots.

The fee is rounded to the nearest cent before it is added to `patBill`. Cancelling uses the same calculation, so the amount removed matches the amount that was added.

## How to run

Open `HospitalAppointmentScheduler.slnx` in Visual Studio and start the console app (F5).

From a terminal, with g++:

```bash
g++ -std=c++20 -o HospitalAppointmentScheduler main.cpp
```

Use the menus in this order:

1. **Registration** — set up the 3 doctors, then register patients.
2. **Booking and Cancelling** — book, cancel, or move appointments.
3. **Billing and Reports** — read bills, the day schedule, and the summary figures.

Enter `0` to leave a menu. On the main menu, `0` closes the program.

## Project files

| File | Purpose |
| --- | --- |
| `main.cpp` | The full program: data, menus, booking rules, and reports |
| `HospitalAppointmentScheduler.slnx` | Visual Studio solution |
| `HospitalAppointmentScheduler.vcxproj` | C++ console project settings |
| `.gitignore` | Leaves build output and Visual Studio cache files out of Git |
