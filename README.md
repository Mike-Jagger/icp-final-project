# UARMS – University Academic Record Management System

CS313 Intermediate Computer Programming – Final Project (Group of 11)

UARMS is a Windows desktop application written in **C++/CLI (Windows Forms)** in Visual Studio 2026, backed by a **MySQL** database served through **XAMPP**. It manages students, faculty, admin staff, departments, programmes, courses, course registration, grades, fees and financial clearance, and produces transcripts, academic-standing reports and a graduating list.

---

## Quick start (about 5 minutes)

1. **Start the database.** Open the XAMPP Control Panel and start **Apache** and **MySQL**.
2. **Create the database.** Open `http://localhost/phpmyadmin`, click the **SQL** tab, paste the contents of `data/uarms_database.sql`, and click **Go**.
   This creates the `uarms` database with all tables, keys, the `v_fee_status` view and demo data. It drops any existing `uarms` database first.
3. **Open the solution.** In Visual Studio 2022, open `UARMS/UARMS.slnx`.
4. **Check the MySQL reference.** Under the project's **References**, `MySql.Data` must be present. If it shows a warning, use **Add Reference → Browse** and pick `MySql.Data.dll` (from `mysql-for-visualstudio-2.0.5-noinstall/v461` or from ./references/mysql.data.dll in this repo).
5. **Check the connection string** in `UARMS/UARMS/Db.h` (default: `localhost`, port `3306`, user `root`, empty password, database `uarms`). Change it only if your MySQL setup is different.
6. Select **Debug | x64** and press **F5**.

### Demo accounts

| Role        | Email                  | Password   | Notes                                                             |
| ----------- | ---------------------- | ---------- | ----------------------------------------------------------------- |
| Admin staff | esi.boateng@uarms.edu  | admin123   | Full access: setup, fees, registration, reports                   |
| Faculty     | kojo.owusu@uarms.edu   | faculty123 | Lecturer for the CS course offerings                              |
| Student     | ama.mensah@uarms.edu   | student123 | CGPA 4.00, fees cleared                                           |
| Student     | kwame.asante@uarms.edu | student123 | CGPA 2.50                                                         |
| Student     | efua.owusu@uarms.edu   | student123 | Business Administration, CGPA 3.50                                |
| Student     | yaw.darko@uarms.edu    | student123 | Owes GHS 5,000 (registration blocked), failed CS111, on probation |

The current registration semester is **Semester 2 2026/2027**. Its registration window is open until 29 Jan 2027.

---

## Repository layout

```
.
├── README.md
├── data/
│   ├── uarms_database.sql      # creates the database + demo data (run this first)
│   └── uarms_backup.sql        # full backup / export of the database
└── UARMS/
    ├── UARMS.slnx              # Visual Studio solution
    ├── static/                 # app icon
    └── UARMS/                  # the C++/CLI project
        ├── UARMS.vcxproj
        ├── mainProgram.cpp     # entry point: login, then the main window
        ├── (native C++ classes – see below)
        └── (Windows Forms – see below)
```

### Native C++ classes (business logic, follows the UML class diagram)

| File(s)                                 | Class                     | Purpose                                                         |
| --------------------------------------- | ------------------------- | --------------------------------------------------------------- |
| `Person.h/.cpp`                         | `Person`                  | Base class: ID, name, email, phone; virtual `displayDetails()`  |
| `Student.h/.cpp`                        | `Student : Person`        | Student ID, programme, admission year                           |
| `Faculty.h/.cpp`                        | `Faculty : Person`        | Faculty ID, department, rank                                    |
| `AdminStaff.h/.cpp`                     | `AdminStaff : Person`     | Staff ID, department, role                                      |
| `Department.h/.cpp`, `Programme.h/.cpp` | `Department`, `Programme` | Organisation structure                                          |
| `Course.h/.cpp`                         | `Course`                  | Course details and prerequisite checking (`isPrerequisiteMet`)  |
| `Semester.h/.cpp`                       | `Semester`                | Dates and the registration window (`isRegistrationOpen`)        |
| `Registration.h/.cpp`                   | `Registration`            | A student's enrolment in a course offering                      |
| `Grade.h/.cpp`                          | `Grade`                   | Score → letter grade and grade point (the single grading scale) |
| `AcademicOperations.h/.cpp`             | `AcademicOperations`      | In-memory registration and grading rules (console tested)       |
| `Fee.h/.cpp`                            | `Fee`                     | Balance, payment status, financial clearance                    |
| `AcademicStanding.h/.cpp`               | `AcademicStanding`        | GPA, CGPA, Dean's List, probation, degree class                 |

