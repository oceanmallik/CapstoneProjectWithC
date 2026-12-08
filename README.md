<div align="center">
  <h1>Event Management System</h1>
  <p>A console-based event, attendee, and employee management application written in C.</p>
</div>

## Overview

The application stores event, attendee, employee, and event-staff assignment records in
binary data files. From the main menu, users can manage events, register attendees, and
manage employees assigned to events.

## Features

### Event management

- Create an event with its title, description, date and time, venue, room, seat
  capacity, staff limit, and registration fee.
- Display all events.
- Search for an event by ID.
- Update an event's title, description, date and time, venue, room, seat capacity, or
  registration fee.
- Delete an event.

### Attendee management

- Register an attendee for an event.
- Search for attendees by event ID.
- Cancel an attendee registration and release the reserved seat.

### Employee management

- Register an employee and store their contact details, role, and salary.
- Display all employees.
- Assign an employee to an event while respecting the event's staff limit and preventing
  duplicate assignments.

## Project tracking

**D** = Done, **UD** = Undone

| Menu | Submenu | Option | Status |
|------|---------|--------|--------|
| Main | | 1. Event Management | D |
| Main | | 2. Attendee Management | D |
| Main | | 3. Employee Management | D |
| Main | | 4. Payment Management | D |
| Main | | 0. Exit Program | D |
| Event Management | | 1. Create Event | D |
| Event Management | | 2. Show All Events | D |
| Event Management | | 3. Search an Event | D |
| Event Management | Search an Event | 1. Search by ID | D |
| Event Management | Search an Event | Other search types | UD |
| Event Management | | 4. Update an Event | UD |
| Event Management | Update an Event | 1. Title | D |
| Event Management | Update an Event | 2. Description | D |
| Event Management | Update an Event | 3. Date and Time | D |
| Event Management | Update an Event | 4. Venue | D |
| Event Management | Update an Event | 5. Room | D |
| Event Management | Update an Event | 6. Seat Capacity | D |
| Event Management | Update an Event | 7. Registration Fee | D |
| Event Management | Update an Event | 8. Staff Limit | UD |
| Event Management | Update an Event | 0. Back | D |
| Event Management | | 5. Delete an Event | D |
| Event Management | | 0. Back | D |
| Attendee Management | | 1. Register an Attendee | D |
| Attendee Management | | 2. Search Attendees by Event ID | D |
| Attendee Management | | 3. Cancel Registration | D |
| Attendee Management | | 4. Update an Attendee | UD |
| Attendee Management | Update an Attendee | 1. Name | UD |
| Attendee Management | Update an Attendee | 2. Email | UD |
| Attendee Management | Update an Attendee | 3. Phone | UD |
| Attendee Management | Update an Attendee | 0. Back | UD |
| Attendee Management | | 0. Back | D |
| Employee Management | | 1. Register an Employee (bio only) | D |
| Employee Management | | 2. Show All Employees | D |
| Employee Management | | 3. Assign Employee to Event | D |
| Employee Management | | 4. Unassign Employee from Event | UD |
| Employee Management | | 5. Show Staff of an Event | UD |
| Employee Management | | 6. Update an Employee | UD |
| Employee Management | | 7. Delete an Employee | UD |
| Employee Management | | 0. Back | D |
| Payment Management | | 1. Make a Payment | D |
| Payment Management | | 2. Check Payment Status | D |
| Payment Management | | 0. Back | D |

## Requirements

- GCC or another C compiler
- A terminal or command prompt

## Build and run

From the project directory, compile the program with:

```bash
gcc program.c event.c attendee.c employee.c payment.c -o program
```

Then start it with:

```bash
./program
```

On Windows, run the generated executable as `program.exe`.

## Data files

The following files are created automatically in the working directory when records are
saved:

| File | Contents |
|------|----------|
| `events.dat` | Event details, capacities, remaining seats, and remaining staff slots |
| `attendees.dat` | Attendee details and their event IDs |
| `employees.dat` | Employee details |
| `assignments.dat` | Employee-to-event assignment pairs |

These are binary files and should not be edited manually. Keep them in the same
directory as the executable so the program can load existing records.

## Project structure

| File | Purpose |
|------|---------|
| `program.c` | Main menu and program entry point |
| `event.c`, `event.h` | Event creation, search, update, and deletion |
| `attendee.c`, `attendee.h` | Attendee registration, search, and cancellation |
| `employee.c`, `employee.h` | Employee registration, listing, and event assignment |

## Notes

- IDs are generated automatically, starting at `1`.
- Run the executable from the project directory so relative data-file paths resolve
  correctly.
