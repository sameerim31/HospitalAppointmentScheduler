// Project A3: Hospital Appointment Scheduler
// Books patients with doctors in time slots, blocks double-booking,
// and keeps each patient's bill.

#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

const int DOCTORS = 3;
const int SLOTS = 8;
const int PATIENTS = 30;

int docId[DOCTORS];
char docType[DOCTORS];
float docFee[DOCTORS];
int slots[DOCTORS][SLOTS];
int patId[PATIENTS];
int patAge[PATIENTS];
float patBill[PATIENTS];

int doctorCount = 0;
int patientCount = 0;

void clearLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearLine();
            return value;
        }
        cout << "  Please enter a whole number.\n";
        cin.clear();
        clearLine();
    }
}

float readFee(const string& prompt) {
    float value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= 0.0f) {
            clearLine();
            return static_cast<float>(round(value * 100.0) / 100.0);
        }
        cout << "  Enter a fee of 0 or more.\n";
        cin.clear();
        clearLine();
    }
}

void pause() {
    cout << "\nPress Enter to continue...";
    clearLine();
}

string typeName(char type) {
    if (type == 'G') return "General";
    if (type == 'C') return "Child";
    if (type == 'H') return "Heart";
    return "Unknown";
}

string slotTime(int slotNumber) {
    int hour = 8 + slotNumber;
    string text = to_string(hour);
    if (hour < 10) text = "0" + text;
    return text + ":00";
}

float visitCharge(int doctorIndex, int patientIndex) {
    float fee = docFee[doctorIndex];
    if (patAge[patientIndex] >= 60) {
        fee = fee * 0.75f;
    }
    return static_cast<float>(round(fee * 100.0) / 100.0);
}

int findDoctor(int id) {
    for (int i = 0; i < doctorCount; i++) {
        if (docId[i] == id) return i;
    }
    return -1;
}

int findPatient(int id) {
    for (int i = 0; i < patientCount; i++) {
        if (patId[i] == id) return i;
    }
    return -1;
}

int doctorAtPatientSlot(int patientId, int slotIndex) {
    for (int d = 0; d < doctorCount; d++) {
        if (slots[d][slotIndex] == patientId) return d;
    }
    return -1;
}

bool doctorsReady() {
    if (doctorCount == DOCTORS) return true;
    cout << "Set up all 3 doctors first (Registration menu).\n";
    return false;
}

void showFreeSlots(int doctorIndex) {
    cout << "Free slots for doctor " << docId[doctorIndex] << ":\n";
    bool any = false;
    for (int s = 0; s < SLOTS; s++) {
        if (slots[doctorIndex][s] == 0) {
            cout << "  Slot " << (s + 1) << " (" << slotTime(s + 1) << ")\n";
            any = true;
        }
    }
    if (!any) cout << "  No free slots.\n";
}

int countBooked(int doctorIndex) {
    int count = 0;
    for (int s = 0; s < SLOTS; s++) {
        if (slots[doctorIndex][s] != 0) count++;
    }
    return count;
}

// ----- Module 1: Registration -----

void setupDoctors() {
    if (doctorCount == DOCTORS) {
        cout << "The 3 doctors are already set up.\n";
        return;
    }

    cout << "Set up the 3 doctors.\n";
    cout << "Type codes: G = General, C = Child, H = Heart\n";

    for (int i = 0; i < DOCTORS; i++) {
        cout << "\nDoctor " << (i + 1) << " of " << DOCTORS << "\n";

        int id;
        while (true) {
            id = readInt("  Doctor ID: ");
            if (id <= 0) {
                cout << "  Doctor ID must be a positive number.\n";
                continue;
            }
            bool duplicate = false;
            for (int j = 0; j < i; j++) {
                if (docId[j] == id) duplicate = true;
            }
            if (duplicate) {
                cout << "  That doctor ID is already used.\n";
                continue;
            }
            break;
        }

        char type;
        while (true) {
            cout << "  Type (G/C/H): ";
            string text;
            cin >> text;
            clearLine();
            if (text.size() == 1) {
                type = static_cast<char>(toupper(static_cast<unsigned char>(text[0])));
                if (type == 'G' || type == 'C' || type == 'H') break;
            }
            cout << "  Type must be G, C, or H.\n";
        }

        float fee = readFee("  Fee per visit: ");

        docId[i] = id;
        docType[i] = type;
        docFee[i] = fee;
        for (int s = 0; s < SLOTS; s++) slots[i][s] = 0;
    }

    doctorCount = DOCTORS;
    cout << "\nAll 3 doctors are saved.\n";
}

