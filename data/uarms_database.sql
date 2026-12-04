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


