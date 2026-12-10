#pragma once

// Links the database results to the Grade, Fee and AcademicStanding classes.
#include <vector>
#include <string>
#include "Interop.h"
#include "Db.h"
#include "User.h"
#include "Grade.h"
#include "Fee.h"
#include "AcademicStanding.h"

namespace UARMS {
    using namespace System;
    using namespace System::Data;
    using namespace System::Windows::Forms;
    using namespace MySql::Data::MySqlClient;

    // Loads the academic thresholds from the settings table.
    inline StandingRules LoadStandingRules() {
        StandingRules rules;
        DataTable^ dt = Db::GetTable("SELECT settingKey, settingValue FROM settings");
        for each (DataRow ^ row in dt->Rows) {
            String^ key = row["settingKey"]->ToString();
            double value = Convert::ToDouble(row["settingValue"]);
            if (key->Equals("DEANS_LIST_MIN_GPA"))        rules.deansListMinGpa = value;
            else if (key->Equals("PROBATION_BELOW_CGPA")) rules.probationBelowCgpa = value;
            else if (key->Equals("FIRST_CLASS_MIN"))      rules.firstClassMin = value;
            else if (key->Equals("SECOND_UPPER_MIN"))     rules.secondUpperMin = value;
            else if (key->Equals("SECOND_LOWER_MIN"))     rules.secondLowerMin = value;
            else if (key->Equals("THIRD_CLASS_MIN"))      rules.thirdClassMin = value;
            else if (key->Equals("GRADUATION_MIN_CGPA"))  rules.graduationMinCgpa = value;
        }
        return rules;
    }

    // Gets all graded courses for a student, starting with the oldest semester.
    inline DataTable^ GetGradedCourses(String^ studentId) {
        MySqlCommand^ cmd = gcnew MySqlCommand(
            "SELECT sem.semesterId, sem.name AS semesterName, sem.academicYear, sem.startDate, "
            "c.courseCode, c.title, c.creditHours, g.score "
            "FROM registration r "
            "JOIN course_offering o ON o.offeringId = r.offeringId "
            "JOIN course c ON c.courseCode = o.courseCode "
            "JOIN semester sem ON sem.semesterId = o.semesterId "
            "JOIN grade g ON g.registrationId = r.registrationId "
            "WHERE r.studentId = @id AND r.status <> 'DROPPED' "
            "ORDER BY sem.startDate, c.courseCode");
        cmd->Parameters->AddWithValue("@id", studentId);
        return Db::GetTable(cmd);
    }

    // Builds a CourseResult from a row containing score and creditHours.
    // The grade point is taken from the Grade class so the app uses one grading scale.
    inline CourseResult MakeResult(DataRow^ row) {
        Grade grade(0, 0, Convert::ToDouble(row["score"]), "", "");
        CourseResult result;
        result.creditHours = Convert::ToInt32(row["creditHours"]);
        result.gradePoint = grade.getGradePoint();
        return result;
    }

    inline String^ LetterFor(double score) {
        Grade grade(0, 0, score, "", "");
        return ToNet(grade.getLetterGrade());
    }

    inline double GradePointFor(double score) {
        Grade grade(0, 0, score, "", "");
        return grade.getGradePoint();
    }

    // Gets the course codes passed by the student (grade point above 0).
    inline std::vector<std::string> GetPassedCourseCodes(String^ studentId) {
        std::vector<std::string> passed;
        DataTable^ dt = GetGradedCourses(studentId);
        for each (DataRow ^ row in dt->Rows) {
            if (GradePointFor(Convert::ToDouble(row["score"])) > 0.0) {
                passed.push_back(ToStd(row["courseCode"]->ToString()));
            }
        }
        return passed;
    }

    // Checks whether the student has cleared their fees.
    inline bool IsFinanciallyCleared(String^ studentId, double% balanceOut) {
        MySqlCommand^ cmd = gcnew MySqlCommand(
            "SELECT feeId, amountDue, amountPaid FROM v_fee_status WHERE studentId = @id");
        cmd->Parameters->AddWithValue("@id", studentId);
        DataTable^ dt = Db::GetTable(cmd);

        std::vector<Fee> fees;
        for each (DataRow ^ row in dt->Rows) {
            fees.push_back(Fee(Convert::ToInt32(row["feeId"]), ToStd(studentId),
                Convert::ToDouble(row["amountDue"]), Convert::ToDouble(row["amountPaid"])));
        }
        balanceOut = Fee::totalBalance(fees);
        return Fee::isStudentCleared(fees);
    }

    // Gets students for a ComboBox. Students see only themselves; staff see everyone.
    inline DataTable^ GetStudentList(User^ user) {
        MySqlCommand^ cmd = gcnew MySqlCommand();
        String^ sql = "SELECT s.studentId, CONCAT(s.studentId, ' - ', p.firstName, ' ', p.lastName) AS label "
            "FROM student s JOIN person p ON p.personId = s.personId";
        if (user->IsStudent()) {
            sql += " WHERE s.studentId = @id";
            cmd->Parameters->AddWithValue("@id", user->studentId);
        }
        cmd->CommandText = sql + " ORDER BY s.studentId";
        return Db::GetTable(cmd);
    }

    // Fills a ComboBox from a DataTable. Display and value members are set first.
    inline void BindCombo(ComboBox^ combo, DataTable^ dt, String^ displayColumn, String^ valueColumn) {
        combo->DataSource = nullptr;
        combo->DisplayMember = displayColumn;
        combo->ValueMember = valueColumn;
        combo->DataSource = dt;
    }

    // Formats money values, for example 15,000.00.
    inline String^ Money(double amount) {
        return String::Format("{0:N2}", amount);
    }
}
