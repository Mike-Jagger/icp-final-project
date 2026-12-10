#pragma once
#include "AcademicService.h"
#include "Theme.h"
#include "Course.h"
#include "Semester.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for frmRegistration
	/// </summary>
	public ref class frmRegistration : public System::Windows::Forms::Form
	{
	public:
		frmRegistration(User^ user)
		{
			InitializeComponent();
			Theme::ApplyDialog(this, "Register or drop courses for the current semester");
			//
			//TODO: Add the constructor code here
			//
			currentUser = user;
			loading = false;
			currentSemesterId = 0;
			SetupForm();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmRegistration()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblStudent;
	private: System::Windows::Forms::Label^ lblSemester;
	private: System::Windows::Forms::Label^ lblClearance;
	private: System::Windows::Forms::Label^ lblAvailable;
	private: System::Windows::Forms::ComboBox^ cboStudent;
	private: System::Windows::Forms::DataGridView^ dgvOfferings;
	private: System::Windows::Forms::Button^ btnRegister;
	private: System::Windows::Forms::Label^ lblMine;
	private: System::Windows::Forms::DataGridView^ dgvMyCourses;
	private: System::Windows::Forms::Button^ btnDrop;
	private: System::Windows::Forms::Button^ btnClose;



	protected:

	protected:

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		User^ currentUser;
		bool loading;
		int currentSemesterId;
		String^ semName;
		String^ semYear;
		String^ regOpen;    // yyyy-MM-dd
		String^ regClose;   // yyyy-MM-dd

		void ShowError(Exception^ ex) {
			MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		void Warn(String^ message) {
			MessageBox::Show(message, "Course Registration", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}

		String^ SelectedStudentId() {
			if (cboStudent->SelectedValue == nullptr) return "";
			return cboStudent->SelectedValue->ToString();
		}

		// CHECK REGISTRATION DATES - decided by Member 2's Semester class.
		bool IsRegistrationWindowOpen() {
			Semester semester(currentSemesterId, ToStd(semName), ToStd(semYear), "", "",
				ToStd(regOpen), ToStd(regClose), true);
			String^ today = DateTime::Today.ToString("yyyy-MM-dd");
			return semester.isRegistrationOpen(ToStd(today));
		}

		// CHECK AVAILABLE SEATS - capacity minus students currently enrolled.
		int SeatsLeft(int offeringId) {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"SELECT o.capacity - (SELECT COUNT(*) FROM registration r "
				"WHERE r.offeringId = o.offeringId AND r.status = 'ENROLLED') "
				"FROM course_offering o WHERE o.offeringId = @o");
			cmd->Parameters->AddWithValue("@o", offeringId);
			return Convert::ToInt32(Db::Scalar(cmd));
		}

		// CHECK COURSE PREREQUISITES - decided by Member 2's Course class.
		bool PrerequisitesMet(String^ courseCode, const std::vector<std::string>& passed, String^% missingOut) {
			missingOut = "";
			MySqlCommand^ courseCmd = gcnew MySqlCommand(
				"SELECT title, IFNULL(description, '') AS description, creditHours, level, departmentId, isActive "
				"FROM course WHERE courseCode = @c");
			courseCmd->Parameters->AddWithValue("@c", courseCode);
			DataTable^ dt = Db::GetTable(courseCmd);
			if (dt->Rows->Count == 0) { missingOut = "course not found"; return false; }
			DataRow^ c = dt->Rows[0];

			// 1. Build the Course object
			Course course(ToStd(courseCode), ToStd(c["title"]->ToString()), ToStd(c["description"]->ToString()),
				Convert::ToInt32(c["creditHours"]), Convert::ToInt32(c["level"]),
				ToStd(c["departmentId"]->ToString()), Convert::ToBoolean(c["isActive"]));

			// 2. Load its prerequisites from course_prerequisite
			MySqlCommand^ preCmd = gcnew MySqlCommand(
				"SELECT prerequisiteCourseCode FROM course_prerequisite WHERE courseCode = @c");
			preCmd->Parameters->AddWithValue("@c", courseCode);
			for each (DataRow ^ row in Db::GetTable(preCmd)->Rows) {
				course.addPrerequisite(ToStd(row["prerequisiteCourseCode"]->ToString()));
			}

			// 3. Ask the Course object
			if (course.isPrerequisiteMet(passed)) return true;

			for (const std::string& required : course.getPrerequisites()) {
				bool found = false;
				for (const std::string& done : passed) {
					if (done == required) { found = true; break; }
				}
				if (!found) missingOut += ToNet(required) + " ";
			}
			return false;
		}

		void SetupForm() {
			cboStudent->Enabled = currentUser->IsAdmin();
			if (currentUser->IsStudent()) this->Text = "Register or Drop Courses";
			if (currentUser->IsFaculty()) { btnRegister->Enabled = false; btnDrop->Enabled = false; }
			try {
				DataTable^ sem = Db::GetTable(
					"SELECT semesterId, name, academicYear, "
					"DATE_FORMAT(regOpenDate, '%Y-%m-%d') AS regOpen, DATE_FORMAT(regCloseDate, '%Y-%m-%d') AS regClose "
					"FROM semester WHERE isCurrent = 1 LIMIT 1");
				if (sem->Rows->Count == 0) {
					lblSemester->Text = "No current semester is set. Ask the admin to mark one as current.";
					btnRegister->Enabled = false;
					btnDrop->Enabled = false;
					return;
				}
				DataRow^ row = sem->Rows[0];
				currentSemesterId = Convert::ToInt32(row["semesterId"]);
				semName = row["name"]->ToString();
				semYear = row["academicYear"]->ToString();
				regOpen = row["regOpen"]->ToString();
				regClose = row["regClose"]->ToString();
				lblSemester->Text = "Semester: " + semName + " " + semYear + "   |   Registration: " + regOpen +
					" to " + regClose + (IsRegistrationWindowOpen() ? gcnew String("  (OPEN)") : gcnew String("  (CLOSED)"));

				loading = true;
				BindCombo(cboStudent, GetStudentList(currentUser), "label", "studentId");
				loading = false;
				LoadForStudent();
			}
			catch (Exception^ ex) {
				loading = false;
				ShowError(ex);
			}
		}

		void LoadForStudent() {
			String^ studentId = SelectedStudentId();
			if (studentId->Length == 0 || currentSemesterId == 0) return;

			double balance = 0;
			if (IsFinanciallyCleared(studentId, balance)) {
				lblClearance->Text = "Financial clearance: CLEARED";
				lblClearance->ForeColor = Palette::Success();
			}
			else {
				lblClearance->Text = "Financial clearance: NOT CLEARED - balance GHS " + Money(balance) + ". Registration is blocked.";
				lblClearance->ForeColor = Palette::Danger();
			}

			MySqlCommand^ offerCmd = gcnew MySqlCommand(
				"SELECT o.offeringId AS OfferingID, c.courseCode AS Course, c.title AS Title, c.creditHours AS Credits, "
				"IFNULL(CONCAT(p.firstName, ' ', p.lastName), 'TBA') AS Lecturer, o.capacity AS Capacity, "
				"o.capacity - (SELECT COUNT(*) FROM registration r WHERE r.offeringId = o.offeringId AND r.status = 'ENROLLED') AS SeatsLeft, "
				"IFNULL((SELECT GROUP_CONCAT(cp.prerequisiteCourseCode) FROM course_prerequisite cp "
				"WHERE cp.courseCode = c.courseCode), 'None') AS Prerequisites "
				"FROM course_offering o JOIN course c ON c.courseCode = o.courseCode "
				"LEFT JOIN faculty f ON f.facultyId = o.facultyId LEFT JOIN person p ON p.personId = f.personId "
				"WHERE o.semesterId = @sem AND c.isActive = 1 ORDER BY c.courseCode");
			offerCmd->Parameters->AddWithValue("@sem", currentSemesterId);
			dgvOfferings->DataSource = Db::GetTable(offerCmd);

			MySqlCommand^ mineCmd = gcnew MySqlCommand(
				"SELECT r.registrationId AS RegistrationID, c.courseCode AS Course, c.title AS Title, "
				"c.creditHours AS Credits, r.registrationDate AS RegisteredOn, r.status AS Status "
				"FROM registration r JOIN course_offering o ON o.offeringId = r.offeringId "
				"JOIN course c ON c.courseCode = o.courseCode "
				"WHERE r.studentId = @s AND o.semesterId = @sem ORDER BY c.courseCode");
			mineCmd->Parameters->AddWithValue("@s", studentId);
			mineCmd->Parameters->AddWithValue("@sem", currentSemesterId);
			dgvMyCourses->DataSource = Db::GetTable(mineCmd);
		}


		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->lblStudent = (gcnew System::Windows::Forms::Label());
			this->lblSemester = (gcnew System::Windows::Forms::Label());
			this->lblClearance = (gcnew System::Windows::Forms::Label());
			this->lblAvailable = (gcnew System::Windows::Forms::Label());
			this->cboStudent = (gcnew System::Windows::Forms::ComboBox());
			this->dgvOfferings = (gcnew System::Windows::Forms::DataGridView());
			this->btnRegister = (gcnew System::Windows::Forms::Button());
			this->lblMine = (gcnew System::Windows::Forms::Label());
			this->dgvMyCourses = (gcnew System::Windows::Forms::DataGridView());
			this->btnDrop = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvOfferings))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvMyCourses))->BeginInit();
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
			this->lblSemester->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSemester->Location = System::Drawing::Point(32, 74);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->Size = System::Drawing::Size(108, 20);
			this->lblSemester->TabIndex = 1;
			this->lblSemester->Text = L"Semester: -";
			// 
			// lblClearance
			// 
			this->lblClearance->AutoSize = true;
			this->lblClearance->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblClearance->Location = System::Drawing::Point(32, 104);
			this->lblClearance->Name = L"lblClearance";
			this->lblClearance->Size = System::Drawing::Size(192, 20);
			this->lblClearance->TabIndex = 2;
			this->lblClearance->Text = L"Financial clearance: -";
			// 
			// lblAvailable
			// 
			this->lblAvailable->AutoSize = true;
			this->lblAvailable->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblAvailable->Location = System::Drawing::Point(32, 150);
			this->lblAvailable->Name = L"lblAvailable";
			this->lblAvailable->Size = System::Drawing::Size(286, 25);
			this->lblAvailable->TabIndex = 3;
			this->lblAvailable->Text = L"Available courses this semester";
			// 
			// cboStudent
			// 
			this->cboStudent->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboStudent->FormattingEnabled = true;
			this->cboStudent->Location = System::Drawing::Point(128, 22);
			this->cboStudent->Name = L"cboStudent";
			this->cboStudent->Size = System::Drawing::Size(440, 33);
			this->cboStudent->TabIndex = 4;
			this->cboStudent->SelectedIndexChanged += gcnew System::EventHandler(this, &frmRegistration::cboStudent_SelectedIndexChanged);
			// 
			// dgvOfferings
			// 
			this->dgvOfferings->AllowUserToAddRows = false;
			this->dgvOfferings->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvOfferings->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvOfferings->Location = System::Drawing::Point(32, 184);
			this->dgvOfferings->MultiSelect = false;
			this->dgvOfferings->Name = L"dgvOfferings";
			this->dgvOfferings->ReadOnly = true;
			this->dgvOfferings->RowHeadersWidth = 51;
			this->dgvOfferings->RowTemplate->Height = 24;
			this->dgvOfferings->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvOfferings->Size = System::Drawing::Size(918, 176);
			this->dgvOfferings->TabIndex = 5;
			// 
			// btnRegister
			// 
			this->btnRegister->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnRegister->Location = System::Drawing::Point(690, 370);
			this->btnRegister->Name = L"btnRegister";
			this->btnRegister->Size = System::Drawing::Size(260, 40);
			this->btnRegister->TabIndex = 6;
			this->btnRegister->Text = L"Register Selected Course";
			this->btnRegister->UseVisualStyleBackColor = true;
			this->btnRegister->Click += gcnew System::EventHandler(this, &frmRegistration::btnRegister_Click);
			// 
			// lblMine
			// 
			this->lblMine->AutoSize = true;
			this->lblMine->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblMine->Location = System::Drawing::Point(32, 420);
			this->lblMine->Name = L"lblMine";
			this->lblMine->Size = System::Drawing::Size(299, 25);
			this->lblMine->TabIndex = 7;
			this->lblMine->Text = L"Registered courses this semester";
			// 
			// dgvMyCourses
			// 
			this->dgvMyCourses->AllowUserToAddRows = false;
			this->dgvMyCourses->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvMyCourses->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvMyCourses->Location = System::Drawing::Point(32, 454);
			this->dgvMyCourses->MultiSelect = false;
			this->dgvMyCourses->Name = L"dgvMyCourses";
			this->dgvMyCourses->ReadOnly = true;
			this->dgvMyCourses->RowHeadersWidth = 51;
			this->dgvMyCourses->RowTemplate->Height = 24;
			this->dgvMyCourses->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvMyCourses->Size = System::Drawing::Size(918, 156);
			this->dgvMyCourses->TabIndex = 8;
			// 
			// btnDrop
			// 
			this->btnDrop->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnDrop->Location = System::Drawing::Point(550, 620);
			this->btnDrop->Name = L"btnDrop";
			this->btnDrop->Size = System::Drawing::Size(260, 40);
			this->btnDrop->TabIndex = 9;
			this->btnDrop->Text = L"Drop Selected Course";
			this->btnDrop->UseVisualStyleBackColor = true;
			this->btnDrop->Click += gcnew System::EventHandler(this, &frmRegistration::btnDrop_Click);
			// 
			// btnClose
			// 
			this->btnClose->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClose->Location = System::Drawing::Point(830, 620);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(120, 40);
			this->btnClose->TabIndex = 10;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmRegistration::btnClose_Click);
			// 
			// frmRegistration
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(982, 684);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnDrop);
			this->Controls->Add(this->dgvMyCourses);
			this->Controls->Add(this->lblMine);
			this->Controls->Add(this->btnRegister);
			this->Controls->Add(this->dgvOfferings);
			this->Controls->Add(this->cboStudent);
			this->Controls->Add(this->lblAvailable);
			this->Controls->Add(this->lblClearance);
			this->Controls->Add(this->lblSemester);
			this->Controls->Add(this->lblStudent);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->Name = L"frmRegistration";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Student Course Registration";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvOfferings))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvMyCourses))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void cboStudent_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		if (loading) return;
		try { LoadForStudent(); }
		catch (Exception^ ex) { ShowError(ex); }
	}
	private: System::Void btnRegister_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ studentId = SelectedStudentId();
		if (studentId->Length == 0) { Warn("Choose a student."); return; }
		if (dgvOfferings->CurrentRow == nullptr) { Warn("Click a course in the available courses table first."); return; }
		int offeringId = Convert::ToInt32(dgvOfferings->CurrentRow->Cells["OfferingID"]->Value);
		String^ courseCode = dgvOfferings->CurrentRow->Cells["Course"]->Value->ToString();

		try {
			// CHECK 1: financial clearance (Fee class). Not cleared = blocked, but can still view records.
			double balance = 0;
			if (!IsFinanciallyCleared(studentId, balance)) {
				Warn("Registration blocked: outstanding fees of GHS " + Money(balance) +
					".\nThe student can still view fees, standing and transcript.");
				return;
			}

			// CHECK 2: registration dates (Semester class)
			if (!IsRegistrationWindowOpen()) {
				Warn("Registration is closed. The window is " + regOpen + " to " + regClose + ".");
				return;
			}

			// CHECK 3: not already enrolled, and not already passed
			MySqlCommand^ existingCmd = gcnew MySqlCommand(
				"SELECT registrationId, status FROM registration WHERE studentId = @s AND offeringId = @o");
			existingCmd->Parameters->AddWithValue("@s", studentId);
			existingCmd->Parameters->AddWithValue("@o", offeringId);
			DataTable^ existing = Db::GetTable(existingCmd);
			if (existing->Rows->Count > 0) {
				System::Collections::IEnumerator^ enumerator = existing->Rows->GetEnumerator();
				if (enumerator->MoveNext()) {
					DataRow^ firstRow = safe_cast<DataRow^>(enumerator->Current);
					if (firstRow["status"]->ToString()->Equals("ENROLLED")) {
						Warn("Already registered for " + courseCode + ".");
						return;
					}
				}
			}
			std::vector<std::string> passed = GetPassedCourseCodes(studentId);
			for (const std::string& code : passed) {
				if (code == ToStd(courseCode)) { Warn(courseCode + " has already been passed."); return; }
			}

			// CHECK 4: available seats
			if (SeatsLeft(offeringId) <= 0) {
				Warn(courseCode + " is full. No seats left.");
				return;
			}

			// CHECK 5: prerequisites (Course class)
			String^ missing = "";
			if (!PrerequisitesMet(courseCode, passed, missing)) {
				Warn("Prerequisites not met for " + courseCode + ". Still needed: " + missing);
				return;
			}

			// All checks passed: save
			MySqlCommand^ cmd;
			if (existing->Rows->Count > 0) {
				// the student dropped this course earlier and is registering again
				cmd = gcnew MySqlCommand(
					"UPDATE registration SET status = 'ENROLLED', registrationDate = CURDATE() WHERE registrationId = @r");
				System::Collections::IEnumerator^ enumerator = existing->Rows->GetEnumerator();
				if (enumerator->MoveNext()) {
					DataRow^ firstRow = safe_cast<DataRow^>(enumerator->Current);
					cmd->Parameters->AddWithValue("@r", firstRow["registrationId"]);
				}
			}
			else {
				cmd = gcnew MySqlCommand(
					"INSERT INTO registration (studentId, offeringId, registrationDate, status) "
					"VALUES (@s, @o, CURDATE(), 'ENROLLED')");
				cmd->Parameters->AddWithValue("@s", studentId);
				cmd->Parameters->AddWithValue("@o", offeringId);
			}
			Db::Execute(cmd);
			MessageBox::Show("Registered for " + courseCode + ".");
			LoadForStudent();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}
	private: System::Void btnDrop_Click(System::Object^ sender, System::EventArgs^ e) {
		if (dgvMyCourses->CurrentRow == nullptr) { Warn("Click a course in the registered courses table first."); return; }
		int registrationId = Convert::ToInt32(dgvMyCourses->CurrentRow->Cells["RegistrationID"]->Value);
		String^ courseCode = dgvMyCourses->CurrentRow->Cells["Course"]->Value->ToString();
		String^ status = dgvMyCourses->CurrentRow->Cells["Status"]->Value->ToString();

		if (!status->Equals("ENROLLED")) { Warn(courseCode + " is not currently enrolled."); return; }
		if (!IsRegistrationWindowOpen()) { Warn("The drop/add period is closed."); return; }
		try {
			MySqlCommand^ gradeCmd = gcnew MySqlCommand("SELECT COUNT(*) FROM grade WHERE registrationId = @r");
			gradeCmd->Parameters->AddWithValue("@r", registrationId);
			if (Convert::ToInt32(Db::Scalar(gradeCmd)) > 0) { Warn("A graded course cannot be dropped."); return; }

			if (MessageBox::Show("Drop " + courseCode + "?", "Confirm", MessageBoxButtons::YesNo, MessageBoxIcon::Question)
				!= System::Windows::Forms::DialogResult::Yes) return;

			// Status change instead of DELETE keeps the history (data integrity).
			MySqlCommand^ cmd = gcnew MySqlCommand("UPDATE registration SET status = 'DROPPED' WHERE registrationId = @r");
			cmd->Parameters->AddWithValue("@r", registrationId);
			Db::Execute(cmd);
			MessageBox::Show(courseCode + " dropped.");
			LoadForStudent();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}
	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
