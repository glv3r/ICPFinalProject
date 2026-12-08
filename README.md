# UARMS: University Academic Record Management System

CS313 Intermediate Computer Programming (C++) final project, Ashesi University.
A Windows desktop application in C++ (Visual C++ / Windows Forms) with a MySQL database.
It manages students, faculty, departments, programmes, courses, grades and fees,
and produces transcripts and the graduating list.

## How to run it

1. **Start the database.** Open the XAMPP Control Panel and click **Start** next to **MySQL**.
   Only one MySQL can run at a time: stop any other MySQL service first.
2. **Create the database.** Open phpMyAdmin (XAMPP > MySQL > Admin) > **SQL** tab. Run
   `SchoolRecords.sql` (creates the `uarms` database and its tables), then `SampleData.sql`
   (fills it with the test accounts, courses, grades and fees below).
3. **Open the project.** Open `UARMS.slnx` in Visual Studio 2022 or later, with the
   "Desktop development with C++" workload and "C++/CLI support" installed.
   `mysql.data.dll` (MySQL Connector/NET, as used in the Week 11 lab) is in the project folder
   and is already referenced.
4. **Run.** Choose **Release | x64** and press **Ctrl+F5**.

The connection settings (localhost, user `root`, no password, database `uarms`) are in `data/AppDb.cpp`.

## Test accounts

| Role | Username | Password |
| --- | --- | --- |
| Admin staff | `ADM-0007` | `admin123` |
| Faculty | `FAC-0142` | `faculty123` |
| Student | `64212027` | `64212027` |

New students, lecturers and admin staff added in the app get their ID as both username and first password.

## How the code is organised

The app has three layers. Each layer only talks to the one below it.

| Layer | Folder | What it does |
| --- | --- | --- |
| Screens | project root (`*Form.h`, `*Page.h`, `*Dialog.h`) | Windows Forms screens. They show data and call the classes; they never run SQL. |
| Classes | `models/` | The 11 classes from the class diagram. All the rules live here. |
| Database | `data/` | `Database` runs every query as a prepared statement; `AppDb` holds the one shared connection. |

`util/` has small helpers: text conversion between the classes and the screens (`StringConvert.h`),
number formatting (`TextUtil.h`) and the current semester (`AppConfig.h`).

## Where the OOP requirements are

- **Abstract class:** `Person` has pure virtual `displayProfile()` and `getRole()`, so it cannot be created directly.
- **Inheritance:** `Student`, `Faculty` and `AdminStaff` inherit from `Person` and reuse its attributes
  and its database code (`insertPersonRow`, `loadPersonColumns`, ...).
- **Polymorphism:** `Session::loadPerson()` returns the signed-in user as a `Person` pointer.
  The main window and My Profile call `getFullName()` and `displayProfile()` on it without knowing
  whether it is a Student, Faculty member or administrator.
- **Composition:** deleting a `Department` deletes its `Programme`s.
- **Aggregation:** `Course`s exist on their own and can belong to several `Programme`s.
- **Many-to-many through a class:** `Enrollment` links students to courses and holds the grade.
- **Dependency:** `ReportGenerator` has no table of its own; it reads `Student` and `Enrollment` data.

## Design constraints from the brief

- **Security of grades:** passwords are stored as SHA-256 hashes, never as text. Every query uses
  parameters (no SQL injection). Lecturers can only see and grade their own courses; students only
  see their own records; only admin staff produce official transcripts.
- **User roles:** each account has one role (STUDENT, FACULTY or ADMIN). The role decides which
  menu the main window builds.
- **Data integrity:** a course with enrolled students cannot be deleted, only marked inactive, so old
  transcripts stay correct. Students with course or fee records cannot be deleted either.
- **Scalability:** all data lives in MySQL, not in program memory; screens load only what they show.

## Grading rules used

Score to grade: 80–100 A (4.0), 75–79 B+ (3.5), 70–74 B (3.0), 65–69 C+ (2.5), 60–64 C (2.0),
55–59 D+ (1.5), 50–54 D (1.0), 0–49 E (0.0).

CGPA = sum(grade point × credit hours) / sum(credit hours), over graded courses.

A student graduates with at least their programme's required credits, a CGPA of 2.00 or more,
and no unpaid fees.
