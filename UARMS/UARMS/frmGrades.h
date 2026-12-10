#pragma once
#include "SetupHelpers.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Grades (faculty: own courses; admin: all courses)
	/// </summary>
	public ref class frmGrades : public System::Windows::Forms::Form
	{
	public:
		frmGrades(User^ user)
		{
			InitializeComponent();
			Theme::ApplyDialog(this, "Assign, update and delete students' grades by course offering");
			currentUser = user;
			loading = false;
			selectedRegistrationId = 0;
			selectedHasGrade = false;
			selectedStudent = "";
			enteredById = "";
			try {
				SetupForm();
			}
			catch (Exception^ ex) {
				ShowDbError(ex, "");
			}
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmGrades()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblOffering;
	private: System::Windows::Forms::ComboBox^ cboOffering;
	private: System::Windows::Forms::Label^ lblSummary;
	private: System::Windows::Forms::DataGridView^ dgvList;
	private: System::Windows::Forms::Label^ lblStudentCaption;
	private: System::Windows::Forms::Label^ lblSelectedStudent;
	private: System::Windows::Forms::Label^ lblScore;
	private: System::Windows::Forms::TextBox^ txtScore;
	private: System::Windows::Forms::Label^ lblPreview;
	private: System::Windows::Forms::Button^ btnSaveGrade;
	private: System::Windows::Forms::Button^ btnDeleteGrade;
	private: System::Windows::Forms::Button^ btnClose;

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->lblOffering = (gcnew System::Windows::Forms::Label());
			this->cboOffering = (gcnew System::Windows::Forms::ComboBox());
			this->lblSummary = (gcnew System::Windows::Forms::Label());
			this->dgvList = (gcnew System::Windows::Forms::DataGridView());
			this->lblStudentCaption = (gcnew System::Windows::Forms::Label());
			this->lblSelectedStudent = (gcnew System::Windows::Forms::Label());
			this->lblScore = (gcnew System::Windows::Forms::Label());
			this->txtScore = (gcnew System::Windows::Forms::TextBox());
			this->lblPreview = (gcnew System::Windows::Forms::Label());
			this->btnSaveGrade = (gcnew System::Windows::Forms::Button());
			this->btnDeleteGrade = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvList))->BeginInit();
			this->SuspendLayout();
			// 
			// lblOffering
			// 
			this->lblOffering->AutoSize = true;
			this->lblOffering->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblOffering->Location = System::Drawing::Point(32, 24);
			this->lblOffering->Name = L"lblOffering";
			this->lblOffering->Size = System::Drawing::Size(63, 25);
			this->lblOffering->TabIndex = 0;
			this->lblOffering->Text = L"Course:";
			// 
			// cboOffering
			// 
			this->cboOffering->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboOffering->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboOffering->FormattingEnabled = true;
			this->cboOffering->Location = System::Drawing::Point(190, 20);
			this->cboOffering->Name = L"cboOffering";
			this->cboOffering->Size = System::Drawing::Size(770, 33);
			this->cboOffering->TabIndex = 1;
			this->cboOffering->SelectedIndexChanged += gcnew System::EventHandler(this, &frmGrades::cboOffering_SelectedIndexChanged);
			// 
			// lblSummary
			// 
			this->lblSummary->AutoSize = true;
			this->lblSummary->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSummary->Location = System::Drawing::Point(190, 62);
			this->lblSummary->Name = L"lblSummary";
			this->lblSummary->Size = System::Drawing::Size(40, 25);
			this->lblSummary->TabIndex = 2;
			this->lblSummary->Text = L"-";
			// 
			// dgvList
			// 
			this->dgvList->AllowUserToAddRows = false;
			this->dgvList->AllowUserToDeleteRows = false;
			this->dgvList->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvList->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvList->Location = System::Drawing::Point(32, 104);
			this->dgvList->MultiSelect = false;
			this->dgvList->Name = L"dgvList";
			this->dgvList->ReadOnly = true;
			this->dgvList->RowHeadersWidth = 51;
			this->dgvList->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvList->Size = System::Drawing::Size(928, 300);
			this->dgvList->TabIndex = 3;
			this->dgvList->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmGrades::dgvList_CellClick);
			// 
			// lblStudentCaption
			// 
			this->lblStudentCaption->AutoSize = true;
			this->lblStudentCaption->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblStudentCaption->Location = System::Drawing::Point(32, 424);
			this->lblStudentCaption->Name = L"lblStudentCaption";
			this->lblStudentCaption->Size = System::Drawing::Size(72, 25);
			this->lblStudentCaption->TabIndex = 4;
			this->lblStudentCaption->Text = L"Student:";
			// 
			// lblSelectedStudent
			// 
			this->lblSelectedStudent->AutoSize = true;
			this->lblSelectedStudent->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSelectedStudent->Location = System::Drawing::Point(190, 424);
			this->lblSelectedStudent->Name = L"lblSelectedStudent";
			this->lblSelectedStudent->Size = System::Drawing::Size(270, 25);
			this->lblSelectedStudent->TabIndex = 5;
			this->lblSelectedStudent->Text = L"(click a student in the table)";
			// 
			// lblScore
			// 
			this->lblScore->AutoSize = true;
			this->lblScore->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblScore->Location = System::Drawing::Point(32, 468);
			this->lblScore->Name = L"lblScore";
			this->lblScore->Size = System::Drawing::Size(126, 25);
			this->lblScore->TabIndex = 6;
			this->lblScore->Text = L"Score (0-100):";
			// 
			// txtScore
			// 
			this->txtScore->MaxLength = 6;
			this->txtScore->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtScore->Location = System::Drawing::Point(190, 464);
			this->txtScore->Name = L"txtScore";
			this->txtScore->Size = System::Drawing::Size(120, 32);
			this->txtScore->TabIndex = 7;
			this->txtScore->TextChanged += gcnew System::EventHandler(this, &frmGrades::txtScore_TextChanged);
			// 
			// lblPreview
			// 
			this->lblPreview->AutoSize = true;
			this->lblPreview->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblPreview->Location = System::Drawing::Point(326, 468);
			this->lblPreview->Name = L"lblPreview";
			this->lblPreview->Size = System::Drawing::Size(40, 25);
			this->lblPreview->TabIndex = 8;
			this->lblPreview->Text = L" ";
			// 
			// btnSaveGrade
			// 
			this->btnSaveGrade->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnSaveGrade->Location = System::Drawing::Point(32, 516);
			this->btnSaveGrade->Name = L"btnSaveGrade";
			this->btnSaveGrade->Size = System::Drawing::Size(160, 40);
			this->btnSaveGrade->TabIndex = 9;
			this->btnSaveGrade->Text = L"Save Grade";
			this->btnSaveGrade->UseVisualStyleBackColor = true;
			this->btnSaveGrade->Click += gcnew System::EventHandler(this, &frmGrades::btnSaveGrade_Click);
			// 
			// btnDeleteGrade
			// 
			this->btnDeleteGrade->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnDeleteGrade->Location = System::Drawing::Point(204, 516);
			this->btnDeleteGrade->Name = L"btnDeleteGrade";
			this->btnDeleteGrade->Size = System::Drawing::Size(160, 40);
			this->btnDeleteGrade->TabIndex = 10;
			this->btnDeleteGrade->Text = L"Delete Grade";
			this->btnDeleteGrade->UseVisualStyleBackColor = true;
			this->btnDeleteGrade->Click += gcnew System::EventHandler(this, &frmGrades::btnDeleteGrade_Click);
			// 
			// btnClose
			// 
			this->btnClose->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClose->Location = System::Drawing::Point(840, 516);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(120, 40);
			this->btnClose->TabIndex = 11;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmGrades::btnClose_Click);
			// 
			// frmGrades
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(992, 572);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnDeleteGrade);
			this->Controls->Add(this->btnSaveGrade);
			this->Controls->Add(this->lblPreview);
			this->Controls->Add(this->txtScore);
			this->Controls->Add(this->lblScore);
			this->Controls->Add(this->lblSelectedStudent);
			this->Controls->Add(this->lblStudentCaption);
			this->Controls->Add(this->dgvList);
			this->Controls->Add(this->lblSummary);
			this->Controls->Add(this->cboOffering);
			this->Controls->Add(this->lblOffering);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmGrades";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Grades";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvList))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	private:
		User^ currentUser;
		DataTable^ table;
		bool loading;                // true while the course list is being filled
		int selectedRegistrationId;  // 0 when no student is selected
		bool selectedHasGrade;
		String^ selectedStudent;
		String^ enteredById;         // facultyId, or the admin's staffId

		void SetupForm() {
			enteredById = ResolveEnteredBy();
			if (currentUser->IsFaculty()) this->Text = "Enter Grades";
			LoadOfferings();
		}

		// Who is recorded in grade.enteredBy
		String^ ResolveEnteredBy() {
			if (currentUser->IsFaculty()) return currentUser->facultyId;
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"SELECT a.staffId FROM admin_staff a JOIN person p ON p.personId = a.personId WHERE p.email = @e");
			cmd->Parameters->AddWithValue("@e", currentUser->email);
			Object^ value = Db::Scalar(cmd);
			if (value == nullptr || value == DBNull::Value) return gcnew String("ADMIN");
			return value->ToString();
		}

		// Faculty only see the courses they teach; admins see all offerings.
		void LoadOfferings() {
			MySqlCommand^ cmd = gcnew MySqlCommand();
			String^ sql =
				"SELECT o.offeringId AS id, CONCAT(o.courseCode, ' - ', c.title, '   (', s.name, ' ', s.academicYear, ')') AS label "
				"FROM course_offering o JOIN course c ON c.courseCode = o.courseCode "
				"JOIN semester s ON s.semesterId = o.semesterId";
			if (currentUser->IsFaculty()) {
				sql += " WHERE o.facultyId = @f";
				cmd->Parameters->AddWithValue("@f", currentUser->facultyId);
			}
			cmd->CommandText = sql + " ORDER BY s.startDate DESC, o.courseCode";
			loading = true;
			BindCombo(cboOffering, Db::GetTable(cmd), "label", "id");
			loading = false;
			if (cboOffering->Items->Count == 0) {
				lblSummary->Text = "No course offerings are assigned to you yet.";
				btnSaveGrade->Enabled = false;
				btnDeleteGrade->Enabled = false;
				return;
			}
			LoadStudents();
		}

		// Lists the students in the selected offering and any grade they have.
		// The letter grade and grade point are calculated by the Grade class.
		void LoadStudents() {
			ClearSelection();
			if (cboOffering->SelectedValue == nullptr) return;
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"SELECT r.registrationId AS RegistrationID, r.studentId AS StudentID, "
				"CONCAT(p.firstName, ' ', p.lastName) AS Name, g.score AS Score, "
				"g.enteredBy AS EnteredBy, g.dateEntered AS DateEntered "
				"FROM registration r JOIN student s ON s.studentId = r.studentId "
				"JOIN person p ON p.personId = s.personId "
				"LEFT JOIN grade g ON g.registrationId = r.registrationId "
				"WHERE r.offeringId = @o AND r.status = 'ENROLLED' ORDER BY r.studentId");
			cmd->Parameters->AddWithValue("@o", cboOffering->SelectedValue);
			table = Db::GetTable(cmd);
			table->Columns->Add("Letter", String::typeid);
			table->Columns->Add("GradePoint", String::typeid);

			int graded = 0;
			for each (DataRow ^ row in table->Rows) {
				if (row["Score"] == DBNull::Value) {
					row["Letter"] = gcnew String("-");
					row["GradePoint"] = gcnew String("-");
					continue;
				}
				double score = Convert::ToDouble(row["Score"]);
				row["Letter"] = LetterFor(score);
				row["GradePoint"] = GradePointFor(score).ToString("0.00");
				graded++;
			}

			dgvList->DataSource = table;
			HideColumns(dgvList, gcnew array<String^> { "RegistrationID" });
			if (dgvList->Columns->Contains("Letter")) dgvList->Columns["Letter"]->DisplayIndex = 4;
			if (dgvList->Columns->Contains("GradePoint")) dgvList->Columns["GradePoint"]->DisplayIndex = 5;
			if (dgvList->Columns->Contains("DateEntered")) dgvList->Columns["DateEntered"]->DefaultCellStyle->Format = "dd MMM yyyy";
			dgvList->ClearSelection();

			lblSummary->Text = String::Format("{0} student(s) enrolled, {1} graded, {2} still to grade.",
				table->Rows->Count, graded, table->Rows->Count - graded);
		}

		void ClearSelection() {
			selectedRegistrationId = 0;
			selectedHasGrade = false;
			selectedStudent = "";
			lblSelectedStudent->Text = "(click a student in the table)";
			txtScore->Clear();
			lblPreview->Text = " ";
		}

	private: System::Void cboOffering_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		if (loading) return;
		try { LoadStudents(); }
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}
	private: System::Void dgvList_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) return;
		DataGridViewRow^ row = dgvList->Rows[e->RowIndex];
		selectedRegistrationId = Convert::ToInt32(row->Cells["RegistrationID"]->Value);
		selectedStudent = CellText(row, "StudentID") + " - " + CellText(row, "Name");
		selectedHasGrade = CellText(row, "Score")->Length > 0;
		lblSelectedStudent->Text = selectedStudent;
		txtScore->Text = selectedHasGrade ? Convert::ToDouble(row->Cells["Score"]->Value).ToString("0.##") : String::Empty;
		txtScore->Focus();
		txtScore->SelectAll();
	}

		   // Live preview of the letter grade as the score is typed (Grade class).
	private: System::Void txtScore_TextChanged(System::Object^ sender, System::EventArgs^ e) {
		double score = 0;
		if (Double::TryParse(txtScore->Text->Trim(), score) && score >= 0 && score <= 100) {
			Grade grade(0, 0, score, "", "");
			lblPreview->Text = "= " + ToNet(grade.getLetterGrade()) + ", grade point " + grade.getGradePoint().ToString("0.00");
		}
		else {
			lblPreview->Text = " ";
		}
	}

		   // Insert or update the grade. One registration can have only one grade.
	private: System::Void btnSaveGrade_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedRegistrationId == 0) { SetupWarn("Click a student in the table first."); return; }
		double score = 0;
		if (!Double::TryParse(txtScore->Text->Trim(), score)) {
			SetupWarn("Enter the score as a number from 0 to 100.");
			return;
		}

		// The Grade class checks scores, so values outside 0-100 are ignored.
		String^ today = DateTime::Today.ToString("yyyy-MM-dd");
		Grade grade(0, selectedRegistrationId, Double::NaN, ToStd(enteredById), "");
		if (selectedHasGrade) grade.update(score, ToStd(enteredById), ToStd(today));
		else grade.assign(score, ToStd(enteredById), ToStd(today));
		if (grade.getScore() != score) {
			SetupWarn("The score must be between 0 and 100.");
			return;
		}

		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"INSERT INTO grade (registrationId, score, enteredBy, dateEntered) VALUES (@r, @s, @by, CURDATE()) "
				"ON DUPLICATE KEY UPDATE score = VALUES(score), enteredBy = VALUES(enteredBy), dateEntered = VALUES(dateEntered)");
			cmd->Parameters->AddWithValue("@r", grade.getRegistrationId());
			cmd->Parameters->AddWithValue("@s", grade.getScore());
			cmd->Parameters->AddWithValue("@by", ToNet(grade.getEnteredBy()));
			Db::Execute(cmd);

			String^ action = selectedHasGrade ? gcnew String("Grade updated") : gcnew String("Grade assigned");
			SetupInfo(String::Format("{0} for {1}: {2} = {3} (grade point {4:0.00}).",
				action, selectedStudent, grade.getScore(), ToNet(grade.getLetterGrade()), grade.getGradePoint()));
			LoadStudents();
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}

		   // DELETE a grade entered by mistake (the registration stays).
	private: System::Void btnDeleteGrade_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedRegistrationId == 0) { SetupWarn("Click a student in the table first."); return; }
		if (!selectedHasGrade) { SetupWarn("This student has no grade to delete yet."); return; }
		if (!SetupConfirm("Delete the grade for " + selectedStudent + "?")) return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM grade WHERE registrationId = @r");
			cmd->Parameters->AddWithValue("@r", selectedRegistrationId);
			Db::Execute(cmd);
			SetupInfo("Grade deleted.");
			LoadStudents();
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}
	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
