-- =====================================================================
-- University Academic Record Management System
-- =====================================================================
DROP DATABASE IF EXISTS uarms;
CREATE DATABASE uarms CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci;
USE uarms;

--  Organisation 
CREATE TABLE department (
    departmentId    VARCHAR(10)  NOT NULL PRIMARY KEY,
    departmentName  VARCHAR(200) NOT NULL UNIQUE,
    officeLocation  VARCHAR(100)
) ENGINE=InnoDB;

CREATE TABLE programme (
    programmeId      INT          NOT NULL AUTO_INCREMENT PRIMARY KEY,
    programmeName    VARCHAR(200) NOT NULL UNIQUE,
    departmentId     VARCHAR(10)  NOT NULL,
    duration         INT          NOT NULL DEFAULT 4,
    requiredCredits  INT          NOT NULL DEFAULT 120,   -- credits needed to graduate at ASHESI
    CONSTRAINT fk_programme_department FOREIGN KEY (departmentId)
        REFERENCES department(departmentId) ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT chk_programme_duration CHECK (duration BETWEEN 1 AND 7)
) ENGINE=InnoDB;

-- People (Person is the base; Student/Faculty/AdminStaff extend it)
CREATE TABLE person (
    personId     VARCHAR(20)  NOT NULL PRIMARY KEY,
    firstName    VARCHAR(100) NOT NULL,
    lastName     VARCHAR(100) NOT NULL,
    email        VARCHAR(150) NOT NULL UNIQUE,
    phoneNumber  VARCHAR(20)
) ENGINE=InnoDB;

