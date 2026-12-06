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
 