### Glue and helpers

| File                | Purpose                                                                                                                                             |
| ------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------- |
| `Db.h`              | Connection string and query helpers (`GetTable`, `Execute`, `Scalar`, and `ExecuteAll` for multi-table saves in one transaction), all parameterised |
| `Interop.h`         | Converts between .NET `String^` and `std::string` so the forms can call the native classes                                                          |
| `AcademicService.h` | Loads data from MySQL into the native classes (grades → `Grade`, fees → `Fee`, settings → `StandingRules`)                                          |
| `User.h`            | The logged-in user and their role                                                                                                                   |
| `SetupHelpers.h`    | Shared helpers for the System Setup forms: combo lists, search filter, new person IDs, plain-English MySQL error messages                           |
| `Theme.h`           | Visual styling only (colours, fonts, header bands)                                                                                                  |

### Windows Forms

| Form                | Opened from                                      | What it does                                                                                                               |
| ------------------- | ------------------------------------------------ | -------------------------------------------------------------------------------------------------------------------------- |
| `frmLogin`          | Start-up                                         | Email + password check (SHA-256), loads the user's role                                                                    |
| `frmMain`           | After login                                      | MDI main window; menus shown/hidden by role                                                                                |
| `frmFees`           | Administration / Student                         | Fees and payments CRUD, outstanding balance, clearance status                                                              |
| `frmRegistration`   | Administration / Student                         | Register and drop courses with clearance, date, seat and prerequisite checks                                               |
| `frmStanding`       | Administration / Faculty / Student               | Semester GPA, CGPA, Dean's List and probation                                                                              |
| `frmTranscript`     | Reports / Student                                | Transcript by semester; save as .txt or print to PDF                                                                       |
| `frmGraduatingList` | Reports                                          | Qualified students with credits, CGPA and class of degree; export to CSV                                                   |
| `frmDepartments`    | System Setup                                     | Departments CRUD; delete blocked while programmes or courses use the department                                            |
| `frmProgrammes`     | System Setup                                     | Programmes CRUD with duration and credits needed to graduate                                                               |
| `frmCourses`        | System Setup                                     | Course catalogue CRUD, Active flag, and each course's prerequisites; deleting a course with registered students is refused |
| `frmSemesters`      | System Setup                                     | Semester dates and registration windows; marks the current semester                                                        |
| `frmOfferings`      | System Setup                                     | Which courses run in each semester, the lecturer and the capacity                                                          |
| `frmStudents`       | System Setup                                     | Student records and their login (person + student + users saved in one transaction)                                        |
| `frmFacultyRecords` | System Setup                                     | Faculty records, department, rank and login                                                                                |
| `frmAdminStaff`     | System Setup                                     | Admin staff records and login; you cannot delete your own account                                                          |
| `frmGrades`         | Faculty → Enter Grades / Administration → Grades | Assign, update and delete grades; faculty see only the offerings they teach, admin staff see all                           |

---

## Roles and permissions

Permissions are applied twice. The main window hides menus by role, and each form checks the role again before allowing edits.

| Feature                                                                                               | Student                | Faculty     | Admin staff         |
| ----------------------------------------------------------------------------------------------------- | ---------------------- | ----------- | ------------------- |
| System Setup (departments, programmes, courses, semesters, offerings, students, faculty, admin staff) | –                      | –           | Full CRUD           |
| Grade entry                                                                                           | –                      | Own courses | All courses         |
| Fees and payments                                                                                     | View own               | –           | Full CRUD           |
| Course registration                                                                                   | Own, only when cleared | –           | Any student         |
| Academic standing                                                                                     | Preview own            | View report | Calculate and save  |
| Transcript                                                                                            | Own                    | –           | Any student         |
| Graduating list                                                                                       | –                      | –           | Generate and export |