CREATE TABLE student (
    studentId      VARCHAR(20) NOT NULL PRIMARY KEY,
    personId       VARCHAR(20) NOT NULL UNIQUE,
    programmeId    INT         NOT NULL,
    admissionYear  INT         NOT NULL,
    status         ENUM('ACTIVE','GRADUATED','WITHDRAWN') NOT NULL DEFAULT 'ACTIVE',
    -- financialStatus from the UML is calculated direclty from fee + payment (source of truth)
    CONSTRAINT fk_student_person FOREIGN KEY (personId) REFERENCES person(personId)
        ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_student_programme FOREIGN KEY (programmeId) REFERENCES programme(programmeId)
        ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE faculty (
    facultyId     VARCHAR(20) NOT NULL PRIMARY KEY,
    personId      VARCHAR(20) NOT NULL UNIQUE,
    departmentId  VARCHAR(10) NOT NULL,
    facultyRank   VARCHAR(50),             -- RANK is reserved keyword in mysql 8
    CONSTRAINT fk_faculty_person FOREIGN KEY (personId) REFERENCES person(personId)
        ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_faculty_department FOREIGN KEY (departmentId) REFERENCES department(departmentId)
        ON UPDATE CASCADE ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE admin_staff (
    staffId       VARCHAR(20) NOT NULL PRIMARY KEY,
    personId      VARCHAR(20) NOT NULL UNIQUE,
    departmentId  VARCHAR(10) NULL,
    role          VARCHAR(50),
    CONSTRAINT fk_admin_person FOREIGN KEY (personId) REFERENCES person(personId)
        ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_admin_department FOREIGN KEY (departmentId) REFERENCES department(departmentId)
        ON UPDATE CASCADE ON DELETE SET NULL
) ENGINE=InnoDB;

-- Login accounts. Role: 1 = Admin staff, 2 = Faculty, 3 = Student according to spec.
-- Passwords are stored as SHA-256 hashes.
CREATE TABLE users (
    id         INT          NOT NULL AUTO_INCREMENT PRIMARY KEY,
    FirstName  VARCHAR(100) NOT NULL,
    LastName   VARCHAR(100) NOT NULL,
    Email      VARCHAR(150) NOT NULL UNIQUE,
    Password   CHAR(64)     NOT NULL,
    Role       INT          NOT NULL,
    personId   VARCHAR(20)  NULL,
    CONSTRAINT fk_users_person FOREIGN KEY (personId) REFERENCES person(personId)
        ON UPDATE CASCADE ON DELETE SET NULL,
    CONSTRAINT chk_users_role CHECK (Role IN (1,2,3))
) ENGINE=InnoDB;

-- Courses 
CREATE TABLE course (
    courseCode    VARCHAR(15)  NOT NULL PRIMARY KEY,
    title         VARCHAR(300) NOT NULL,
    description   TEXT,
    creditHours   INT          NOT NULL,
    level         INT          NOT NULL,
    departmentId  VARCHAR(10)  NOT NULL,
    isActive      TINYINT(1)   NOT NULL DEFAULT 1,   -- deactivate instead of deleting, allows us to easily track what courses were offered previously
    CONSTRAINT fk_course_department FOREIGN KEY (departmentId) REFERENCES department(departmentId)
        ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT chk_course_credits CHECK (creditHours BETWEEN 1 AND 6),
    CONSTRAINT chk_course_level   CHECK (level IN (100,200,300,400,500,600,700))
) ENGINE=InnoDB;

CREATE TABLE course_prerequisite (
    courseCode              VARCHAR(15) NOT NULL,
    prerequisiteCourseCode  VARCHAR(15) NOT NULL,
    PRIMARY KEY (courseCode, prerequisiteCourseCode),
    CONSTRAINT fk_prereq_course FOREIGN KEY (courseCode) REFERENCES course(courseCode)
        ON UPDATE CASCADE ON DELETE CASCADE,
    CONSTRAINT fk_prereq_required FOREIGN KEY (prerequisiteCourseCode) REFERENCES course(courseCode)
        ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT chk_prereq_not_self CHECK (courseCode <> prerequisiteCourseCode)
) ENGINE=InnoDB;

CREATE TABLE semester (
    semesterId    INT         NOT NULL AUTO_INCREMENT PRIMARY KEY,
    name          VARCHAR(50) NOT NULL,
    academicYear  VARCHAR(9)  NOT NULL,          -- like '2025/2026' TODO: May have to reinforce format
    startDate     DATE        NOT NULL,
    endDate       DATE        NOT NULL,
    regOpenDate   DATE        NOT NULL,
    regCloseDate  DATE        NOT NULL,
    isCurrent     TINYINT(1)  NOT NULL DEFAULT 0,  -- semester is currently open for registration 
    UNIQUE KEY uq_semester (name, academicYear),
    CONSTRAINT chk_semester_dates CHECK (endDate > startDate AND regCloseDate >= regOpenDate)
) ENGINE=InnoDB;

CREATE TABLE course_offering (
    offeringId  INT         NOT NULL AUTO_INCREMENT PRIMARY KEY,
    courseCode  VARCHAR(15) NOT NULL,
    semesterId  INT         NOT NULL,
    facultyId   VARCHAR(20) NULL,
    capacity    INT         NOT NULL,
    UNIQUE KEY uq_offering (courseCode, semesterId),
    CONSTRAINT fk_offering_course FOREIGN KEY (courseCode) REFERENCES course(courseCode)
        ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_offering_semester FOREIGN KEY (semesterId) REFERENCES semester(semesterId)
        ON DELETE RESTRICT,
    CONSTRAINT fk_offering_faculty FOREIGN KEY (facultyId) REFERENCES faculty(facultyId)
        ON UPDATE CASCADE ON DELETE SET NULL,
    CONSTRAINT chk_offering_capacity CHECK (capacity > 0)
) ENGINE=InnoDB;

CREATE TABLE registration (
    registrationId    INT         NOT NULL AUTO_INCREMENT PRIMARY KEY,
    studentId         VARCHAR(20) NOT NULL,
    offeringId        INT         NOT NULL,
    registrationDate  DATE        NOT NULL,
    status            ENUM('ENROLLED','DROPPED') NOT NULL DEFAULT 'ENROLLED',
    UNIQUE KEY uq_registration (studentId, offeringId),
    INDEX idx_registration_offering_status (offeringId, status),
    CONSTRAINT fk_registration_student FOREIGN KEY (studentId) REFERENCES student(studentId)
        ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_registration_offering FOREIGN KEY (offeringId) REFERENCES course_offering(offeringId)
        ON DELETE RESTRICT
) ENGINE=InnoDB;

CREATE TABLE grade (
    gradeId         INT          NOT NULL AUTO_INCREMENT PRIMARY KEY,
    registrationId  INT          NOT NULL UNIQUE,      -- one grade per registration (UML 0..1)
    score           DECIMAL(5,2) NOT NULL,
    enteredBy       VARCHAR(20)  NOT NULL,
    dateEntered     DATE         NOT NULL,
    CONSTRAINT fk_grade_registration FOREIGN KEY (registrationId) REFERENCES registration(registrationId)
        ON DELETE RESTRICT,
    CONSTRAINT chk_grade_score CHECK (score BETWEEN 0 AND 100)
) ENGINE=InnoDB;

-- Finance
CREATE TABLE fee (
    feeId        INT           NOT NULL AUTO_INCREMENT PRIMARY KEY,
    studentId    VARCHAR(20)   NOT NULL,
    semesterId   INT           NOT NULL,
    description  VARCHAR(200)  NOT NULL,
    amountDue    DECIMAL(10,2) NOT NULL,
    createdAt    TIMESTAMP     NOT NULL DEFAULT CURRENT_TIMESTAMP,
    INDEX idx_fee_student (studentId),
    CONSTRAINT fk_fee_student FOREIGN KEY (studentId) REFERENCES student(studentId)
        ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_fee_semester FOREIGN KEY (semesterId) REFERENCES semester(semesterId)
        ON DELETE RESTRICT,
    CONSTRAINT chk_fee_amount CHECK (amountDue > 0)
) ENGINE=InnoDB;

CREATE TABLE payment (
    paymentId    INT           NOT NULL AUTO_INCREMENT PRIMARY KEY,
    feeId        INT           NOT NULL,
    amountPaid   DECIMAL(10,2) NOT NULL,
    paymentDate  DATE          NOT NULL,
    method       VARCHAR(30)   NOT NULL,
    receiptNo    VARCHAR(30)   NOT NULL UNIQUE,
    recordedBy   VARCHAR(150)  NOT NULL,
    CONSTRAINT fk_payment_fee FOREIGN KEY (feeId) REFERENCES fee(feeId) ON DELETE RESTRICT,
    CONSTRAINT chk_payment_amount CHECK (amountPaid > 0)
) ENGINE=InnoDB;

-- Academic standing
CREATE TABLE academic_standing (
    standingId       INT          NOT NULL AUTO_INCREMENT PRIMARY KEY,
    studentId        VARCHAR(20)  NOT NULL,
    semesterId       INT          NOT NULL,
    semesterGPA      DECIMAL(3,2) NOT NULL,
    cumulativeGPA    DECIMAL(3,2) NOT NULL,
    deanListStatus   TINYINT(1)   NOT NULL DEFAULT 0,
    probationStatus  TINYINT(1)   NOT NULL DEFAULT 0,
    calculatedOn     TIMESTAMP    NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    UNIQUE KEY uq_standing (studentId, semesterId),
    CONSTRAINT fk_standing_student FOREIGN KEY (studentId) REFERENCES student(studentId)
        ON UPDATE CASCADE ON DELETE RESTRICT,
    CONSTRAINT fk_standing_semester FOREIGN KEY (semesterId) REFERENCES semester(semesterId)
        ON DELETE RESTRICT
) ENGINE=InnoDB;

-- Configurable thresholds 
CREATE TABLE settings (
    settingKey    VARCHAR(50)  NOT NULL PRIMARY KEY,
    settingValue  DECIMAL(5,2) NOT NULL,
    description   VARCHAR(200)
) ENGINE=InnoDB;

-- View: balance and status of every fee
CREATE OR REPLACE VIEW v_fee_status AS
SELECT f.feeId, f.studentId, f.semesterId, f.description, f.amountDue,
       IFNULL(SUM(p.amountPaid), 0)               AS amountPaid,
       f.amountDue - IFNULL(SUM(p.amountPaid), 0) AS balance,
       CASE WHEN IFNULL(SUM(p.amountPaid), 0) >= f.amountDue THEN 'PAID'
            WHEN IFNULL(SUM(p.amountPaid), 0) > 0          THEN 'PARTIAL'
            ELSE 'UNPAID' END                       AS paymentStatus
FROM fee f
LEFT JOIN payment p ON p.feeId = f.feeId
GROUP BY f.feeId, f.studentId, f.semesterId, f.description, f.amountDue;



-- DEMO DATA 
INSERT INTO department VALUES
 ('CSIS', 'Computer Science and Information Systems', 'Engineering Block'),
 ('BA',   'Business Administration',                  'Business Block');

-- requiredCredits = 12 is a demo value so the graduating list has results.
INSERT INTO programme (programmeId, programmeName, departmentId, duration, requiredCredits) VALUES
 (1, 'BSc Computer Science',          'CSIS', 4, 12),
 (2, 'BSc Business Administration',   'BA',   4, 12);

INSERT INTO person VALUES
 ('P001', 'Ama',   'Mensah',  'ama.mensah@uarms.edu',   '0200000001'),
 ('P002', 'Kwame', 'Asante',  'kwame.asante@uarms.edu', '0200000002'),
 ('P003', 'Efua',  'Owusu',   'efua.owusu@uarms.edu',   '0200000003'),
 ('P004', 'Yaw',   'Darko',   'yaw.darko@uarms.edu',    '0200000004'),
 ('P010', 'Kojo',  'Owusu',   'kojo.owusu@uarms.edu',   '0240000010'),
 ('P020', 'Esi',   'Boateng', 'esi.boateng@uarms.edu',  '0260000020');

INSERT INTO student VALUES
 ('ASH1001', 'P001', 1, 2023, 'ACTIVE'),
 ('ASH1002', 'P002', 1, 2023, 'ACTIVE'),
 ('ASH1003', 'P003', 2, 2023, 'ACTIVE'),
 ('ASH1004', 'P004', 1, 2024, 'ACTIVE');

INSERT INTO faculty     VALUES ('FAC014', 'P010', 'CSIS', 'Senior Lecturer');
INSERT INTO admin_staff VALUES ('ADM008', 'P020', NULL,   'Records Officer');

-- Passwords: admin123, faculty123, student123
INSERT INTO users (FirstName, LastName, Email, Password, Role, personId) VALUES
 ('Esi',   'Boateng', 'esi.boateng@uarms.edu',  SHA2('admin123', 256),   1, 'P020'),
 ('Kojo',  'Owusu',   'kojo.owusu@uarms.edu',   SHA2('faculty123', 256), 2, 'P010'),
 ('Ama',   'Mensah',  'ama.mensah@uarms.edu',   SHA2('student123', 256), 3, 'P001'),
 ('Kwame', 'Asante',  'kwame.asante@uarms.edu', SHA2('student123', 256), 3, 'P002'),
 ('Efua',  'Owusu',   'efua.owusu@uarms.edu',   SHA2('student123', 256), 3, 'P003'),
 ('Yaw',   'Darko',   'yaw.darko@uarms.edu',    SHA2('student123', 256), 3, 'P004');

INSERT INTO course VALUES
 ('CS111',   'Introduction to Computing',            'Foundations of computing',     3, 100, 'CSIS', 1),
 ('MATH141', 'Calculus I',                           'Limits, derivatives, integrals',3, 100, 'CSIS', 1),
 ('CS212',   'Data Structures',                      'Lists, trees, graphs',          3, 200, 'CSIS', 1),
 ('CS313',   'Intermediate Computer Programming',    'OOP in C++',                    3, 300, 'CSIS', 1),
 ('CS331',   'Database Systems',                     'Relational design and SQL',     3, 300, 'CSIS', 1),
 ('BUSA101', 'Principles of Management',             'Management basics',             3, 100, 'BA',   1),
 ('BUSA201', 'Financial Accounting',                 'Accounting principles',         3, 200, 'BA',   1),
 ('ECON101', 'Microeconomics',                       'Markets and prices',            3, 100, 'BA',   1);

INSERT INTO course_prerequisite VALUES
 ('CS212', 'CS111'), ('CS313', 'CS212'), ('CS331', 'CS212'), ('BUSA201', 'BUSA101');

-- Semester 3 is the CURRENT registration semester. Its window is kept open until Jan 2027 for the demo.
INSERT INTO semester VALUES
 (1, 'Semester 1', '2025/2026', '2025-08-25', '2025-12-12', '2025-08-01', '2025-09-05', 0),
 (2, 'Semester 2', '2025/2026', '2026-01-19', '2026-05-08', '2026-01-05', '2026-01-30', 0),
 (3, 'Semester 2', '2026/2027', '2027-01-18', '2027-05-07', '2026-11-23', '2027-01-29', 1);

INSERT INTO course_offering VALUES
 (1,  'CS111',   1, 'FAC014', 40), (2,  'MATH141', 1, 'FAC014', 40),
 (3,  'BUSA101', 1, NULL,     40), (4,  'ECON101', 1, NULL,     40),
 (5,  'CS212',   2, 'FAC014', 40), (6,  'BUSA201', 2, NULL,     40),
 (7,  'ECON101', 2, NULL,     40),
 (8,  'CS313',   3, 'FAC014', 30), (9,  'CS331',   3, 'FAC014', 2),   -- capacity 2: demo 'course full'
 (10, 'CS212',   3, 'FAC014', 30), (11, 'BUSA201', 3, NULL,     30);

INSERT INTO registration VALUES
 (1,  'ASH1001', 1, '2025-08-20', 'ENROLLED'), (2,  'ASH1001', 2, '2025-08-20', 'ENROLLED'),
 (3,  'ASH1001', 5, '2026-01-10', 'ENROLLED'), (4,  'ASH1001', 7, '2026-01-10', 'ENROLLED'),
 (5,  'ASH1002', 1, '2025-08-21', 'ENROLLED'), (6,  'ASH1002', 2, '2025-08-21', 'ENROLLED'),
 (7,  'ASH1002', 5, '2026-01-11', 'ENROLLED'), (8,  'ASH1002', 7, '2026-01-11', 'ENROLLED'),
 (9,  'ASH1003', 3, '2025-08-22', 'ENROLLED'), (10, 'ASH1003', 4, '2025-08-22', 'ENROLLED'),
 (11, 'ASH1003', 6, '2026-01-12', 'ENROLLED'), (12, 'ASH1003', 7, '2026-01-12', 'ENROLLED'),
 (13, 'ASH1004', 1, '2025-08-23', 'ENROLLED'), (14, 'ASH1004', 2, '2025-08-23', 'ENROLLED'),
 (15, 'ASH1004', 7, '2026-01-13', 'ENROLLED');

INSERT INTO grade (registrationId, score, enteredBy, dateEntered) VALUES
 (1, 88, 'FAC014', '2025-12-15'), (2, 82, 'FAC014', '2025-12-15'),
 (3, 90, 'FAC014', '2026-05-12'), (4, 84, 'FAC014', '2026-05-12'),
 (5, 72, 'FAC014', '2025-12-15'), (6, 65, 'FAC014', '2025-12-15'),
 (7, 70, 'FAC014', '2026-05-12'), (8, 58, 'FAC014', '2026-05-12'),
 (9, 78, 'FAC014', '2025-12-15'), (10, 81, 'FAC014', '2025-12-15'),
 (11, 76, 'FAC014', '2026-05-12'), (12, 74, 'FAC014', '2026-05-12'),
 (13, 45, 'FAC014', '2025-12-15'), (14, 55, 'FAC014', '2025-12-15'),
 (15, 52, 'FAC014', '2026-05-12');

INSERT INTO fee (feeId, studentId, semesterId, description, amountDue) VALUES
 (1, 'ASH1001', 1, 'Tuition 2025/2026 Semester 1', 15000.00), (2, 'ASH1001', 2, 'Tuition 2025/2026 Semester 2', 15000.00),
 (3, 'ASH1002', 1, 'Tuition 2025/2026 Semester 1', 15000.00), (4, 'ASH1002', 2, 'Tuition 2025/2026 Semester 2', 15000.00),
 (5, 'ASH1003', 1, 'Tuition 2025/2026 Semester 1', 15000.00), (6, 'ASH1003', 2, 'Tuition 2025/2026 Semester 2', 15000.00),
 (7, 'ASH1004', 1, 'Tuition 2025/2026 Semester 1', 15000.00), (8, 'ASH1004', 2, 'Tuition 2025/2026 Semester 2', 15000.00);

-- Yaw (ASH1004) has paid only 10,000 of his Semester 2 fee, hence he is NOT cleared.
INSERT INTO payment (feeId, amountPaid, paymentDate, method, receiptNo, recordedBy) VALUES
 (1, 15000, '2025-08-15', 'Bank Transfer', 'R0001', 'esi.boateng@uarms.edu'),
 (2, 15000, '2026-01-08', 'Bank Transfer', 'R0002', 'esi.boateng@uarms.edu'),
 (3, 15000, '2025-08-16', 'Mobile Money',  'R0003', 'esi.boateng@uarms.edu'),
 (4, 15000, '2026-01-09', 'Mobile Money',  'R0004', 'esi.boateng@uarms.edu'),
 (5, 15000, '2025-08-17', 'Card',          'R0005', 'esi.boateng@uarms.edu'),
 (6, 15000, '2026-01-09', 'Card',          'R0006', 'esi.boateng@uarms.edu'),
 (7, 15000, '2025-08-18', 'Cash',          'R0007', 'esi.boateng@uarms.edu'),
 (8, 10000, '2026-01-10', 'Cash',          'R0008', 'esi.boateng@uarms.edu');

INSERT INTO settings VALUES
 ('DEANS_LIST_MIN_GPA',   3.50, 'Semester GPA needed for Dean''s List (PLACEHOLDER)'),
 ('PROBATION_BELOW_CGPA', 2.00, 'Probation when CGPA is below this (PLACEHOLDER)'),
 ('FIRST_CLASS_MIN',      3.60, 'Minimum CGPA for First Class (PLACEHOLDER)'),
 ('SECOND_UPPER_MIN',     3.00, 'Minimum CGPA for Second Class Upper (PLACEHOLDER)'),
 ('SECOND_LOWER_MIN',     2.50, 'Minimum CGPA for Second Class Lower (PLACEHOLDER)'),
 ('THIRD_CLASS_MIN',      2.00, 'Minimum CGPA for Third Class (PLACEHOLDER)'),
 ('GRADUATION_MIN_CGPA',  2.00, 'Minimum CGPA to graduate (PLACEHOLDER)');
 
