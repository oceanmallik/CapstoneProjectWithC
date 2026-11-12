<div align="center">
  <h1>Event Management System</h1>
</div>

**D** = Done, **UD** = Undone

## Program Tree For Better Understanding and keeping a record: 
 
| Menu | Submenu | Option | Status |
|------|---------|--------|--------|
| Main | | 1. Event Management | D |
| Main | | 2. Attendee Management | D |
| Main | | 3. Employee Management | D |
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

## Data files (created automatically)

| File | Holds |
|------|-------|
| events.dat | Events, with seat and staff capacity |
| attendees.dat | Attendees, each linked to one event |
| employees.dat | Employee bio details |
| assignments.dat | Links between employees and events (one employee can work many events) |

## To compile this project with gcc: 

```c
gcc program.c event.c attendee.c employee.c -o program
```
