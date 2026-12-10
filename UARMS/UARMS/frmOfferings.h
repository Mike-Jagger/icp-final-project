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
	/// Course Offerings (admin only, opened from System Setup)
	/// </summary>
	public ref class frmOfferings : public System::Windows::Forms::Form
	{
	public:
		frmOfferings(User^ user)
		{
			InitializeComponent();
			Theme::ApplyDialog(this, "Which courses run in each semester, who teaches them and how many seats");
			currentUser = user;
			selectedId = 0;
			selectedEnrolled = 0;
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
		~frmOfferings()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblSemester;
	private: System::Windows::Forms::ComboBox^ cboSemester;
	private: System::Windows::Forms::Label^ lblCourse;
	private: System::Windows::Forms::ComboBox^ cboCourse;
	private: System::Windows::Forms::Label^ lblLecturer;
	private: System::Windows::Forms::ComboBox^ cboLecturer;
	private: System::Windows::Forms::Label^ lblCapacity;
	private: System::Windows::Forms::TextBox^ txtCapacity;
	private: System::Windows::Forms::Button^ btnAdd;
	private: System::Windows::Forms::Button^ btnUpdate;
	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnClear;
	private: System::Windows::Forms::Label^ lblSearch;
	private: System::Windows::Forms::TextBox^ txtSearch;
	private: System::Windows::Forms::DataGridView^ dgvList;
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
			this->lblSemester = (gcnew System::Windows::Forms::Label());
			this->cboSemester = (gcnew System::Windows::Forms::ComboBox());
			this->lblCourse = (gcnew System::Windows::Forms::Label());
			this->cboCourse = (gcnew System::Windows::Forms::ComboBox());
			this->lblLecturer = (gcnew System::Windows::Forms::Label());
			this->cboLecturer = (gcnew System::Windows::Forms::ComboBox());
			this->lblCapacity = (gcnew System::Windows::Forms::Label());
			this->txtCapacity = (gcnew System::Windows::Forms::TextBox());
			this->btnAdd = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->lblSearch = (gcnew System::Windows::Forms::Label());
			this->txtSearch = (gcnew System::Windows::Forms::TextBox());
			this->dgvList = (gcnew System::Windows::Forms::DataGridView());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvList))->BeginInit();
			this->SuspendLayout();
			// 
			// lblSemester
			// 
			this->lblSemester->AutoSize = true;
			this->lblSemester->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSemester->Location = System::Drawing::Point(32, 24);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->Size = System::Drawing::Size(81, 25);
			this->lblSemester->TabIndex = 0;
			this->lblSemester->Text = L"Semester:";
			// 
			// cboSemester
			// 
			this->cboSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboSemester->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboSemester->FormattingEnabled = true;
			this->cboSemester->Location = System::Drawing::Point(190, 20);
			this->cboSemester->Name = L"cboSemester";
			this->cboSemester->Size = System::Drawing::Size(300, 33);
			this->cboSemester->TabIndex = 1;
			// 
			// lblCourse
			// 
			this->lblCourse->AutoSize = true;
			this->lblCourse->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblCourse->Location = System::Drawing::Point(32, 68);
			this->lblCourse->Name = L"lblCourse";
			this->lblCourse->Size = System::Drawing::Size(63, 25);
			this->lblCourse->TabIndex = 2;
			this->lblCourse->Text = L"Course:";
			// 
			// cboCourse
			// 
			this->cboCourse->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboCourse->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboCourse->FormattingEnabled = true;
			this->cboCourse->Location = System::Drawing::Point(190, 64);
			this->cboCourse->Name = L"cboCourse";
			this->cboCourse->Size = System::Drawing::Size(300, 33);
			this->cboCourse->TabIndex = 3;
			// 
			// lblLecturer
			// 
			this->lblLecturer->AutoSize = true;
			this->lblLecturer->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblLecturer->Location = System::Drawing::Point(530, 24);
			this->lblLecturer->Name = L"lblLecturer";
			this->lblLecturer->Size = System::Drawing::Size(81, 25);
			this->lblLecturer->TabIndex = 4;
			this->lblLecturer->Text = L"Lecturer:";
			// 
			// cboLecturer
			// 
			this->cboLecturer->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboLecturer->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboLecturer->FormattingEnabled = true;
			this->cboLecturer->Location = System::Drawing::Point(700, 20);
			this->cboLecturer->Name = L"cboLecturer";
			this->cboLecturer->Size = System::Drawing::Size(260, 33);
			this->cboLecturer->TabIndex = 5;
			// 
			// lblCapacity
			// 
			this->lblCapacity->AutoSize = true;
			this->lblCapacity->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblCapacity->Location = System::Drawing::Point(530, 68);
			this->lblCapacity->Name = L"lblCapacity";
			this->lblCapacity->Size = System::Drawing::Size(81, 25);
			this->lblCapacity->TabIndex = 6;
			this->lblCapacity->Text = L"Capacity:";
			// 
			// txtCapacity
			// 
			this->txtCapacity->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtCapacity->Location = System::Drawing::Point(700, 64);
			this->txtCapacity->Name = L"txtCapacity";
			this->txtCapacity->Size = System::Drawing::Size(120, 32);
			this->txtCapacity->TabIndex = 7;
			// 
			// btnAdd
			// 
			this->btnAdd->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnAdd->Location = System::Drawing::Point(32, 118);
			this->btnAdd->Name = L"btnAdd";
			this->btnAdd->Size = System::Drawing::Size(120, 40);
			this->btnAdd->TabIndex = 8;
			this->btnAdd->Text = L"Add";
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &frmOfferings::btnAdd_Click);
			// 
			// btnUpdate
			// 
			this->btnUpdate->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnUpdate->Location = System::Drawing::Point(164, 118);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(120, 40);
			this->btnUpdate->TabIndex = 9;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmOfferings::btnUpdate_Click);
			// 
			// btnDelete
			// 
			this->btnDelete->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnDelete->Location = System::Drawing::Point(296, 118);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(120, 40);
			this->btnDelete->TabIndex = 10;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmOfferings::btnDelete_Click);
			// 
			// btnClear
			// 
			this->btnClear->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClear->Location = System::Drawing::Point(428, 118);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(120, 40);
			this->btnClear->TabIndex = 11;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmOfferings::btnClear_Click);
			// 
			// lblSearch
			// 
			this->lblSearch->AutoSize = true;
			this->lblSearch->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSearch->Location = System::Drawing::Point(600, 126);
			this->lblSearch->Name = L"lblSearch";
			this->lblSearch->Size = System::Drawing::Size(63, 25);
			this->lblSearch->TabIndex = 12;
			this->lblSearch->Text = L"Search:";
			// 
			// txtSearch
			// 
			this->txtSearch->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtSearch->Location = System::Drawing::Point(680, 122);
			this->txtSearch->Name = L"txtSearch";
			this->txtSearch->Size = System::Drawing::Size(280, 32);
			this->txtSearch->TabIndex = 13;
			this->txtSearch->TextChanged += gcnew System::EventHandler(this, &frmOfferings::txtSearch_TextChanged);
			// 
			// dgvList
			// 
			this->dgvList->AllowUserToAddRows = false;
			this->dgvList->AllowUserToDeleteRows = false;
			this->dgvList->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvList->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvList->Location = System::Drawing::Point(32, 174);
			this->dgvList->MultiSelect = false;
			this->dgvList->Name = L"dgvList";
			this->dgvList->ReadOnly = true;
			this->dgvList->RowHeadersWidth = 51;
			this->dgvList->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvList->Size = System::Drawing::Size(928, 320);
			this->dgvList->TabIndex = 14;
			this->dgvList->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmOfferings::dgvList_CellClick);
			// 
			// btnClose
			// 
			this->btnClose->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClose->Location = System::Drawing::Point(840, 510);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(120, 40);
			this->btnClose->TabIndex = 15;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmOfferings::btnClose_Click);
			// 
			// frmOfferings
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(992, 566);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->dgvList);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnAdd);
			this->Controls->Add(this->txtCapacity);
			this->Controls->Add(this->lblCapacity);
			this->Controls->Add(this->cboLecturer);
			this->Controls->Add(this->lblLecturer);
			this->Controls->Add(this->cboCourse);
			this->Controls->Add(this->lblCourse);
			this->Controls->Add(this->cboSemester);
			this->Controls->Add(this->lblSemester);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmOfferings";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Course Offerings";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvList))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	private:
		User^ currentUser;
		DataTable^ table;
		int selectedId;        // 0 when no row is selected
		int selectedEnrolled;  // students currently enrolled in the selected offering

		void SetupForm() {
			BindCombo(cboSemester, SemesterList(), "label", "id");
			BindCombo(cboCourse, CourseList(false), "label", "id");
			BindCombo(cboLecturer, FacultyList(true), "label", "id");
			LoadGrid();
		}

		void LoadGrid() {
			table = Db::GetTable(
				"SELECT o.offeringId AS OfferingID, o.semesterId AS SemesterID, CONCAT(s.name, ' ', s.academicYear) AS Semester, "
				"o.courseCode AS Course, c.title AS Title, o.facultyId AS FacultyID, "
				"IFNULL(CONCAT(p.firstName, ' ', p.lastName), 'TBA') AS Lecturer, o.capacity AS Capacity, "
				"(SELECT COUNT(*) FROM registration r WHERE r.offeringId = o.offeringId AND r.status = 'ENROLLED') AS Enrolled "
				"FROM course_offering o JOIN semester s ON s.semesterId = o.semesterId "
				"JOIN course c ON c.courseCode = o.courseCode "
				"LEFT JOIN faculty f ON f.facultyId = o.facultyId LEFT JOIN person p ON p.personId = f.personId "
				"ORDER BY s.startDate DESC, o.courseCode");
			dgvList->DataSource = table;
			HideColumns(dgvList, gcnew array<String^> { "SemesterID", "FacultyID" });
			ApplySearch(table, txtSearch->Text, gcnew array<String^> { "Semester", "Course", "Title", "Lecturer" });
			ClearFields();
		}

		void ClearFields() {
			selectedId = 0;
			selectedEnrolled = 0;
			cboSemester->Enabled = true;
			cboCourse->Enabled = true;
			if (cboLecturer->Items->Count > 0) cboLecturer->SelectedIndex = 0;
			txtCapacity->Text = "40";
			dgvList->ClearSelection();
		}

		bool ReadCapacity(int% capacity) {
			if (!Int32::TryParse(txtCapacity->Text->Trim(), capacity) || capacity < 1 || capacity > 1000) {
				SetupWarn("Capacity must be a whole number from 1 to 1000.");
				return false;
			}
			return true;
		}

	private: System::Void btnAdd_Click(System::Object^ sender, System::EventArgs^ e) {
		int capacity = 0;
		if (cboSemester->SelectedValue == nullptr || cboCourse->SelectedValue == nullptr) {
			SetupWarn("Choose a semester and a course.");
			return;
		}
		if (!ReadCapacity(capacity)) return;
		try {
			MySqlCommand^ activeCmd = gcnew MySqlCommand("SELECT isActive FROM course WHERE courseCode = @c");
			activeCmd->Parameters->AddWithValue("@c", cboCourse->SelectedValue);
			if (!Convert::ToBoolean(Db::Scalar(activeCmd))) {
				SetupWarn("That course is inactive. Mark it Active in Courses before offering it.");
				return;
			}
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"INSERT INTO course_offering (courseCode, semesterId, facultyId, capacity) VALUES (@c, @s, @f, @cap)");
			cmd->Parameters->AddWithValue("@c", cboCourse->SelectedValue);
			cmd->Parameters->AddWithValue("@s", cboSemester->SelectedValue);
			cmd->Parameters->AddWithValue("@f", ValueOrNull(cboLecturer));
			cmd->Parameters->AddWithValue("@cap", capacity);
			Db::Execute(cmd);
			SetupInfo("Course offering added.");
			LoadGrid();
		}
		catch (MySqlException^ ex) {
			if (ex->Number == 1062) SetupWarn("That course is already offered in this semester.");
			else ShowDbError(ex, "");
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}

		   // After an offering is created, only the lecturer and capacity can be changed.
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedId == 0) { SetupWarn("Click an offering in the table first."); return; }
		int capacity = 0;
		if (!ReadCapacity(capacity)) return;
		if (capacity < selectedEnrolled) {
			SetupWarn(String::Format("{0} students are already enrolled, so capacity cannot be lower than {0}.", selectedEnrolled));
			return;
		}
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"UPDATE course_offering SET facultyId = @f, capacity = @cap WHERE offeringId = @id");
			cmd->Parameters->AddWithValue("@f", ValueOrNull(cboLecturer));
			cmd->Parameters->AddWithValue("@cap", capacity);
			cmd->Parameters->AddWithValue("@id", selectedId);
			Db::Execute(cmd);
			SetupInfo("Course offering updated.");
			LoadGrid();
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedId == 0) { SetupWarn("Click an offering in the table first."); return; }
		if (!SetupConfirm("Delete this course offering?")) return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM course_offering WHERE offeringId = @id");
			cmd->Parameters->AddWithValue("@id", selectedId);
			Db::Execute(cmd);
			SetupInfo("Course offering deleted.");
			LoadGrid();
		}
		catch (Exception^ ex) {
			ShowDbError(ex, "Students have registered for this offering (including dropped registrations), so it cannot be deleted.");
		}
	}
	private: System::Void dgvList_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) return;
		DataGridViewRow^ row = dgvList->Rows[e->RowIndex];
		selectedId = Convert::ToInt32(row->Cells["OfferingID"]->Value);
		selectedEnrolled = Convert::ToInt32(row->Cells["Enrolled"]->Value);
		SelectValue(cboSemester, row->Cells["SemesterID"]->Value);
		SelectValue(cboCourse, row->Cells["Course"]->Value);
		SelectValue(cboLecturer, row->Cells["FacultyID"]->Value);
		txtCapacity->Text = CellText(row, "Capacity");
		cboSemester->Enabled = false;   // fixed once created
		cboCourse->Enabled = false;
	}
	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	private: System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
		ClearFields();
	}
	private: System::Void txtSearch_TextChanged(System::Object^ sender, System::EventArgs^ e) {
		ApplySearch(table, txtSearch->Text, gcnew array<String^> { "Semester", "Course", "Title", "Lecturer" });
	}
	};
}