void registerPatient() {
    if (patientCount >= PATIENTS) {
        cout << "The patient list is full (30 patients).\n";
        return;
    }

    int id = readInt("Patient ID: ");
    if (id <= 0) {
        cout << "Patient ID must be a positive number. 0 is reserved for a free slot.\n";
        return;
    }
    if (findPatient(id) >= 0) {
        cout << "A patient with this ID is already registered. Duplicate IDs are not allowed.\n";
        return;
    }

    int age = readInt("Age (0 to 120): ");
    if (age < 0 || age > 120) {
        cout << "Age must be 0 to 120.\n";
        return;
    }

    patId[patientCount] = id;
    patAge[patientCount] = age;
    patBill[patientCount] = 0.0f;
    patientCount++;
    cout << "Patient " << id << " registered.\n";
}

void showDoctors() {
    if (doctorCount == 0) {
        cout << "No doctors set up yet.\n";
        return;
    }

    cout << left << setw(12) << "Doctor ID" << setw(12) << "Type"
         << setw(14) << "Code" << "Fee" << "\n";
    cout << string(46, '-') << "\n";
    for (int i = 0; i < doctorCount; i++) {
        cout << left << setw(12) << docId[i]
             << setw(12) << typeName(docType[i])
             << setw(14) << docType[i]
             << docFee[i] << "\n";
    }
}

void showPatients() {
    if (patientCount == 0) {
        cout << "No patients registered yet.\n";
        return;
    }

    cout << left << setw(14) << "Patient ID" << setw(8) << "Age" << "Bill" << "\n";
    cout << string(36, '-') << "\n";
    for (int i = 0; i < patientCount; i++) {
        cout << left << setw(14) << patId[i]
             << setw(8) << patAge[i]
             << patBill[i] << "\n";
    }
}

void showDoctorSchedule() {
    if (!doctorsReady()) return;

    int id = readInt("Doctor ID: ");
    int d = findDoctor(id);
    if (d < 0) {
        cout << "Doctor ID does not exist.\n";
        return;
    }

    cout << "\nSchedule for doctor " << docId[d]
         << " (" << typeName(docType[d]) << ", fee " << docFee[d] << ")\n";
    cout << left << setw(8) << "Slot" << setw(10) << "Time" << "Booking" << "\n";
    cout << string(28, '-') << "\n";
    for (int s = 0; s < SLOTS; s++) {
        cout << left << setw(8) << (s + 1) << setw(10) << slotTime(s + 1);
        if (slots[d][s] == 0) cout << "Free\n";
        else cout << slots[d][s] << "\n";
    }
}

// ----- Module 2: Booking and Cancelling -----

