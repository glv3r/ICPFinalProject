-- UARMS sample data. Run AFTER SchoolRecords.sql, in phpMyAdmin > SQL tab.
-- Gives the app working logins and enough records to demonstrate every screen.
--
-- Logins (passwords are stored as SHA-256 hashes, the same way the app hashes them):
--   Admin:    ADM-0007 / admin123
--   Faculty:  FAC-0142 / faculty123
--   Students: their student ID as both username and password (e.g. 64212027 / 64212027)

USE uarms;

INSERT INTO department (department_id, code, name) VALUES
    (1, 'CSIS', 'Computer Science and Information Systems'),
    (2, 'BA',   'Business Administration');

INSERT INTO programme (programme_id, department_id, name, degree_type, required_credits) VALUES
    (1, 1, 'BSc Computer Science',        'Bachelor of Science', 120),
    (2, 2, 'BSc Business Administration', 'Bachelor of Science', 120);

INSERT INTO person (person_id, first_name, last_name, date_of_birth, gender, nationality, email, phone, address) VALUES
    (1, 'Ama',    'Boateng', '2004-06-02', 'Female', 'Ghanaian', 'ama.boateng@ashesi.edu.gh',   '+233 24 555 0101', 'East Legon, Accra'),
    (2, 'Kwame',  'Mensah',  '2005-03-14', 'Male',   'Ghanaian', 'kwame.mensah@ashesi.edu.gh',  '+233 20 555 0187', '14 Oyarifa Road, Accra'),
    (3, 'Adwoa',  'Sarpong', '2006-11-30', 'Female', 'Ghanaian', 'adwoa.sarpong@ashesi.edu.gh', '+233 55 555 0123', 'Berekuso'),
    (4, 'Dennis', 'Owusu',   '1981-06-09', 'Male',   'Ghanaian', 'd.owusu@ashesi.edu.gh',       '+233 30 261 0330', 'Berekuso'),
    (5, 'Mary',   'Owusu',   '1988-02-21', 'Female', 'Ghanaian', 'm.owusu@ashesi.edu.gh',       '+233 30 261 0301', 'Berekuso');

INSERT INTO student (student_id, person_id, programme_id, year_group, admission_date, previous_school, guardian_name, guardian_phone, status) VALUES
    ('64212027', 1, 1, 2027, '2023-08-21', 'Wesley Girls High School', 'Kofi Boateng', '+233 24 555 0100', 'Active'),
    ('51322027', 2, 1, 2027, '2023-08-21', 'Achimota School',          'Grace Mensah', '+233 24 555 0142', 'Active'),
    ('90412029', 3, 1, 2029, '2025-08-18', 'Aburi Girls Senior High',  'Ama Sarpong',  '+233 27 555 0199', 'Active');

INSERT INTO faculty (staff_id, person_id, department_id, `rank`, highest_qualification, specialization, hire_date) VALUES
    ('FAC-0142', 4, 1, 'Senior Lecturer', 'PhD Computer Science', 'Software Engineering', '2015-01-12');

INSERT INTO admin_staff (staff_id, person_id, position, office, hire_date) VALUES
    ('ADM-0007', 5, 'Registry Officer', 'Registry, Block A', '2019-08-01');

INSERT INTO user_account (username, person_id, password_hash, role, is_active) VALUES
    ('ADM-0007', 5, SHA2('admin123', 256),   'ADMIN',   1),
    ('FAC-0142', 4, SHA2('faculty123', 256), 'FACULTY', 1),
    ('64212027', 1, SHA2('64212027', 256),   'STUDENT', 1),
    ('51322027', 2, SHA2('51322027', 256),   'STUDENT', 1),
    ('90412029', 3, SHA2('90412029', 256),   'STUDENT', 1);

INSERT INTO course (course_code, title, credit_hours, level, lecturer_id, is_active) VALUES
    ('CS 112',   'Computer Programming for CS',                  3, 100, 'FAC-0142', 1),
    ('CS 222',   'Data Structures',                              3, 200, 'FAC-0142', 1),
    ('CS 254',   'Database Systems',                             3, 200, 'FAC-0142', 1),
    ('CS 313',   'Intermediate Computer Programming',            3, 300, 'FAC-0142', 1),
    ('CS 341',   'Web Technologies',                             3, 300, 'FAC-0142', 1),
    ('MATH 141', 'Calculus I',                                   3, 100, 'FAC-0142', 1),
    ('MATH 142', 'Calculus II',                                  3, 100, 'FAC-0142', 1),
    ('SOAN 111', 'Leadership Seminar I',                         3, 100, 'FAC-0142', 1),
    ('SOAN 112', 'Leadership Seminar II',                        3, 100, 'FAC-0142', 1),
    ('ENGL 112', 'Written and Oral Communication',               3, 100, 'FAC-0142', 1),
    ('BUSA 161', 'Foundations of Design and Entrepreneurship I', 3, 100, 'FAC-0142', 1);

INSERT INTO course_prerequisite (course_code, prerequisite_code) VALUES
    ('CS 222', 'CS 112'), ('CS 254', 'CS 112'), ('CS 313', 'CS 112'),
    ('CS 341', 'CS 222'), ('MATH 142', 'MATH 141'), ('SOAN 112', 'SOAN 111');

INSERT INTO programme_course (programme_id, course_code)
    SELECT 1, course_code FROM course;

-- Adwoa (90412029): two finished semesters. Her CGPA works out to 3.44 (Second Class Upper).
INSERT INTO enrollment (student_id, course_code, semester, academic_year, score, letter_grade, grade_point) VALUES
    ('90412029', 'CS 112',   1, '2025/2026', 88, 'A',  4.0),
    ('90412029', 'MATH 141', 1, '2025/2026', 75, 'B+', 3.5),
    ('90412029', 'SOAN 111', 1, '2025/2026', 70, 'B',  3.0),
    ('90412029', 'ENGL 112', 1, '2025/2026', 81, 'A',  4.0),
    ('90412029', 'CS 222',   2, '2025/2026', 76, 'B+', 3.5),
    ('90412029', 'MATH 142', 2, '2025/2026', 67, 'C+', 2.5),
    ('90412029', 'SOAN 112', 2, '2025/2026', 72, 'B',  3.0),
    ('90412029', 'BUSA 161', 2, '2025/2026', 85, 'A',  4.0),
    ('64212027', 'CS 112',   1, '2025/2026', 82, 'A',  4.0),
    ('51322027', 'CS 112',   1, '2025/2026', 71, 'B',  3.0);

-- This semester: Ama and Kwame are in CS 313, not graded yet (for the Enter Grades demo)
INSERT INTO enrollment (student_id, course_code, semester, academic_year) VALUES
    ('64212027', 'CS 313', 1, '2026/2027'),
    ('51322027', 'CS 313', 1, '2026/2027');

-- Fees for this semester: Kwame still owes GHS 1,250.00 (for the Record Payment demo)
INSERT INTO fee (student_id, semester, academic_year, amount_due, amount_paid) VALUES
    ('64212027', 1, '2026/2027', 12500.00, 12500.00),
    ('51322027', 1, '2026/2027', 12500.00, 11250.00),
    ('90412029', 1, '2026/2027', 12500.00, 12500.00);
