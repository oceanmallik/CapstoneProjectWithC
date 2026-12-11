<div align="center">
  <h1>Event Management System</h1>
  <p>A console-based event, attendee, and employee management application written in C.</p>
</div>

## Requirements

- GCC or another C compiler
- A terminal or command prompt

## Build and run

From the project directory, compile the program with:

```bash
gcc program.c event.c attendee.c employee.c payment.c user.c -o program
```

Input Test files first:

On Linux:
```bash
./program < input.txt
```

On Windows:
```bash
Get-Content input.txt | .\program.exe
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
| `payments.dat` | Tracks the payment status of attendee |

These are binary files and should not be edited manually. Keep them in the same
directory as the executable so the program can load existing records.

## Project structure

| File | Purpose |
|------|---------|
| `program.c` | Main menu and program entry point |
| `event.c`, `event.h` | Event creation, search, update, and deletion |
| `attendee.c`, `attendee.h` | Attendee registration, search, and cancellation |
| `employee.c`, `employee.h` | Employee registration, listing, and event assignment |
| `payment.c`, `payment.h` | Payment update on attendees |