void bookAppointment() {
    if (!doctorsReady()) return;
    if (patientCount == 0) {
        cout << "Register a patient first.\n";
        return;
    }

    int patientId = readInt("Patient ID: ");
    int p = findPatient(patientId);
    if (p < 0) {
        cout << "Patient must be registered first.\n";
        return;
    }

    int doctorId = readInt("Doctor ID: ");
    int d = findDoctor(doctorId);
    if (d < 0) {
        cout << "Doctor ID does not exist.\n";
        return;
    }

    int slot = readInt("Slot number (1 to 8): ");
    if (slot < 1 || slot > SLOTS) {
        cout << "Slot must be 1 to 8.\n";
        return;
    }

    if (docType[d] == 'C' && patAge[p] >= 15) {
        cout << "Child doctor rule: doctor type C accepts patients under 15 only.\n";
        return;
    }

    int slotIndex = slot - 1;
    int heldBy = doctorAtPatientSlot(patientId, slotIndex);
    if (heldBy >= 0) {
        cout << "This patient already has slot " << slot
             << " (" << slotTime(slot) << ") with doctor " << docId[heldBy] << ".\n";
        cout << "One patient may not have 2 appointments in the same slot number.\n";
        return;
    }

    if (slots[d][slotIndex] != 0) {
        cout << "That slot is already taken by patient " << slots[d][slotIndex] << ".\n";
        showFreeSlots(d);
        return;
    }

    float fee = visitCharge(d, p);
    slots[d][slotIndex] = patientId;
    patBill[p] += fee;

    cout << "Booked patient " << patientId << " with doctor " << doctorId
         << " at slot " << slot << " (" << slotTime(slot) << ").\n";
    cout << "Fee added: " << fee;
    if (patAge[p] >= 60) cout << " (25% senior discount)";
    cout << "\nNew bill: " << patBill[p] << "\n";
}

void cancelAppointment() {
    if (!doctorsReady()) return;

    int patientId = readInt("Patient ID: ");
    int p = findPatient(patientId);
    if (p < 0) {
        cout << "Patient must be registered first.\n";
        return;
    }

    int doctorId = readInt("Doctor ID: ");
    int d = findDoctor(doctorId);
    if (d < 0) {
        cout << "Doctor ID does not exist.\n";
        return;
    }

    int slot = readInt("Slot number (1 to 8): ");
    if (slot < 1 || slot > SLOTS) {
        cout << "Slot must be 1 to 8.\n";
        return;
    }

    if (slots[d][slot - 1] != patientId) {
        cout << "That patient does not have an appointment in this slot.\n";
        return;
    }

    float fee = visitCharge(d, p);
    slots[d][slot - 1] = 0;
    patBill[p] -= fee;
    if (patBill[p] < 0.01f) patBill[p] = 0.0f;

    cout << "Appointment cancelled. Slot " << slot << " is now free.\n";
    cout << "Fee removed: " << fee << "\n";
    cout << "New bill: " << patBill[p] << "\n";
}

void moveAppointment() {
    if (!doctorsReady()) return;

    int patientId = readInt("Patient ID: ");
    int p = findPatient(patientId);
    if (p < 0) {
        cout << "Patient must be registered first.\n";
        return;
    }

    int doctorId = readInt("Doctor ID: ");
    int d = findDoctor(doctorId);
    if (d < 0) {
        cout << "Doctor ID does not exist.\n";
        return;
    }

    int fromSlot = readInt("Current slot (1 to 8): ");
    if (fromSlot < 1 || fromSlot > SLOTS) {
        cout << "Slot must be 1 to 8.\n";
        return;
    }
    if (slots[d][fromSlot - 1] != patientId) {
        cout << "That patient does not have an appointment in this slot.\n";
        return;
    }

    int toSlot = readInt("New slot (1 to 8): ");
    if (toSlot < 1 || toSlot > SLOTS) {
        cout << "Slot must be 1 to 8.\n";
        return;
    }
    if (toSlot == fromSlot) {
        cout << "The appointment is already in that slot.\n";
        return;
    }

    int heldBy = doctorAtPatientSlot(patientId, toSlot - 1);
    if (heldBy >= 0 && heldBy != d) {
        cout << "This patient already has slot " << toSlot
             << " with doctor " << docId[heldBy] << ".\n";
        cout << "One patient may not have 2 appointments in the same slot number.\n";
        return;
    }

    if (slots[d][toSlot - 1] != 0) {
        cout << "That slot is already taken by patient " << slots[d][toSlot - 1] << ".\n";
        showFreeSlots(d);
        return;
    }

    slots[d][fromSlot - 1] = 0;
    slots[d][toSlot - 1] = patientId;
    cout << "Moved patient " << patientId << " with doctor " << doctorId
         << " from slot " << fromSlot << " (" << slotTime(fromSlot) << ")"
         << " to slot " << toSlot << " (" << slotTime(toSlot) << ").\n";
    cout << "The bill is unchanged: " << patBill[p] << "\n";
}