---

## Database

The database is created by `data/uarms_database.sql`. Main tables:

- **People:** `person`, `student`, `faculty`, `admin_staff`, `users`
- **Organisation:** `department`, `programme`
- **Academics:** `course`, `course_prerequisite`, `semester`, `course_offering`, `registration`, `grade`
- **Finance:** `fee`, `payment`, plus the view `v_fee_status` (amount paid, balance and status per fee)
- **Standing:** `academic_standing`, `settings`

**Data-integrity rules worth noting**

- A course with offerings or registrations **cannot be deleted**: the foreign keys use `ON DELETE RESTRICT`. Courses are retired with `isActive = 0` instead, so transcripts stay complete.
- Dropping a course sets `registration.status = 'DROPPED'`; the row is kept for history.
- A fee that has payments cannot be deleted.
- CHECK constraints reject a score outside 0–100, a fee or payment of zero or less, a course that is its own prerequisite, and so on.
- Financial clearance is **calculated** from `fee` and `payment` every time, never stored as a flag.
- Thresholds (Dean's List, probation, class-of-degree boundaries, graduation minimum) live in the `settings` table, so they can be changed without recompiling. **The values in the script are placeholders**, and `programme.requiredCredits` is set to 12 so the demo graduating list has results.

**Restoring the backup:** in phpMyAdmin use **Import** with `data/uarms_backup.sql`, or from a command prompt:

```
C:\xampp\mysql\bin\mysql.exe -u root < data\uarms_backup.sql
```

---

## OOP concepts in the design

- **Inheritance:** `Student`, `Faculty` and `AdminStaff` derive from `Person`.
- **Polymorphism:** `Person::displayDetails()` is virtual and overridden in each subclass. `main.cpp` (console test, not part of the GUI build) loops over `vector<Person*>`.
- **Encapsulation:** fields are private or protected and change only through methods, e.g. `Fee::recordPayment()` updates the amount paid and the payment status together.
- **Abstraction and reuse:** the forms do not re-implement business rules. Registration builds a `Course` object to check prerequisites, a `Semester` object to check dates and `Fee` objects to check clearance. Every grade point comes from `Grade`.

---

## Team

| Member                                     | Area                                                                                 |
| ------------------------------------------ | ------------------------------------------------------------------------------------ |
| Member 1 – Janice Nutifafa Middleton-Dogbe | System design, UML diagrams, core entity classes                                     |
| Member 2 – Kingsley Nahyi                  | Courses, semesters, registration, grades, menus and integration                      |
| Member 3 – Gerard Ledoux Mendjemo Ngangom  | MySQL database, CRUD, fees and clearance, GPA/standing, transcripts, graduating list |

## Trying the System Setup forms

Log in as admin and open **System Setup**:

1. **Students -> Add:** e.g. Kofi Adjei, ID `ASH1005`, programme BSc Computer Science, password `student123`. He can then log in as `kofi.adjei@uarms.edu`.
2. **Courses:** click **CS111** and press **Delete**. MySQL refuses because students are registered (foreign key `ON DELETE RESTRICT`), and the app explains why and suggests unticking **Active** instead.
3. **Course Offerings:** add a course to the current semester so students can register for it.

## Troubleshooting

| Problem                                     | Fix                                                                                                                                                         |
| ------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------- |
| "Failed to connect to the database"         | Start MySQL in XAMPP; check the connection string in `Db.h`                                                                                                 |
| `MySql: is not a namespace` when building   | Re-add the `MySql.Data` reference (Quick start step 4)                                                                                                      |
| Designer shows an error when opening a form | Close and reopen Visual Studio, then rebuild                                                                                                                |
| Registration says the window is closed      | Mark a semester with an open registration window as current: `UPDATE semester SET isCurrent = (semesterId = 3);` and check its `regOpenDate`/`regCloseDate` |
