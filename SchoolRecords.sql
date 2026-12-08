-- Schema for a fresh UARMS installation.
CREATE DATABASE IF NOT EXISTS uarms CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE uarms;

CREATE TABLE IF NOT EXISTS department (
    department_id INT AUTO_INCREMENT PRIMARY KEY,
    code VARCHAR(20) NOT NULL UNIQUE,
    name VARCHAR(120) NOT NULL
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS programme (
    programme_id INT AUTO_INCREMENT PRIMARY KEY,
    department_id INT NOT NULL,
    name VARCHAR(120) NOT NULL,
    degree_type VARCHAR(40) NOT NULL,
    required_credits INT NOT NULL,
    CONSTRAINT ck_programme_credits CHECK (required_credits > 0),
    CONSTRAINT fk_programme_department FOREIGN KEY (department_id)
        REFERENCES department (department_id) ON DELETE CASCADE
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS person (
    person_id INT AUTO_INCREMENT PRIMARY KEY,
    first_name VARCHAR(80) NOT NULL,
    last_name VARCHAR(80) NOT NULL,
    date_of_birth DATE NULL,
    gender VARCHAR(30),
    nationality VARCHAR(80),
    email VARCHAR(254),
    phone VARCHAR(40),
    address VARCHAR(255)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS student (
    student_id VARCHAR(20) PRIMARY KEY,
    person_id INT NOT NULL UNIQUE,
    programme_id INT NOT NULL,
    year_group INT NOT NULL,
    admission_date DATE NULL,
    previous_school VARCHAR(120),
    guardian_name VARCHAR(160),
    guardian_phone VARCHAR(40),
    status VARCHAR(12) NOT NULL DEFAULT 'Active',
    CONSTRAINT ck_student_status CHECK (status IN ('Active', 'Suspended', 'Withdrawn', 'Graduated')),
    CONSTRAINT fk_student_person FOREIGN KEY (person_id)
        REFERENCES person (person_id),
    CONSTRAINT fk_student_programme FOREIGN KEY (programme_id)
        REFERENCES programme (programme_id)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS faculty (
    staff_id VARCHAR(20) PRIMARY KEY,
    person_id INT NOT NULL UNIQUE,
    department_id INT NOT NULL,
    `rank` VARCHAR(80),
    highest_qualification VARCHAR(120),
    specialization VARCHAR(120),
    hire_date DATE NULL,
    CONSTRAINT fk_faculty_person FOREIGN KEY (person_id)
        REFERENCES person (person_id),
    CONSTRAINT fk_faculty_department FOREIGN KEY (department_id)
        REFERENCES department (department_id)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS admin_staff (
    staff_id VARCHAR(20) PRIMARY KEY,
    person_id INT NOT NULL UNIQUE,
    position VARCHAR(80),
    office VARCHAR(80),
    hire_date DATE NULL,
    CONSTRAINT fk_admin_staff_person FOREIGN KEY (person_id)
        REFERENCES person (person_id)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS user_account (
    username VARCHAR(64) PRIMARY KEY,
    person_id INT NOT NULL UNIQUE,
    password_hash CHAR(64) NOT NULL,
    role VARCHAR(10) NOT NULL,
    is_active TINYINT NOT NULL DEFAULT 1,
    CONSTRAINT ck_user_role CHECK (role IN ('STUDENT', 'FACULTY', 'ADMIN')),
    CONSTRAINT ck_user_active CHECK (is_active IN (0, 1)),
    CONSTRAINT fk_user_person FOREIGN KEY (person_id)
        REFERENCES person (person_id)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS course (
    course_code VARCHAR(20) PRIMARY KEY,
    title VARCHAR(120) NOT NULL,
    credit_hours INT NOT NULL,
    level INT NOT NULL,
    lecturer_id VARCHAR(20) NULL,
    is_active TINYINT NOT NULL DEFAULT 1,
    CONSTRAINT ck_course_credits CHECK (credit_hours > 0),
    CONSTRAINT ck_course_active CHECK (is_active IN (0, 1)),
    CONSTRAINT fk_course_lecturer FOREIGN KEY (lecturer_id)
        REFERENCES faculty (staff_id) ON DELETE SET NULL
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS programme_course (
    programme_id INT NOT NULL,
    course_code VARCHAR(20) NOT NULL,
    PRIMARY KEY (programme_id, course_code),
    CONSTRAINT fk_programme_course_programme FOREIGN KEY (programme_id)
        REFERENCES programme (programme_id),
    CONSTRAINT fk_programme_course_course FOREIGN KEY (course_code)
        REFERENCES course (course_code)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS course_prerequisite (
    course_code VARCHAR(20) NOT NULL,
    prerequisite_code VARCHAR(20) NOT NULL,
    PRIMARY KEY (course_code, prerequisite_code),
    CONSTRAINT ck_prerequisite_not_self CHECK (course_code <> prerequisite_code),
    CONSTRAINT fk_prerequisite_course FOREIGN KEY (course_code)
        REFERENCES course (course_code),
    CONSTRAINT fk_prerequisite_required FOREIGN KEY (prerequisite_code)
        REFERENCES course (course_code)
) ENGINE=InnoDB;

-- The app stores the term and academic year on the enrollment.
-- A NULL score means ungraded. A zero score is a recorded grade.
CREATE TABLE IF NOT EXISTS enrollment (
    enrollment_id INT AUTO_INCREMENT PRIMARY KEY,
    student_id VARCHAR(20) NOT NULL,
    course_code VARCHAR(20) NOT NULL,
    semester TINYINT NOT NULL,
    academic_year CHAR(9) NOT NULL,
    score DECIMAL(5, 2) NULL,
    letter_grade VARCHAR(3) NULL,
    grade_point DECIMAL(3, 1) NULL,
    CONSTRAINT uq_enrollment_student_course_term UNIQUE (student_id, course_code, semester, academic_year),
    KEY ix_enrollment_class_list (course_code, semester, academic_year, student_id),
    CONSTRAINT ck_enrollment_semester CHECK (semester IN (1, 2)),
    CONSTRAINT ck_enrollment_grade CHECK (
        (score IS NULL AND letter_grade IS NULL AND grade_point IS NULL)
        OR (score IS NOT NULL AND score BETWEEN 0 AND 100
            AND letter_grade IS NOT NULL AND grade_point IS NOT NULL
            AND grade_point BETWEEN 0 AND 4)
    ),
    CONSTRAINT fk_enrollment_student FOREIGN KEY (student_id)
        REFERENCES student (student_id),
    CONSTRAINT fk_enrollment_course FOREIGN KEY (course_code)
        REFERENCES course (course_code)
) ENGINE=InnoDB;

CREATE TABLE IF NOT EXISTS fee (
    fee_id INT AUTO_INCREMENT PRIMARY KEY,
    student_id VARCHAR(20) NOT NULL,
    semester TINYINT NOT NULL,
    academic_year CHAR(9) NOT NULL,
    amount_due DECIMAL(12, 2) NOT NULL,
    amount_paid DECIMAL(12, 2) NOT NULL DEFAULT 0.00,
    CONSTRAINT uq_fee_student_term UNIQUE (student_id, semester, academic_year),
    KEY ix_fee_term (semester, academic_year, student_id),
    CONSTRAINT ck_fee_semester CHECK (semester IN (1, 2)),
    CONSTRAINT ck_fee_amounts CHECK (amount_due >= 0 AND amount_paid BETWEEN 0 AND amount_due),
    CONSTRAINT fk_fee_student FOREIGN KEY (student_id)
        REFERENCES student (student_id)
) ENGINE=InnoDB;