// ----- Module 3: Billing and Reports -----

void listPatientAppointments(int patientIndex) {
    bool any = false;
    cout << left << setw(12) << "Doctor" << setw(12) << "Type"
         << setw(8) << "Slot" << setw(10) << "Time" << "Fee" << "\n";
    cout << string(50, '-') << "\n";

    for (int d = 0; d < doctorCount; d++) {
        for (int s = 0; s < SLOTS; s++) {
            if (slots[d][s] != patId[patientIndex]) continue;
            float fee = visitCharge(d, patientIndex);
            cout << left << setw(12) << docId[d]
                 << setw(12) << typeName(docType[d])
                 << setw(8) << (s + 1)
                 << setw(10) << slotTime(s + 1)
                 << fee;
            if (patAge[patientIndex] >= 60) cout << " (25% off)";
            cout << "\n";
            any = true;
        }
    }

    if (!any) cout << "No appointments booked.\n";
}

void showPatientBill() {
    int id = readInt("Patient ID: ");
    int p = findPatient(id);
    if (p < 0) {
        cout << "Patient must be registered first.\n";
        return;
    }

    cout << "\nBill for patient " << patId[p] << " (age " << patAge[p] << ")\n";
    listPatientAppointments(p);
    cout << "\nTotal bill: " << patBill[p] << "\n";
}

void showFullDay() {
    if (!doctorsReady()) return;

    cout << "\nFull day schedule\n";
    cout << left << setw(8) << "Slot" << setw(10) << "Time";
    for (int d = 0; d < DOCTORS; d++) {
        string header = to_string(docId[d]) + " (" + docType[d] + ")";
        cout << setw(14) << header;
    }
    cout << "\n" << string(8 + 10 + 14 * DOCTORS, '-') << "\n";

    for (int s = 0; s < SLOTS; s++) {
        cout << left << setw(8) << (s + 1) << setw(10) << slotTime(s + 1);
        for (int d = 0; d < DOCTORS; d++) {
            if (slots[d][s] == 0) cout << setw(14) << "Free";
            else cout << setw(14) << slots[d][s];
        }
        cout << "\n";
    }
}

void showBusiestDoctor() {
    if (!doctorsReady()) return;

    int booked[DOCTORS];
    int most = 0;
    for (int d = 0; d < DOCTORS; d++) {
        booked[d] = countBooked(d);
        if (booked[d] > most) most = booked[d];
    }

    if (most == 0) {
        cout << "No appointments are booked yet.\n";
        return;
    }

    int tied = 0;
    for (int d = 0; d < DOCTORS; d++) {
        if (booked[d] == most) tied++;
    }

    if (tied == 1) cout << "Busiest doctor:\n";
    else cout << "These doctors are tied for busiest:\n";

    for (int d = 0; d < DOCTORS; d++) {
        if (booked[d] != most) continue;
        cout << "  Doctor " << docId[d] << " (" << typeName(docType[d])
             << ") with " << booked[d] << " booked slot";
        if (booked[d] != 1) cout << "s";
        cout << "\n";
    }
}

void showExpectedMoney() {
    if (!doctorsReady()) return;

    float total = 0.0f;
    int visits = 0;
    for (int d = 0; d < doctorCount; d++) {
        for (int s = 0; s < SLOTS; s++) {
            if (slots[d][s] == 0) continue;
            int p = findPatient(slots[d][s]);
            if (p < 0) continue;
            total += visitCharge(d, p);
            visits++;
        }
    }

    cout << "Appointments booked: " << visits << "\n";
    cout << "Total money expected: " << total << "\n";
}

void showFreeSlotCounts() {
    if (!doctorsReady()) return;

    cout << left << setw(12) << "Doctor" << setw(12) << "Type"
         << setw(10) << "Booked" << "Free slots" << "\n";
    cout << string(46, '-') << "\n";
    for (int d = 0; d < DOCTORS; d++) {
        int booked = countBooked(d);
        cout << left << setw(12) << docId[d]
             << setw(12) << typeName(docType[d])
             << setw(10) << booked
             << (SLOTS - booked) << "\n";
    }
}

