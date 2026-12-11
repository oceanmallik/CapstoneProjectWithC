<div align="center">
  <h1>Event Management System</h1>
  <p>A console-based event, attendee, and employee management application written in C.</p>
</div>

## Group Information

| Student ID | Name |
| --- | --- |
| 253-35-087 | Ocean Mallik |
| 253-35-046 | Md. Ashikur Rahman Himel |
| 253-35-459 | Md. Hanif Shahoria Abide |

## Requirements

- GCC or another C compiler
- A terminal or command prompt

## Useful Information For Testing (based on [input](https://github.com/oceanmallik/CapstoneProjectWithC/blob/seed/input.txt) file)

| User ID | Name | Password |
| --- | --- | --- |
| 1 | Super Admin | super123 |
| 2 | Admin Tasnim | admin123 |
| 3 | Manager Rafiq | manager123 |
| 4 | Cashier Mina | cashier123 |


## Build and run

### From the project directory, compile the program with:

```bash
gcc program.c event.c attendee.c employee.c payment.c user.c -o program
```

### Input Test files first:

On Linux:
```bash
./program < input.txt
```

On Windows:
```bash
Get-Content input.txt | .\program.exe
```

### Then start it with:

On Linux:
```bash
./program
```

On Windows:
```bash
./program.exe
```

### This project is documented at [here](https://github.com/oceanmallik/CapstoneProjectWithC/releases/tag/Documentation)
