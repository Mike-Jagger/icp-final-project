#pragma once
// Helper functions shared by the system setup forms.
// These cover messages, MySQL errors, ComboBoxes, grid filtering and new person IDs.
#include "AcademicService.h"
#include "Theme.h"

namespace UARMS {
    using namespace System;
    using namespace System::Data;
    using namespace System::Windows::Forms;
    using namespace MySql::Data::MySqlClient;

    // Messages
    inline void SetupWarn(String^ message) {
        MessageBox::Show(message, "System Setup", MessageBoxButtons::OK, MessageBoxIcon::Warning);
    }

    inline void SetupInfo(String^ message) {
        MessageBox::Show(message, "System Setup", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    inline bool SetupConfirm(String^ message) {
        return MessageBox::Show(message, "Confirm", MessageBoxButtons::YesNo, MessageBoxIcon::Question)
            == System::Windows::Forms::DialogResult::Yes;
    }

    // Converts common MySQL errors into short messages that users can understand.
    inline void ShowDbError(Exception^ ex, String^ inUseMessage) {
        MySqlException^ mx = dynamic_cast<MySqlException^>(ex);
        if (mx != nullptr) {
            if (mx->Number == 1062) { SetupWarn("That record already exists: an ID, code, name or email is already in use."); return; }
            if (mx->Number == 1451) { SetupWarn(inUseMessage); return; }
            if (mx->Number == 1452) { SetupWarn("A linked record (department, programme, course, semester ...) does not exist."); return; }
            if (mx->Number == 3819 || mx->Number == 4025) { SetupWarn("A value is outside the allowed range. Please check the numbers and dates."); return; }
        }
        MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    }

    // ComboBoxes
    // Adds an empty option such as "(none)".
    inline void AddNoneRow(DataTable^ dt, String^ text) {
        DataRow^ row = dt->NewRow();
        row["id"] = String::Empty;
        row["label"] = text;
        dt->Rows->InsertAt(row, 0);
    }

    inline DataTable^ DepartmentList(bool allowNone) {
        DataTable^ dt = Db::GetTable(
            "SELECT departmentId AS id, CONCAT(departmentId, ' - ', departmentName) AS label "
            "FROM department ORDER BY departmentId");
        if (allowNone) AddNoneRow(dt, "(none)");
        return dt;
    }

    inline DataTable^ ProgrammeList() {
        return Db::GetTable("SELECT programmeId AS id, programmeName AS label FROM programme ORDER BY programmeName");
    }

    inline DataTable^ CourseList(bool activeOnly) {
        String^ sql = "SELECT courseCode AS id, CONCAT(courseCode, ' - ', title) AS label FROM course";
        if (activeOnly) sql += " WHERE isActive = 1";
        return Db::GetTable(sql + " ORDER BY courseCode");
    }

    inline DataTable^ SemesterList() {
        return Db::GetTable(
            "SELECT semesterId AS id, CONCAT(name, ' ', academicYear, IF(isCurrent = 1, '  (current)', '')) AS label "
            "FROM semester ORDER BY startDate DESC");
    }

    inline DataTable^ FacultyList(bool allowNone) {
        DataTable^ dt = Db::GetTable(
            "SELECT f.facultyId AS id, CONCAT(p.firstName, ' ', p.lastName, ' (', f.facultyId, ')') AS label "
            "FROM faculty f JOIN person p ON p.personId = f.personId ORDER BY p.lastName, p.firstName");
        if (allowNone) AddNoneRow(dt, "(TBA)");
        return dt;
    }

    // Fills a ComboBox with a fixed list, such as ACTIVE or GRADUATED.
    inline void FillFixedCombo(ComboBox^ combo, array<String^>^ items) {
        combo->DataSource = nullptr;
        combo->Items->Clear();
        for each (String ^ item in items) combo->Items->Add(item);
        if (combo->Items->Count > 0) combo->SelectedIndex = 0;
    }

    // Gets the selected value, or DBNull for "(none)".
    inline Object^ ValueOrNull(ComboBox^ combo) {
        if (combo->SelectedValue == nullptr) return DBNull::Value;
        String^ value = combo->SelectedValue->ToString();
        if (value->Length == 0) return DBNull::Value;
        return value;
    }

    // Selects the item that matches the value; DBNull selects "(none)".
    inline void SelectValue(ComboBox^ combo, Object^ value) {
        if (value == nullptr || value == DBNull::Value) combo->SelectedValue = String::Empty;
        else combo->SelectedValue = value;
    }

    // Grids
    inline String^ CellText(DataGridViewRow^ row, String^ column) {
        Object^ value = row->Cells[column]->Value;
        return value == nullptr ? "" : value->ToString();
    }

    inline void HideColumns(DataGridView^ grid, array<String^>^ columns) {
        for each (String ^ column in columns) {
            if (grid->Columns->Contains(column)) grid->Columns[column]->Visible = false;
        }
    }

    // Filters grid rows as the user types.
    inline void ApplySearch(DataTable^ dt, String^ text, array<String^>^ columns) {
        if (dt == nullptr) return;
        String^ clean = text->Trim()->Replace("'", "''")->Replace("[", "")->Replace("]", "")
            ->Replace("%", "")->Replace("*", "");
        if (clean->Length == 0) {
            dt->DefaultView->RowFilter = "";
            return;
        }
        System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();
        for (int i = 0; i < columns->Length; i++) {
            if (i > 0) sb->Append(" OR ");
            sb->AppendFormat("CONVERT([{0}], 'System.String') LIKE '%{1}%'", columns[i], clean);
        }
        dt->DefaultView->RowFilter = sb->ToString();
    }

    // People
    // Finds the next available person ID, such as P001 or P002.
    inline String^ NextPersonId() {
        Object^ value = Db::Scalar(gcnew MySqlCommand(
            "SELECT IFNULL(MAX(CAST(SUBSTRING(personId, 2) AS UNSIGNED)), 0) + 1 "
            "FROM person WHERE personId REGEXP '^P[0-9]+$'"));
        return "P" + Convert::ToInt32(value).ToString("000");
    }

    inline bool LooksLikeEmail(String^ email) {
        int at = email->IndexOf('@');
        return at > 0 && email->IndexOf('.', at) > at + 1 && !email->EndsWith(".");
    }
}