void searchPatientAppointments() {
    int id = readInt("Patient ID: ");
    int p = findPatient(id);
    if (p < 0) {
        cout << "Patient must be registered first.\n";
        return;
    }

    cout << "\nAppointments for patient " << patId[p]
         << " (age " << patAge[p] << ")\n";
    listPatientAppointments(p);
}

// ----- Menus -----

void registrationMenu() {
    bool stay = true;
    while (stay) {
        cout << "\n=== Module 1: Registration ===\n";
        cout << "1. Set up the 3 doctors\n";
        cout << "2. Register a new patient\n";
        cout << "3. Show all doctors\n";
        cout << "4. Show all patients\n";
        cout << "5. Show a doctor's schedule\n";
        cout << "0. Back\n";

        switch (readInt("Choice: ")) {
        case 1: setupDoctors(); pause(); break;
        case 2: registerPatient(); pause(); break;
        case 3: showDoctors(); pause(); break;
        case 4: showPatients(); pause(); break;
        case 5: showDoctorSchedule(); pause(); break;
        case 0: stay = false; break;
        default: cout << "Choose a number from the menu.\n"; pause(); break;
        }
    }
}

void bookingMenu() {
    bool stay = true;
    while (stay) {
        cout << "\n=== Module 2: Booking and Cancelling ===\n";
        cout << "1. Book an appointment\n";
        cout << "2. Cancel an appointment\n";
        cout << "3. Move an appointment\n";
        cout << "0. Back\n";

        switch (readInt("Choice: ")) {
        case 1: bookAppointment(); pause(); break;
        case 2: cancelAppointment(); pause(); break;
        case 3: moveAppointment(); pause(); break;
        case 0: stay = false; break;
        default: cout << "Choose a number from the menu.\n"; pause(); break;
        }
    }
}

void reportMenu() {
    bool stay = true;
    while (stay) {
        cout << "\n=== Module 3: Billing and Reports ===\n";
        cout << "1. Show one patient's bill\n";
        cout << "2. Show the full day schedule\n";
        cout << "3. Show the busiest doctor\n";
        cout << "4. Show total money expected\n";
        cout << "5. Show free slots left for each doctor\n";
        cout << "6. Search one patient's appointments\n";
        cout << "0. Back\n";

        switch (readInt("Choice: ")) {
        case 1: showPatientBill(); pause(); break;
        case 2: showFullDay(); pause(); break;
        case 3: showBusiestDoctor(); pause(); break;
        case 4: showExpectedMoney(); pause(); break;
        case 5: showFreeSlotCounts(); pause(); break;
        case 6: searchPatientAppointments(); pause(); break;
        case 0: stay = false; break;
        default: cout << "Choose a number from the menu.\n"; pause(); break;
        }
    }
}

int main() {
    cout << fixed << setprecision(2);

    for (int d = 0; d < DOCTORS; d++) {
        docId[d] = 0;
        docType[d] = ' ';
        docFee[d] = 0.0f;
        for (int s = 0; s < SLOTS; s++) slots[d][s] = 0;
    }
    for (int p = 0; p < PATIENTS; p++) {
        patId[p] = 0;
        patAge[p] = 0;
        patBill[p] = 0.0f;
    }

    bool running = true;
    while (running) {
        cout << "\n========================================\n";
        cout << "   Hospital Appointment Scheduler\n";
        cout << "========================================\n";
        cout << "Slots 1 to 8 are 09:00 through 16:00.\n";
        cout << "1. Registration\n";
        cout << "2. Booking and Cancelling\n";
        cout << "3. Billing and Reports\n";
        cout << "0. Exit\n";

        switch (readInt("Choice: ")) {
        case 1: registrationMenu(); break;
        case 2: bookingMenu(); break;
        case 3: reportMenu(); break;
        case 0:
            cout << "Goodbye.\n";
            running = false;
            break;
        default:
            cout << "Choose a number from the menu.\n";
            pause();
            break;
        }
    }

    return 0;
}
