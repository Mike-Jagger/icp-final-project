#pragma once
#include "AcademicService.h"
#include "Theme.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Summary for frmStanding
	/// </summary>
	public ref class frmStanding : public System::Windows::Forms::Form
	{
	public:
		frmStanding(User^ user)
		{
			InitializeComponent();
			Theme::ApplyDialog(this, "GPA, Dean's List and probation");
			//
			//TODO: Add the constructor code here
			//
			currentUser = user;
			SetupForm();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmStanding()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblStudent;
	private: System::Windows::Forms::Label^ lblSemester;

	private: System::Windows::Forms::ComboBox^ cboStudent;
	private: System::Windows::Forms::ComboBox^ cboSemester;
	private: System::Windows::Forms::Button^ btnCalculate;
	private: System::Windows::Forms::Button^ btnCalculateAll;
	private: System::Windows::Forms::TextBox^ txtResult;
	private: System::Windows::Forms::Label^ lblFilter;
	private: System::Windows::Forms::ComboBox^ cboFilter;
	private: System::Windows::Forms::Button^ btnShowReport;
	private: System::Windows::Forms::DataGridView^ dgvStanding;

	private: System::Windows::Forms::Button^ btnClose;





	protected:

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		User^ currentUser;

		void ShowError(Exception^ ex) {
			MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		String^ SelectedStudentId() {
			if (cboStudent->SelectedValue == nullptr) return "";
			return cboStudent->SelectedValue->ToString();
		}

		void SetupForm() {
			bool isAdmin = currentUser->IsAdmin();
			cboStudent->Enabled = !currentUser->IsStudent();
			btnCalculateAll->Visible = isAdmin;
			lblFilter->Visible = !currentUser->IsStudent();
			cboFilter->Visible = !currentUser->IsStudent();
			if (currentUser->IsStudent()) {
				this->Text = "My Academic Standing";
				btnShowReport->Text = "Show My History";
			}

			cboFilter->Items->Clear();
			cboFilter->Items->Add("All students");
			cboFilter->Items->Add("Dean's List only");
			cboFilter->Items->Add("Probation only");
			cboFilter->SelectedIndex = 0;

			try {
				BindCombo(cboStudent, GetStudentList(currentUser), "label", "studentId");
				BindCombo(cboSemester, Db::GetTable(
					"SELECT semesterId, CONCAT(name, ' ', academicYear) AS label FROM semester ORDER BY startDate DESC"),
					"label", "semesterId");
				ShowReport();
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		DateTime SemesterStart(int semesterId) {
			MySqlCommand^ cmd = gcnew MySqlCommand("SELECT startDate FROM semester WHERE semesterId = @sem");
			cmd->Parameters->AddWithValue("@sem", semesterId);
			return Convert::ToDateTime(Db::Scalar(cmd));
		}

		// Calculates one student's standing for one semester with the AcademicStanding class.
		// Returns a text summary, or nullptr if the student has no graded course that semester.
		String^ CalculateFor(String^ studentId, int semesterId, DateTime semesterStart,
			const StandingRules& rules, bool save) {
			DataTable^ rows = GetGradedCourses(studentId);
			std::vector<CourseResult> semesterResults;
			std::vector<CourseResult> cumulativeResults;

			for each (DataRow ^ row in rows->Rows) {
				DateTime start = Convert::ToDateTime(row["startDate"]);
				if (start > semesterStart) continue;   // later semesters are not part of this CGPA
				CourseResult result = MakeResult(row);
				cumulativeResults.push_back(result);
				if (Convert::ToInt32(row["semesterId"]) == semesterId) semesterResults.push_back(result);
			}
			if (semesterResults.empty()) return nullptr;

			AcademicStanding standing(ToStd(studentId), semesterId);
			standing.evaluate(semesterResults, cumulativeResults, rules);

			if (save) {
				MySqlCommand^ cmd = gcnew MySqlCommand(
					"INSERT INTO academic_standing (studentId, semesterId, semesterGPA, cumulativeGPA, deanListStatus, probationStatus) "
					"VALUES (@s, @sem, @gpa, @cgpa, @dean, @prob) "
					"ON DUPLICATE KEY UPDATE semesterGPA = VALUES(semesterGPA), cumulativeGPA = VALUES(cumulativeGPA), "
					"deanListStatus = VALUES(deanListStatus), probationStatus = VALUES(probationStatus)");
				cmd->Parameters->AddWithValue("@s", studentId);
				cmd->Parameters->AddWithValue("@sem", semesterId);
				cmd->Parameters->AddWithValue("@gpa", Math::Round(standing.getSemesterGPA(), 2));
				cmd->Parameters->AddWithValue("@cgpa", Math::Round(standing.getCumulativeGPA(), 2));
				cmd->Parameters->AddWithValue("@dean", standing.checkDeanList());
				cmd->Parameters->AddWithValue("@prob", standing.checkProbation());
				Db::Execute(cmd);
			}

			return String::Format(
				"Student:            {0}\r\n"
				"Semester GPA:       {1:0.00}  ({2} credits)\r\n"
				"Cumulative GPA:     {3:0.00}  ({4} credits earned)\r\n"
				"Dean's List:        {5}\r\n"
				"Academic probation: {6}",
				studentId,
				standing.getSemesterGPA(), AcademicStanding::creditsAttempted(semesterResults),
				standing.getCumulativeGPA(), AcademicStanding::creditsEarned(cumulativeResults),
				standing.checkDeanList() ? gcnew String("YES") : gcnew String("No"),
				standing.checkProbation() ? gcnew String("YES") : gcnew String("No"));
		}

		// Saved standing: a student sees their own history; staff see one semester, filtered.
		void ShowReport() {
			MySqlCommand^ cmd = gcnew MySqlCommand();
			String^ sql =
				"SELECT a.studentId AS StudentID, CONCAT(p.firstName, ' ', p.lastName) AS Name, "
				"CONCAT(sem.name, ' ', sem.academicYear) AS Semester, a.semesterGPA AS SemesterGPA, "
				"a.cumulativeGPA AS CGPA, IF(a.deanListStatus = 1, 'Yes', 'No') AS DeansList, "
				"IF(a.probationStatus = 1, 'Yes', 'No') AS Probation "
				"FROM academic_standing a "
				"JOIN student s ON s.studentId = a.studentId "
				"JOIN person p ON p.personId = s.personId "
				"JOIN semester sem ON sem.semesterId = a.semesterId ";
			if (currentUser->IsStudent()) {
				sql += "WHERE a.studentId = @s ORDER BY sem.startDate";
				cmd->Parameters->AddWithValue("@s", currentUser->studentId);
			}
			else {
				if (cboSemester->SelectedValue == nullptr) return;
				sql += "WHERE a.semesterId = @sem";
				cmd->Parameters->AddWithValue("@sem", cboSemester->SelectedValue);
				if (cboFilter->SelectedIndex == 1) sql += " AND a.deanListStatus = 1";
				if (cboFilter->SelectedIndex == 2) sql += " AND a.probationStatus = 1";
				sql += " ORDER BY a.semesterGPA DESC";
			}
			cmd->CommandText = sql;
			dgvStanding->DataSource = Db::GetTable(cmd);
		}


		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->lblStudent = (gcnew System::Windows::Forms::Label());
			this->lblSemester = (gcnew System::Windows::Forms::Label());
			this->cboStudent = (gcnew System::Windows::Forms::ComboBox());
			this->cboSemester = (gcnew System::Windows::Forms::ComboBox());
			this->btnCalculate = (gcnew System::Windows::Forms::Button());
			this->btnCalculateAll = (gcnew System::Windows::Forms::Button());
			this->txtResult = (gcnew System::Windows::Forms::TextBox());
			this->lblFilter = (gcnew System::Windows::Forms::Label());
			this->cboFilter = (gcnew System::Windows::Forms::ComboBox());
			this->btnShowReport = (gcnew System::Windows::Forms::Button());
			this->dgvStanding = (gcnew System::Windows::Forms::DataGridView());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStanding))->BeginInit();
			this->SuspendLayout();
			// 
			// lblStudent
			// 
			this->lblStudent->AutoSize = true;
			this->lblStudent->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblStudent->Location = System::Drawing::Point(32, 26);
			this->lblStudent->Name = L"lblStudent";
			this->lblStudent->Size = System::Drawing::Size(86, 25);
			this->lblStudent->TabIndex = 0;
			this->lblStudent->Text = L"Student:";
			// 
			// lblSemester
			// 
			this->lblSemester->AutoSize = true;
			this->lblSemester->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSemester->Location = System::Drawing::Point(32, 70);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->Size = System::Drawing::Size(102, 25);
			this->lblSemester->TabIndex = 1;
			this->lblSemester->Text = L"Semester:";
			// 
			// cboStudent
			// 
			this->cboStudent->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboStudent->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboStudent->FormattingEnabled = true;
			this->cboStudent->Location = System::Drawing::Point(140, 22);
			this->cboStudent->Name = L"cboStudent";
			this->cboStudent->Size = System::Drawing::Size(420, 33);
			this->cboStudent->TabIndex = 2;
			// 
			// cboSemester
			// 
			this->cboSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboSemester->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboSemester->FormattingEnabled = true;
			this->cboSemester->Location = System::Drawing::Point(140, 66);
			this->cboSemester->Name = L"cboSemester";
			this->cboSemester->Size = System::Drawing::Size(420, 33);
			this->cboSemester->TabIndex = 3;
			// 
			// btnCalculate
			// 
			this->btnCalculate->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnCalculate->Location = System::Drawing::Point(32, 120);
			this->btnCalculate->Name = L"btnCalculate";
			this->btnCalculate->Size = System::Drawing::Size(240, 40);
			this->btnCalculate->TabIndex = 4;
			this->btnCalculate->Text = L"Calculate for Student";
			this->btnCalculate->UseVisualStyleBackColor = true;
			this->btnCalculate->Click += gcnew System::EventHandler(this, &frmStanding::btnCalculate_Click);
			// 
			// btnCalculateAll
			// 
			this->btnCalculateAll->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnCalculateAll->Location = System::Drawing::Point(284, 120);
			this->btnCalculateAll->Name = L"btnCalculateAll";
			this->btnCalculateAll->Size = System::Drawing::Size(276, 40);
			this->btnCalculateAll->TabIndex = 5;
			this->btnCalculateAll->Text = L"Calculate for All Students";
			this->btnCalculateAll->UseVisualStyleBackColor = true;
			this->btnCalculateAll->Click += gcnew System::EventHandler(this, &frmStanding::btnCalculateAll_Click);
			// 
			// txtResult
			// 
			this->txtResult->Font = (gcnew System::Drawing::Font(L"Consolas", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtResult->Location = System::Drawing::Point(32, 176);
			this->txtResult->Multiline = true;
			this->txtResult->Name = L"txtResult";
			this->txtResult->ReadOnly = true;
			this->txtResult->Size = System::Drawing::Size(866, 132);
			this->txtResult->TabIndex = 6;
			// 
			// lblFilter
			// 
			this->lblFilter->AutoSize = true;
			this->lblFilter->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblFilter->Location = System::Drawing::Point(32, 334);
			this->lblFilter->Name = L"lblFilter";
			this->lblFilter->Size = System::Drawing::Size(68, 25);
			this->lblFilter->TabIndex = 7;
			this->lblFilter->Text = L"Show:";
			// 
			// cboFilter
			// 
			this->cboFilter->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboFilter->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboFilter->FormattingEnabled = true;
			this->cboFilter->Location = System::Drawing::Point(100, 330);
			this->cboFilter->Name = L"cboFilter";
			this->cboFilter->Size = System::Drawing::Size(340, 33);
			this->cboFilter->TabIndex = 8;
			// 
			// btnShowReport
			// 
			this->btnShowReport->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnShowReport->Location = System::Drawing::Point(456, 326);
			this->btnShowReport->Name = L"btnShowReport";
			this->btnShowReport->Size = System::Drawing::Size(180, 40);
			this->btnShowReport->TabIndex = 9;
			this->btnShowReport->Text = L"Show Report";
			this->btnShowReport->UseVisualStyleBackColor = true;
			this->btnShowReport->Click += gcnew System::EventHandler(this, &frmStanding::btnShowReport_Click);
			// 
			// dgvStanding
			// 
			this->dgvStanding->AllowUserToAddRows = false;
			this->dgvStanding->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvStanding->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvStanding->Location = System::Drawing::Point(32, 382);
			this->dgvStanding->Name = L"dgvStanding";
			this->dgvStanding->RowHeadersWidth = 51;
			this->dgvStanding->RowTemplate->Height = 24;
			this->dgvStanding->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvStanding->Size = System::Drawing::Size(866, 210);
			this->dgvStanding->TabIndex = 10;
			// 
			// btnClose
			// 
			this->btnClose->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClose->Location = System::Drawing::Point(778, 608);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(120, 40);
			this->btnClose->TabIndex = 11;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmStanding::btnClose_Click);
			// 
			// frmStanding
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(930, 672);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->dgvStanding);
			this->Controls->Add(this->btnShowReport);
			this->Controls->Add(this->cboFilter);
			this->Controls->Add(this->lblFilter);
			this->Controls->Add(this->txtResult);
			this->Controls->Add(this->btnCalculateAll);
			this->Controls->Add(this->btnCalculate);
			this->Controls->Add(this->cboSemester);
			this->Controls->Add(this->cboStudent);
			this->Controls->Add(this->lblSemester);
			this->Controls->Add(this->lblStudent);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->Name = L"frmStanding";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Academic Standing";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStanding))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void btnShowReport_Click(System::Object^ sender, System::EventArgs^ e) {
		try { ShowReport(); }
		catch (Exception^ ex) { ShowError(ex); }
	}
	private: System::Void btnCalculate_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ studentId = SelectedStudentId();
		if (studentId->Length == 0 || cboSemester->SelectedValue == nullptr) {
			MessageBox::Show("Choose a student and a semester.");
			return;
		}
		int semesterId = Convert::ToInt32(cboSemester->SelectedValue);
		try {
			StandingRules rules = LoadStandingRules();
			bool save = currentUser->IsAdmin();   // only admin staff record official standing
			String^ summary = CalculateFor(studentId, semesterId, SemesterStart(semesterId), rules, save);
			if (summary == nullptr) {
				txtResult->Text = "No graded courses for this student in the selected semester.";
				return;
			}
			txtResult->Text = summary + (save ? gcnew String("\r\nSaved.") : gcnew String("\r\n(Preview only - admin staff record official standing.)"));
			ShowReport();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}
	private: System::Void btnCalculateAll_Click(System::Object^ sender, System::EventArgs^ e) {
		if (cboSemester->SelectedValue == nullptr) return;
		int semesterId = Convert::ToInt32(cboSemester->SelectedValue);
		try {
			StandingRules rules = LoadStandingRules();
			DateTime start = SemesterStart(semesterId);
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"SELECT DISTINCT r.studentId FROM registration r "
				"JOIN course_offering o ON o.offeringId = r.offeringId "
				"JOIN grade g ON g.registrationId = r.registrationId "
				"WHERE o.semesterId = @sem AND r.status <> 'DROPPED'");
			cmd->Parameters->AddWithValue("@sem", semesterId);
			int count = 0;
			for each (DataRow ^ row in Db::GetTable(cmd)->Rows) {
				if (CalculateFor(row["studentId"]->ToString(), semesterId, start, rules, true) != nullptr) count++;
			}
			txtResult->Text = String::Format("Standing calculated and saved for {0} student(s).", count);
			ShowReport();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}
	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
