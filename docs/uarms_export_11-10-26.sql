-- phpMyAdmin SQL Dump
-- version 5.2.1
-- https://www.phpmyadmin.net/
--
-- Host: 127.0.0.1
-- Generation Time: Dec 10, 2026 at 02:19 PM
-- Server version: 10.4.32-MariaDB
-- PHP Version: 8.0.30

SET SQL_MODE = "NO_AUTO_VALUE_ON_ZERO";
START TRANSACTION;
SET time_zone = "+00:00";


/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;

--
-- Database: `uarms`
--
CREATE DATABASE IF NOT EXISTS `uarms` DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci;
USE `uarms`;

-- --------------------------------------------------------

--
-- Table structure for table `academic_standing`
--

DROP TABLE IF EXISTS `academic_standing`;
CREATE TABLE `academic_standing` (
  `standingId` int(11) NOT NULL,
  `studentId` varchar(20) NOT NULL,
  `semesterId` int(11) NOT NULL,
  `semesterGPA` decimal(3,2) NOT NULL,
  `cumulativeGPA` decimal(3,2) NOT NULL,
  `deanListStatus` tinyint(1) NOT NULL DEFAULT 0,
  `probationStatus` tinyint(1) NOT NULL DEFAULT 0,
  `calculatedOn` timestamp NOT NULL DEFAULT current_timestamp() ON UPDATE current_timestamp()
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `admin_staff`
--

DROP TABLE IF EXISTS `admin_staff`;
CREATE TABLE `admin_staff` (
  `staffId` varchar(20) NOT NULL,
  `personId` varchar(20) NOT NULL,
  `departmentId` varchar(10) DEFAULT NULL,
  `role` varchar(50) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `admin_staff`
--

INSERT INTO `admin_staff` (`staffId`, `personId`, `departmentId`, `role`) VALUES
('ADM008', 'P020', NULL, 'Records Officer');

-- --------------------------------------------------------

--
-- Table structure for table `course`
--

DROP TABLE IF EXISTS `course`;
CREATE TABLE `course` (
  `courseCode` varchar(15) NOT NULL,
  `title` varchar(300) NOT NULL,
  `description` text DEFAULT NULL,
  `creditHours` int(11) NOT NULL,
  `level` int(11) NOT NULL,
  `departmentId` varchar(10) NOT NULL,
  `isActive` tinyint(1) NOT NULL DEFAULT 1
) ;

--
-- Dumping data for table `course`
--

INSERT INTO `course` (`courseCode`, `title`, `description`, `creditHours`, `level`, `departmentId`, `isActive`) VALUES
('BUSA101', 'Principles of Management', 'Management basics', 3, 100, 'BA', 1),
('BUSA201', 'Financial Accounting', 'Accounting principles', 3, 200, 'BA', 1),
('CS111', 'Introduction to Computing', 'Foundations of computing', 3, 100, 'CSIS', 1),
('CS212', 'Data Structures', 'Lists, trees, graphs', 3, 200, 'CSIS', 1),
('CS313', 'Intermediate Computer Programming', 'OOP in C++', 3, 300, 'CSIS', 1),
('CS331', 'Database Systems', 'Relational design and SQL', 3, 300, 'CSIS', 1),
('CS415', 'Software Engineering', '', 4, 400, 'CSIS', 1),
('ECON101', 'Microeconomics', 'Markets and prices', 3, 100, 'BA', 1),
('MATH141', 'Calculus I', 'Limits, derivatives, integrals', 3, 100, 'CSIS', 1);

-- --------------------------------------------------------

--
-- Table structure for table `course_offering`
--

DROP TABLE IF EXISTS `course_offering`;
CREATE TABLE `course_offering` (
  `offeringId` int(11) NOT NULL,
  `courseCode` varchar(15) NOT NULL,
  `semesterId` int(11) NOT NULL,
  `facultyId` varchar(20) DEFAULT NULL,
  `capacity` int(11) NOT NULL
) ;

--
-- Dumping data for table `course_offering`
--

INSERT INTO `course_offering` (`offeringId`, `courseCode`, `semesterId`, `facultyId`, `capacity`) VALUES
(1, 'CS111', 1, 'FAC014', 40),
(2, 'MATH141', 1, 'FAC014', 40),
(3, 'BUSA101', 1, NULL, 40),
(4, 'ECON101', 1, NULL, 40),
(5, 'CS212', 2, 'FAC014', 40),
(6, 'BUSA201', 2, NULL, 40),
(7, 'ECON101', 2, NULL, 40),
(8, 'CS313', 3, 'FAC014', 30),
(9, 'CS331', 3, 'FAC014', 2),
(10, 'CS212', 3, 'FAC014', 30),
(11, 'BUSA201', 3, NULL, 30);

-- --------------------------------------------------------

--
-- Table structure for table `course_prerequisite`
--

DROP TABLE IF EXISTS `course_prerequisite`;
CREATE TABLE `course_prerequisite` (
  `courseCode` varchar(15) NOT NULL,
  `prerequisiteCourseCode` varchar(15) NOT NULL
) ;

--
-- Dumping data for table `course_prerequisite`
--

INSERT INTO `course_prerequisite` (`courseCode`, `prerequisiteCourseCode`) VALUES
('BUSA201', 'BUSA101'),
('CS212', 'CS111'),
('CS313', 'CS212'),
('CS331', 'CS212');

-- --------------------------------------------------------

--
-- Table structure for table `department`
--

DROP TABLE IF EXISTS `department`;
CREATE TABLE `department` (
  `departmentId` varchar(10) NOT NULL,
  `departmentName` varchar(200) NOT NULL,
  `officeLocation` varchar(100) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `department`
--

INSERT INTO `department` (`departmentId`, `departmentName`, `officeLocation`) VALUES
('BA', 'Business Administration', 'Business Block'),
('CSIS', 'Computer Science and Information Systems', 'Engineering Block'),
('MATH', 'Mathematics', 'Engineering Block');

-- --------------------------------------------------------

--
-- Table structure for table `faculty`
--

DROP TABLE IF EXISTS `faculty`;
CREATE TABLE `faculty` (
  `facultyId` varchar(20) NOT NULL,
  `personId` varchar(20) NOT NULL,
  `departmentId` varchar(10) NOT NULL,
  `facultyRank` varchar(50) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `faculty`
--

INSERT INTO `faculty` (`facultyId`, `personId`, `departmentId`, `facultyRank`) VALUES
('FAC013', 'P023', 'CSIS', 'Lecturer'),
('FAC014', 'P010', 'CSIS', 'Senior Lecturer');

-- --------------------------------------------------------

--
-- Table structure for table `fee`
--

DROP TABLE IF EXISTS `fee`;
CREATE TABLE `fee` (
  `feeId` int(11) NOT NULL,
  `studentId` varchar(20) NOT NULL,
  `semesterId` int(11) NOT NULL,
  `description` varchar(200) NOT NULL,
  `amountDue` decimal(10,2) NOT NULL,
  `createdAt` timestamp NOT NULL DEFAULT current_timestamp()
) ;

--
-- Dumping data for table `fee`
--

INSERT INTO `fee` (`feeId`, `studentId`, `semesterId`, `description`, `amountDue`, `createdAt`) VALUES
(1, 'ASH1001', 1, 'Tuition 2025/2026 Semester 1', 15000.00, '2026-12-10 11:38:51'),
(2, 'ASH1001', 2, 'Tuition 2025/2026 Semester 2', 15000.00, '2026-12-10 11:38:51'),
(3, 'ASH1002', 1, 'Tuition 2025/2026 Semester 1', 15000.00, '2026-12-10 11:38:51'),
(4, 'ASH1002', 2, 'Tuition 2025/2026 Semester 2', 15000.00, '2026-12-10 11:38:51'),
(5, 'ASH1003', 1, 'Tuition 2025/2026 Semester 1', 15000.00, '2026-12-10 11:38:51'),
(6, 'ASH1003', 2, 'Tuition 2025/2026 Semester 2', 15000.00, '2026-12-10 11:38:51'),
(7, 'ASH1004', 1, 'Tuition 2025/2026 Semester 1', 15000.00, '2026-12-10 11:38:51'),
(8, 'ASH1004', 2, 'Tuition 2025/2026 Semester 2', 15000.00, '2026-12-10 11:38:51'),
(9, 'ASH1005', 3, 'Fees semester 2 2026 2027', 14000.00, '2026-12-10 12:33:15');

-- --------------------------------------------------------

--
-- Table structure for table `grade`
--

DROP TABLE IF EXISTS `grade`;
CREATE TABLE `grade` (
  `gradeId` int(11) NOT NULL,
  `registrationId` int(11) NOT NULL,
  `score` decimal(5,2) NOT NULL,
  `enteredBy` varchar(20) NOT NULL,
  `dateEntered` date NOT NULL
) ;

--
-- Dumping data for table `grade`
--

INSERT INTO `grade` (`gradeId`, `registrationId`, `score`, `enteredBy`, `dateEntered`) VALUES
(1, 1, 88.00, 'FAC014', '2025-12-15'),
(2, 2, 82.00, 'FAC014', '2025-12-15'),
(3, 3, 90.00, 'FAC014', '2026-05-12'),
(4, 4, 84.00, 'FAC014', '2026-05-12'),
(5, 5, 72.00, 'FAC014', '2025-12-15'),
(6, 6, 65.00, 'FAC014', '2025-12-15'),
(7, 7, 70.00, 'FAC014', '2026-05-12'),
(8, 8, 58.00, 'FAC014', '2026-05-12'),
(9, 9, 78.00, 'FAC014', '2025-12-15'),
(10, 10, 81.00, 'FAC014', '2025-12-15'),
(11, 11, 76.00, 'FAC014', '2026-05-12'),
(12, 12, 74.00, 'FAC014', '2026-05-12'),
(13, 13, 45.00, 'FAC014', '2025-12-15'),
(14, 14, 55.00, 'FAC014', '2025-12-15'),
(15, 15, 52.00, 'FAC014', '2026-05-12'),
(16, 16, 89.00, 'FAC014', '2026-12-10');

-- --------------------------------------------------------

--
-- Table structure for table `payment`
--

DROP TABLE IF EXISTS `payment`;
CREATE TABLE `payment` (
  `paymentId` int(11) NOT NULL,
  `feeId` int(11) NOT NULL,
  `amountPaid` decimal(10,2) NOT NULL,
  `paymentDate` date NOT NULL,
  `method` varchar(30) NOT NULL,
  `receiptNo` varchar(30) NOT NULL,
  `recordedBy` varchar(150) NOT NULL
) ;

--
-- Dumping data for table `payment`
--

INSERT INTO `payment` (`paymentId`, `feeId`, `amountPaid`, `paymentDate`, `method`, `receiptNo`, `recordedBy`) VALUES
(1, 1, 15000.00, '2025-08-15', 'Bank Transfer', 'R0001', 'esi.boateng@uarms.edu'),
(2, 2, 15000.00, '2026-01-08', 'Bank Transfer', 'R0002', 'esi.boateng@uarms.edu'),
(3, 3, 15000.00, '2025-08-16', 'Mobile Money', 'R0003', 'esi.boateng@uarms.edu'),
(4, 4, 15000.00, '2026-01-09', 'Mobile Money', 'R0004', 'esi.boateng@uarms.edu'),
(5, 5, 15000.00, '2025-08-17', 'Card', 'R0005', 'esi.boateng@uarms.edu'),
(6, 6, 15000.00, '2026-01-09', 'Card', 'R0006', 'esi.boateng@uarms.edu'),
(7, 7, 15000.00, '2025-08-18', 'Cash', 'R0007', 'esi.boateng@uarms.edu'),
(8, 8, 10000.00, '2026-01-10', 'Cash', 'R0008', 'esi.boateng@uarms.edu'),
(9, 9, 14000.00, '2026-12-10', 'Cash', 'RO100', 'esi.boateng@uarms.edu');

-- --------------------------------------------------------

--
-- Table structure for table `person`
--

DROP TABLE IF EXISTS `person`;
CREATE TABLE `person` (
  `personId` varchar(20) NOT NULL,
  `firstName` varchar(100) NOT NULL,
  `lastName` varchar(100) NOT NULL,
  `email` varchar(150) NOT NULL,
  `phoneNumber` varchar(20) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `person`
--

INSERT INTO `person` (`personId`, `firstName`, `lastName`, `email`, `phoneNumber`) VALUES
('P001', 'Ama', 'Mensah', 'ama.mensah@uarms.edu', '0200000001'),
('P002', 'Kwame', 'Asante', 'kwame.asante@uarms.edu', '0200000002'),
('P003', 'Efua', 'Owusu', 'efua.owusu@uarms.edu', '0200000003'),
('P004', 'Yaw', 'Darko', 'yaw.darko@uarms.edu', '0200000004'),
('P010', 'Kojo', 'Owusu', 'kojo.owusu@uarms.edu', '0240000010'),
('P020', 'Esi', 'Boateng', 'esi.boateng@uarms.edu', '0260000020'),
('P021', 'Kofi', 'Adjei', 'kofi@ashesi.edu.gh', '020000000105'),
('P023', 'Gerard', 'Afwa', 'gerard.afw@ashesi.edu.gh', '0000000001');

-- --------------------------------------------------------

--
-- Table structure for table `programme`
--

DROP TABLE IF EXISTS `programme`;
CREATE TABLE `programme` (
  `programmeId` int(11) NOT NULL,
  `programmeName` varchar(200) NOT NULL,
  `departmentId` varchar(10) NOT NULL,
  `duration` int(11) NOT NULL DEFAULT 4,
  `requiredCredits` int(11) NOT NULL DEFAULT 120
) ;

--
-- Dumping data for table `programme`
--

INSERT INTO `programme` (`programmeId`, `programmeName`, `departmentId`, `duration`, `requiredCredits`) VALUES
(1, 'BSc Computer Science', 'CSIS', 4, 12),
(2, 'BSc Business Administration', 'BA', 4, 12),
(3, 'Bsc Mathematics', 'CSIS', 5, 20);

-- --------------------------------------------------------

--
-- Table structure for table `registration`
--

DROP TABLE IF EXISTS `registration`;
CREATE TABLE `registration` (
  `registrationId` int(11) NOT NULL,
  `studentId` varchar(20) NOT NULL,
  `offeringId` int(11) NOT NULL,
  `registrationDate` date NOT NULL,
  `status` enum('ENROLLED','DROPPED') NOT NULL DEFAULT 'ENROLLED'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `registration`
--

INSERT INTO `registration` (`registrationId`, `studentId`, `offeringId`, `registrationDate`, `status`) VALUES
(1, 'ASH1001', 1, '2025-08-20', 'ENROLLED'),
(2, 'ASH1001', 2, '2025-08-20', 'ENROLLED'),
(3, 'ASH1001', 5, '2026-01-10', 'ENROLLED'),
(4, 'ASH1001', 7, '2026-01-10', 'ENROLLED'),
(5, 'ASH1002', 1, '2025-08-21', 'ENROLLED'),
(6, 'ASH1002', 2, '2025-08-21', 'ENROLLED'),
(7, 'ASH1002', 5, '2026-01-11', 'ENROLLED'),
(8, 'ASH1002', 7, '2026-01-11', 'ENROLLED'),
(9, 'ASH1003', 3, '2025-08-22', 'ENROLLED'),
(10, 'ASH1003', 4, '2025-08-22', 'ENROLLED'),
(11, 'ASH1003', 6, '2026-01-12', 'ENROLLED'),
(12, 'ASH1003', 7, '2026-01-12', 'ENROLLED'),
(13, 'ASH1004', 1, '2025-08-23', 'ENROLLED'),
(14, 'ASH1004', 2, '2025-08-23', 'ENROLLED'),
(15, 'ASH1004', 7, '2026-01-13', 'ENROLLED'),
(16, 'ASH1001', 8, '2026-12-10', 'ENROLLED');

-- --------------------------------------------------------

--
-- Table structure for table `semester`
--

DROP TABLE IF EXISTS `semester`;
CREATE TABLE `semester` (
  `semesterId` int(11) NOT NULL,
  `name` varchar(50) NOT NULL,
  `academicYear` varchar(9) NOT NULL,
  `startDate` date NOT NULL,
  `endDate` date NOT NULL,
  `regOpenDate` date NOT NULL,
  `regCloseDate` date NOT NULL,
  `isCurrent` tinyint(1) NOT NULL DEFAULT 0
) ;

--
-- Dumping data for table `semester`
--

INSERT INTO `semester` (`semesterId`, `name`, `academicYear`, `startDate`, `endDate`, `regOpenDate`, `regCloseDate`, `isCurrent`) VALUES
(1, 'Semester 1', '2025/2026', '2025-08-25', '2025-12-12', '2025-08-01', '2025-09-05', 0),
(2, 'Semester 2', '2025/2026', '2026-01-19', '2026-05-08', '2026-01-05', '2026-01-30', 0),
(3, 'Semester 2', '2026/2027', '2027-01-18', '2027-05-07', '2026-11-23', '2027-01-29', 1);

-- --------------------------------------------------------

--
-- Table structure for table `settings`
--

DROP TABLE IF EXISTS `settings`;
CREATE TABLE `settings` (
  `settingKey` varchar(50) NOT NULL,
  `settingValue` decimal(5,2) NOT NULL,
  `description` varchar(200) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `settings`
--

INSERT INTO `settings` (`settingKey`, `settingValue`, `description`) VALUES
('DEANS_LIST_MIN_GPA', 3.50, 'Semester GPA needed for Dean\'s List (PLACEHOLDER)'),
('FIRST_CLASS_MIN', 3.60, 'Minimum CGPA for First Class (PLACEHOLDER)'),
('GRADUATION_MIN_CGPA', 2.00, 'Minimum CGPA to graduate (PLACEHOLDER)'),
('PROBATION_BELOW_CGPA', 2.00, 'Probation when CGPA is below this (PLACEHOLDER)'),
('SECOND_LOWER_MIN', 2.50, 'Minimum CGPA for Second Class Lower (PLACEHOLDER)'),
('SECOND_UPPER_MIN', 3.00, 'Minimum CGPA for Second Class Upper (PLACEHOLDER)'),
('THIRD_CLASS_MIN', 2.00, 'Minimum CGPA for Third Class (PLACEHOLDER)');

-- --------------------------------------------------------

--
-- Table structure for table `student`
--

DROP TABLE IF EXISTS `student`;
CREATE TABLE `student` (
  `studentId` varchar(20) NOT NULL,
  `personId` varchar(20) NOT NULL,
  `programmeId` int(11) NOT NULL,
  `admissionYear` int(11) NOT NULL,
  `status` enum('ACTIVE','GRADUATED','WITHDRAWN') NOT NULL DEFAULT 'ACTIVE'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `student`
--

INSERT INTO `student` (`studentId`, `personId`, `programmeId`, `admissionYear`, `status`) VALUES
('ASH1001', 'P001', 1, 2023, 'ACTIVE'),
('ASH1002', 'P002', 1, 2023, 'ACTIVE'),
('ASH1003', 'P003', 2, 2023, 'ACTIVE'),
('ASH1004', 'P004', 1, 2024, 'ACTIVE'),
('ASH1005', 'P021', 1, 2026, 'ACTIVE');

-- --------------------------------------------------------

--
-- Table structure for table `users`
--

DROP TABLE IF EXISTS `users`;
CREATE TABLE `users` (
  `id` int(11) NOT NULL,
  `FirstName` varchar(100) NOT NULL,
  `LastName` varchar(100) NOT NULL,
  `Email` varchar(150) NOT NULL,
  `Password` char(64) NOT NULL,
  `Role` int(11) NOT NULL,
  `personId` varchar(20) DEFAULT NULL
) ;

--
-- Dumping data for table `users`
--

INSERT INTO `users` (`id`, `FirstName`, `LastName`, `Email`, `Password`, `Role`, `personId`) VALUES
(1, 'Esi', 'Boateng', 'esi.boateng@uarms.edu', '240be518fabd2724ddb6f04eeb1da5967448d7e831c08c8fa822809f74c720a9', 1, 'P020'),
(2, 'Kojo', 'Owusu', 'kojo.owusu@uarms.edu', '27041f5856c7387a997252694afb048d1aa939228ffcdbd6285b979b8da20e7a', 2, 'P010'),
(3, 'Ama', 'Mensah', 'ama.mensah@uarms.edu', '703b0a3d6ad75b649a28adde7d83c6251da457549263bc7ff45ec709b0a8448b', 3, 'P001'),
(4, 'Kwame', 'Asante', 'kwame.asante@uarms.edu', '703b0a3d6ad75b649a28adde7d83c6251da457549263bc7ff45ec709b0a8448b', 3, 'P002'),
(5, 'Efua', 'Owusu', 'efua.owusu@uarms.edu', '703b0a3d6ad75b649a28adde7d83c6251da457549263bc7ff45ec709b0a8448b', 3, 'P003'),
(6, 'Yaw', 'Darko', 'yaw.darko@uarms.edu', '703b0a3d6ad75b649a28adde7d83c6251da457549263bc7ff45ec709b0a8448b', 3, 'P004'),
(7, 'Kofi', 'Adjei', 'kofi@ashesi.edu.gh', '703b0a3d6ad75b649a28adde7d83c6251da457549263bc7ff45ec709b0a8448b', 3, 'P021'),
(9, 'Gerard', 'Afwa', 'gerard.afw@ashesi.edu.gh', '27041f5856c7387a997252694afb048d1aa939228ffcdbd6285b979b8da20e7a', 2, 'P023');

-- --------------------------------------------------------

--
-- Stand-in structure for view `v_fee_status`
-- (See below for the actual view)
--
DROP VIEW IF EXISTS `v_fee_status`;
CREATE TABLE `v_fee_status` (
`feeId` int(11)
,`studentId` varchar(20)
,`semesterId` int(11)
,`description` varchar(200)
,`amountDue` decimal(10,2)
,`amountPaid` decimal(32,2)
,`balance` decimal(33,2)
,`paymentStatus` varchar(7)
);

-- --------------------------------------------------------

--
-- Structure for view `v_fee_status`
--
DROP TABLE IF EXISTS `v_fee_status`;

DROP VIEW IF EXISTS `v_fee_status`;
CREATE ALGORITHM=UNDEFINED DEFINER=`root`@`localhost` SQL SECURITY DEFINER VIEW `v_fee_status`  AS SELECT `f`.`feeId` AS `feeId`, `f`.`studentId` AS `studentId`, `f`.`semesterId` AS `semesterId`, `f`.`description` AS `description`, `f`.`amountDue` AS `amountDue`, ifnull(sum(`p`.`amountPaid`),0) AS `amountPaid`, `f`.`amountDue`- ifnull(sum(`p`.`amountPaid`),0) AS `balance`, CASE WHEN ifnull(sum(`p`.`amountPaid`),0) >= `f`.`amountDue` THEN 'PAID' WHEN ifnull(sum(`p`.`amountPaid`),0) > 0 THEN 'PARTIAL' ELSE 'UNPAID' END AS `paymentStatus` FROM (`fee` `f` left join `payment` `p` on(`p`.`feeId` = `f`.`feeId`)) GROUP BY `f`.`feeId`, `f`.`studentId`, `f`.`semesterId`, `f`.`description`, `f`.`amountDue` ;

--
-- Indexes for dumped tables
--

--
-- Indexes for table `academic_standing`
--
ALTER TABLE `academic_standing`
  ADD PRIMARY KEY (`standingId`),
  ADD UNIQUE KEY `uq_standing` (`studentId`,`semesterId`),
  ADD KEY `fk_standing_semester` (`semesterId`);

--
-- Indexes for table `admin_staff`
--
ALTER TABLE `admin_staff`
  ADD PRIMARY KEY (`staffId`),
  ADD UNIQUE KEY `personId` (`personId`),
  ADD KEY `fk_admin_department` (`departmentId`);

--
-- Indexes for table `course`
--
ALTER TABLE `course`
  ADD PRIMARY KEY (`courseCode`),
  ADD KEY `fk_course_department` (`departmentId`);

--
-- Indexes for table `course_offering`
--
ALTER TABLE `course_offering`
  ADD PRIMARY KEY (`offeringId`),
  ADD UNIQUE KEY `uq_offering` (`courseCode`,`semesterId`),
  ADD KEY `fk_offering_semester` (`semesterId`),
  ADD KEY `fk_offering_faculty` (`facultyId`);

--
-- Indexes for table `course_prerequisite`
--
ALTER TABLE `course_prerequisite`
  ADD PRIMARY KEY (`courseCode`,`prerequisiteCourseCode`),
  ADD KEY `fk_prereq_required` (`prerequisiteCourseCode`);

--
-- Indexes for table `department`
--
ALTER TABLE `department`
  ADD PRIMARY KEY (`departmentId`),
  ADD UNIQUE KEY `departmentName` (`departmentName`);

--
-- Indexes for table `faculty`
--
ALTER TABLE `faculty`
  ADD PRIMARY KEY (`facultyId`),
  ADD UNIQUE KEY `personId` (`personId`),
  ADD KEY `fk_faculty_department` (`departmentId`);

--
-- Indexes for table `fee`
--
ALTER TABLE `fee`
  ADD PRIMARY KEY (`feeId`),
  ADD KEY `idx_fee_student` (`studentId`),
  ADD KEY `fk_fee_semester` (`semesterId`);

--
-- Indexes for table `grade`
--
ALTER TABLE `grade`
  ADD PRIMARY KEY (`gradeId`),
  ADD UNIQUE KEY `registrationId` (`registrationId`);

--
-- Indexes for table `payment`
--
ALTER TABLE `payment`
  ADD PRIMARY KEY (`paymentId`),
  ADD UNIQUE KEY `receiptNo` (`receiptNo`),
  ADD KEY `fk_payment_fee` (`feeId`);

--
-- Indexes for table `person`
--
ALTER TABLE `person`
  ADD PRIMARY KEY (`personId`),
  ADD UNIQUE KEY `email` (`email`);

--
-- Indexes for table `programme`
--
ALTER TABLE `programme`
  ADD PRIMARY KEY (`programmeId`),
  ADD UNIQUE KEY `programmeName` (`programmeName`),
  ADD KEY `fk_programme_department` (`departmentId`);

--
-- Indexes for table `registration`
--
ALTER TABLE `registration`
  ADD PRIMARY KEY (`registrationId`),
  ADD UNIQUE KEY `uq_registration` (`studentId`,`offeringId`),
  ADD KEY `idx_registration_offering_status` (`offeringId`,`status`);

--
-- Indexes for table `semester`
--
ALTER TABLE `semester`
  ADD PRIMARY KEY (`semesterId`),
  ADD UNIQUE KEY `uq_semester` (`name`,`academicYear`);

--
-- Indexes for table `settings`
--
ALTER TABLE `settings`
  ADD PRIMARY KEY (`settingKey`);

--
-- Indexes for table `student`
--
ALTER TABLE `student`
  ADD PRIMARY KEY (`studentId`),
  ADD UNIQUE KEY `personId` (`personId`),
  ADD KEY `fk_student_programme` (`programmeId`);

--
-- Indexes for table `users`
--
ALTER TABLE `users`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `Email` (`Email`),
  ADD KEY `fk_users_person` (`personId`);

--
-- AUTO_INCREMENT for dumped tables
--

--
-- AUTO_INCREMENT for table `academic_standing`
--
ALTER TABLE `academic_standing`
  MODIFY `standingId` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `course_offering`
--
ALTER TABLE `course_offering`
  MODIFY `offeringId` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `fee`
--
ALTER TABLE `fee`
  MODIFY `feeId` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `grade`
--
ALTER TABLE `grade`
  MODIFY `gradeId` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `payment`
--
ALTER TABLE `payment`
  MODIFY `paymentId` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `programme`
--
ALTER TABLE `programme`
  MODIFY `programmeId` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `registration`
--
ALTER TABLE `registration`
  MODIFY `registrationId` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=17;

--
-- AUTO_INCREMENT for table `semester`
--
ALTER TABLE `semester`
  MODIFY `semesterId` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `users`
--
ALTER TABLE `users`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT;

--
-- Constraints for dumped tables
--

--
-- Constraints for table `academic_standing`
--
ALTER TABLE `academic_standing`
  ADD CONSTRAINT `fk_standing_semester` FOREIGN KEY (`semesterId`) REFERENCES `semester` (`semesterId`),
  ADD CONSTRAINT `fk_standing_student` FOREIGN KEY (`studentId`) REFERENCES `student` (`studentId`) ON UPDATE CASCADE;

--
-- Constraints for table `admin_staff`
--
ALTER TABLE `admin_staff`
  ADD CONSTRAINT `fk_admin_department` FOREIGN KEY (`departmentId`) REFERENCES `department` (`departmentId`) ON DELETE SET NULL ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_admin_person` FOREIGN KEY (`personId`) REFERENCES `person` (`personId`) ON UPDATE CASCADE;

--
-- Constraints for table `course`
--
ALTER TABLE `course`
  ADD CONSTRAINT `fk_course_department` FOREIGN KEY (`departmentId`) REFERENCES `department` (`departmentId`) ON UPDATE CASCADE;

--
-- Constraints for table `course_offering`
--
ALTER TABLE `course_offering`
  ADD CONSTRAINT `fk_offering_course` FOREIGN KEY (`courseCode`) REFERENCES `course` (`courseCode`) ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_offering_faculty` FOREIGN KEY (`facultyId`) REFERENCES `faculty` (`facultyId`) ON DELETE SET NULL ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_offering_semester` FOREIGN KEY (`semesterId`) REFERENCES `semester` (`semesterId`);

--
-- Constraints for table `course_prerequisite`
--
ALTER TABLE `course_prerequisite`
  ADD CONSTRAINT `fk_prereq_course` FOREIGN KEY (`courseCode`) REFERENCES `course` (`courseCode`) ON DELETE CASCADE ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_prereq_required` FOREIGN KEY (`prerequisiteCourseCode`) REFERENCES `course` (`courseCode`) ON UPDATE CASCADE;

--
-- Constraints for table `faculty`
--
ALTER TABLE `faculty`
  ADD CONSTRAINT `fk_faculty_department` FOREIGN KEY (`departmentId`) REFERENCES `department` (`departmentId`) ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_faculty_person` FOREIGN KEY (`personId`) REFERENCES `person` (`personId`) ON UPDATE CASCADE;

--
-- Constraints for table `fee`
--
ALTER TABLE `fee`
  ADD CONSTRAINT `fk_fee_semester` FOREIGN KEY (`semesterId`) REFERENCES `semester` (`semesterId`),
  ADD CONSTRAINT `fk_fee_student` FOREIGN KEY (`studentId`) REFERENCES `student` (`studentId`) ON UPDATE CASCADE;

--
-- Constraints for table `grade`
--
ALTER TABLE `grade`
  ADD CONSTRAINT `fk_grade_registration` FOREIGN KEY (`registrationId`) REFERENCES `registration` (`registrationId`);

--
-- Constraints for table `payment`
--
ALTER TABLE `payment`
  ADD CONSTRAINT `fk_payment_fee` FOREIGN KEY (`feeId`) REFERENCES `fee` (`feeId`);

--
-- Constraints for table `programme`
--
ALTER TABLE `programme`
  ADD CONSTRAINT `fk_programme_department` FOREIGN KEY (`departmentId`) REFERENCES `department` (`departmentId`) ON UPDATE CASCADE;

--
-- Constraints for table `registration`
--
ALTER TABLE `registration`
  ADD CONSTRAINT `fk_registration_offering` FOREIGN KEY (`offeringId`) REFERENCES `course_offering` (`offeringId`),
  ADD CONSTRAINT `fk_registration_student` FOREIGN KEY (`studentId`) REFERENCES `student` (`studentId`) ON UPDATE CASCADE;

--
-- Constraints for table `student`
--
ALTER TABLE `student`
  ADD CONSTRAINT `fk_student_person` FOREIGN KEY (`personId`) REFERENCES `person` (`personId`) ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_student_programme` FOREIGN KEY (`programmeId`) REFERENCES `programme` (`programmeId`) ON UPDATE CASCADE;

--
-- Constraints for table `users`
--
ALTER TABLE `users`
  ADD CONSTRAINT `fk_users_person` FOREIGN KEY (`personId`) REFERENCES `person` (`personId`) ON DELETE SET NULL ON UPDATE CASCADE;
COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
