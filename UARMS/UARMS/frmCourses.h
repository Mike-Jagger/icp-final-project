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
	/// Courses (admin only, opened from System Setup)
	/// </summary>
	public ref class frmCourses : public System::Windows::Forms::Form
	{
	public:
		frmCourses(User^ user)
		{
			InitializeComponent();
			Theme::ApplyDialog(this, "Course catalogue, prerequisites, and retiring courses safely");
			currentUser = user;
			selectedCode = "";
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
		~frmCourses()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblCode;
	private: System::Windows::Forms::TextBox^ txtCode;
	private: System::Windows::Forms::Label^ lblTitle;
	private: System::Windows::Forms::TextBox^ txtTitle;
	private: System::Windows::Forms::Label^ lblCredits;
	private: System::Windows::Forms::TextBox^ txtCredits;
	private: System::Windows::Forms::Label^ lblLevel;
	private: System::Windows::Forms::ComboBox^ cboLevel;
	private: System::Windows::Forms::Label^ lblDepartment;
	private: System::Windows::Forms::ComboBox^ cboDepartment;
	private: System::Windows::Forms::Label^ lblDescription;
	private: System::Windows::Forms::TextBox^ txtDescription;
	private: System::Windows::Forms::CheckBox^ chkActive;
	private: System::Windows::Forms::GroupBox^ grpPrereq;
	private: System::Windows::Forms::DataGridView^ dgvPrereqs;
	private: System::Windows::Forms::ComboBox^ cboPrereq;
	private: System::Windows::Forms::Button^ btnAddPrereq;
	private: System::Windows::Forms::Button^ btnDeletePrereq;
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
			this->lblCode = (gcnew System::Windows::Forms::Label());
			this->txtCode = (gcnew System::Windows::Forms::TextBox());
			this->lblTitle = (gcnew System::Windows::Forms::Label());
			this->txtTitle = (gcnew System::Windows::Forms::TextBox());
			this->lblCredits = (gcnew System::Windows::Forms::Label());
			this->txtCredits = (gcnew System::Windows::Forms::TextBox());
			this->lblLevel = (gcnew System::Windows::Forms::Label());
			this->cboLevel = (gcnew System::Windows::Forms::ComboBox());
			this->lblDepartment = (gcnew System::Windows::Forms::Label());
			this->cboDepartment = (gcnew System::Windows::Forms::ComboBox());
			this->lblDescription = (gcnew System::Windows::Forms::Label());
			this->txtDescription = (gcnew System::Windows::Forms::TextBox());
			this->chkActive = (gcnew System::Windows::Forms::CheckBox());
			this->grpPrereq = (gcnew System::Windows::Forms::GroupBox());
			this->dgvPrereqs = (gcnew System::Windows::Forms::DataGridView());
			this->cboPrereq = (gcnew System::Windows::Forms::ComboBox());
			this->btnAddPrereq = (gcnew System::Windows::Forms::Button());
			this->btnDeletePrereq = (gcnew System::Windows::Forms::Button());
			this->btnAdd = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->lblSearch = (gcnew System::Windows::Forms::Label());
			this->txtSearch = (gcnew System::Windows::Forms::TextBox());
			this->dgvList = (gcnew System::Windows::Forms::DataGridView());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->grpPrereq->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvPrereqs))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvList))->BeginInit();
			this->SuspendLayout();
			// 
			// lblCode
			// 
			this->lblCode->AutoSize = true;
			this->lblCode->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblCode->Location = System::Drawing::Point(32, 24);
			this->lblCode->Name = L"lblCode";
			this->lblCode->Size = System::Drawing::Size(108, 25);
			this->lblCode->TabIndex = 0;
			this->lblCode->Text = L"Course code:";
			// 
			// txtCode
			// 
			this->txtCode->MaxLength = 15;
			this->txtCode->CharacterCasing = System::Windows::Forms::CharacterCasing::Upper;
			this->txtCode->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtCode->Location = System::Drawing::Point(190, 20);
			this->txtCode->Name = L"txtCode";
			this->txtCode->Size = System::Drawing::Size(160, 32);
			this->txtCode->TabIndex = 1;
			// 
			// lblTitle
			// 
			this->lblTitle->AutoSize = true;
			this->lblTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblTitle->Location = System::Drawing::Point(32, 68);
			this->lblTitle->Name = L"lblTitle";
			this->lblTitle->Size = System::Drawing::Size(54, 25);
			this->lblTitle->TabIndex = 2;
			this->lblTitle->Text = L"Title:";
			// 
			// txtTitle
			// 
			this->txtTitle->MaxLength = 300;
			this->txtTitle->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtTitle->Location = System::Drawing::Point(190, 64);
			this->txtTitle->Name = L"txtTitle";
			this->txtTitle->Size = System::Drawing::Size(300, 32);
			this->txtTitle->TabIndex = 3;
			// 
			// lblCredits
			// 
			this->lblCredits->AutoSize = true;
			this->lblCredits->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblCredits->Location = System::Drawing::Point(32, 112);
			this->lblCredits->Name = L"lblCredits";
			this->lblCredits->Size = System::Drawing::Size(117, 25);
			this->lblCredits->TabIndex = 4;
			this->lblCredits->Text = L"Credit hours:";
			// 
			// txtCredits
			// 
			this->txtCredits->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtCredits->Location = System::Drawing::Point(190, 108);
			this->txtCredits->Name = L"txtCredits";
			this->txtCredits->Size = System::Drawing::Size(120, 32);
			this->txtCredits->TabIndex = 5;
			// 
			// lblLevel
			// 
			this->lblLevel->AutoSize = true;
			this->lblLevel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblLevel->Location = System::Drawing::Point(32, 156);
			this->lblLevel->Name = L"lblLevel";
			this->lblLevel->Size = System::Drawing::Size(54, 25);
			this->lblLevel->TabIndex = 6;
			this->lblLevel->Text = L"Level:";
			// 
			// cboLevel
			// 
			this->cboLevel->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboLevel->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboLevel->FormattingEnabled = true;
			this->cboLevel->Location = System::Drawing::Point(190, 152);
			this->cboLevel->Name = L"cboLevel";
			this->cboLevel->Size = System::Drawing::Size(160, 33);
			this->cboLevel->TabIndex = 7;
			// 
			// lblDepartment
			// 
			this->lblDepartment->AutoSize = true;
			this->lblDepartment->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblDepartment->Location = System::Drawing::Point(32, 200);
			this->lblDepartment->Name = L"lblDepartment";
			this->lblDepartment->Size = System::Drawing::Size(99, 25);
			this->lblDepartment->TabIndex = 8;
			this->lblDepartment->Text = L"Department:";
			// 
			// cboDepartment
			// 
			this->cboDepartment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboDepartment->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboDepartment->FormattingEnabled = true;
			this->cboDepartment->Location = System::Drawing::Point(190, 196);
			this->cboDepartment->Name = L"cboDepartment";
			this->cboDepartment->Size = System::Drawing::Size(300, 33);
			this->cboDepartment->TabIndex = 9;
			// 
			// lblDescription
			// 
			this->lblDescription->AutoSize = true;
			this->lblDescription->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblDescription->Location = System::Drawing::Point(32, 244);
			this->lblDescription->Name = L"lblDescription";
			this->lblDescription->Size = System::Drawing::Size(108, 25);
			this->lblDescription->TabIndex = 10;
			this->lblDescription->Text = L"Description:";
			// 
			// txtDescription
			// 
			this->txtDescription->Multiline = true;
			this->txtDescription->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtDescription->Location = System::Drawing::Point(190, 240);
			this->txtDescription->Name = L"txtDescription";
			this->txtDescription->Size = System::Drawing::Size(300, 62);
			this->txtDescription->TabIndex = 11;
			// 
			// chkActive
			// 
			this->chkActive->AutoSize = true;
			this->chkActive->Checked = true;
			this->chkActive->CheckState = System::Windows::Forms::CheckState::Checked;
			this->chkActive->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->chkActive->Location = System::Drawing::Point(190, 312);
			this->chkActive->Name = L"chkActive";
			this->chkActive->Size = System::Drawing::Size(360, 25);
			this->chkActive->TabIndex = 12;
			this->chkActive->Text = L"Active (can be offered for registration)";
			this->chkActive->UseVisualStyleBackColor = true;
			// 
			// grpPrereq
			// 
			this->grpPrereq->Controls->Add(this->dgvPrereqs);
			this->grpPrereq->Controls->Add(this->cboPrereq);
			this->grpPrereq->Controls->Add(this->btnAddPrereq);
			this->grpPrereq->Controls->Add(this->btnDeletePrereq);
			this->grpPrereq->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->grpPrereq->Location = System::Drawing::Point(530, 14);
			this->grpPrereq->Name = L"grpPrereq";
			this->grpPrereq->Size = System::Drawing::Size(430, 292);
			this->grpPrereq->TabIndex = 13;
			this->grpPrereq->TabStop = false;
			this->grpPrereq->Text = L"Prerequisites of the selected course";
			// 
			// dgvPrereqs
			// 
			this->dgvPrereqs->AllowUserToAddRows = false;
			this->dgvPrereqs->AllowUserToDeleteRows = false;
			this->dgvPrereqs->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvPrereqs->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvPrereqs->Location = System::Drawing::Point(16, 36);
			this->dgvPrereqs->MultiSelect = false;
			this->dgvPrereqs->Name = L"dgvPrereqs";
			this->dgvPrereqs->ReadOnly = true;
			this->dgvPrereqs->RowHeadersWidth = 51;
			this->dgvPrereqs->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvPrereqs->Size = System::Drawing::Size(398, 150);
			this->dgvPrereqs->TabIndex = 14;
			this->dgvPrereqs->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmCourses::dgvPrereqs_CellClick);
			// 
			// cboPrereq
			// 
			this->cboPrereq->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboPrereq->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboPrereq->FormattingEnabled = true;
			this->cboPrereq->Location = System::Drawing::Point(16, 200);
			this->cboPrereq->Name = L"cboPrereq";
			this->cboPrereq->Size = System::Drawing::Size(262, 33);
			this->cboPrereq->TabIndex = 15;
			// 
			// btnAddPrereq
			// 
			this->btnAddPrereq->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnAddPrereq->Location = System::Drawing::Point(288, 197);
			this->btnAddPrereq->Name = L"btnAddPrereq";
			this->btnAddPrereq->Size = System::Drawing::Size(126, 40);
			this->btnAddPrereq->TabIndex = 16;
			this->btnAddPrereq->Text = L"Add";
			this->btnAddPrereq->UseVisualStyleBackColor = true;
			this->btnAddPrereq->Click += gcnew System::EventHandler(this, &frmCourses::btnAddPrereq_Click);
			// 
			// btnDeletePrereq
			// 
			this->btnDeletePrereq->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnDeletePrereq->Location = System::Drawing::Point(16, 242);
			this->btnDeletePrereq->Name = L"btnDeletePrereq";
			this->btnDeletePrereq->Size = System::Drawing::Size(200, 40);
			this->btnDeletePrereq->TabIndex = 17;
			this->btnDeletePrereq->Text = L"Remove Selected";
			this->btnDeletePrereq->UseVisualStyleBackColor = true;
			this->btnDeletePrereq->Click += gcnew System::EventHandler(this, &frmCourses::btnDeletePrereq_Click);
			// 
			// btnAdd
			// 
			this->btnAdd->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnAdd->Location = System::Drawing::Point(32, 356);
			this->btnAdd->Name = L"btnAdd";
			this->btnAdd->Size = System::Drawing::Size(120, 40);
			this->btnAdd->TabIndex = 18;
			this->btnAdd->Text = L"Add";
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &frmCourses::btnAdd_Click);
			// 
			// btnUpdate
			// 
			this->btnUpdate->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnUpdate->Location = System::Drawing::Point(164, 356);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(120, 40);
			this->btnUpdate->TabIndex = 19;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmCourses::btnUpdate_Click);
			// 
			// btnDelete
			// 
			this->btnDelete->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnDelete->Location = System::Drawing::Point(296, 356);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(120, 40);
			this->btnDelete->TabIndex = 20;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmCourses::btnDelete_Click);
			// 
			// btnClear
			// 
			this->btnClear->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClear->Location = System::Drawing::Point(428, 356);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(120, 40);
			this->btnClear->TabIndex = 21;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmCourses::btnClear_Click);
			// 
			// lblSearch
			// 
			this->lblSearch->AutoSize = true;
			this->lblSearch->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSearch->Location = System::Drawing::Point(600, 364);
			this->lblSearch->Name = L"lblSearch";
			this->lblSearch->Size = System::Drawing::Size(63, 25);
			this->lblSearch->TabIndex = 22;
			this->lblSearch->Text = L"Search:";
			// 
			// txtSearch
			// 
			this->txtSearch->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtSearch->Location = System::Drawing::Point(680, 360);
			this->txtSearch->Name = L"txtSearch";
			this->txtSearch->Size = System::Drawing::Size(280, 32);
			this->txtSearch->TabIndex = 23;
			this->txtSearch->TextChanged += gcnew System::EventHandler(this, &frmCourses::txtSearch_TextChanged);
			// 
			// dgvList
			// 
			this->dgvList->AllowUserToAddRows = false;
			this->dgvList->AllowUserToDeleteRows = false;
			this->dgvList->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvList->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvList->Location = System::Drawing::Point(32, 412);
			this->dgvList->MultiSelect = false;
			this->dgvList->Name = L"dgvList";
			this->dgvList->ReadOnly = true;
			this->dgvList->RowHeadersWidth = 51;
			this->dgvList->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvList->Size = System::Drawing::Size(928, 240);
			this->dgvList->TabIndex = 24;
			this->dgvList->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmCourses::dgvList_CellClick);
			// 
			// btnClose
			// 
			this->btnClose->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClose->Location = System::Drawing::Point(840, 668);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(120, 40);
			this->btnClose->TabIndex = 25;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmCourses::btnClose_Click);
			// 
			// frmCourses
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(992, 724);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->dgvList);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnAdd);
			this->Controls->Add(this->grpPrereq);
			this->Controls->Add(this->chkActive);
			this->Controls->Add(this->txtDescription);
			this->Controls->Add(this->lblDescription);
			this->Controls->Add(this->cboDepartment);
			this->Controls->Add(this->lblDepartment);
			this->Controls->Add(this->cboLevel);
			this->Controls->Add(this->lblLevel);
			this->Controls->Add(this->txtCredits);
			this->Controls->Add(this->lblCredits);
			this->Controls->Add(this->txtTitle);
			this->Controls->Add(this->lblTitle);
			this->Controls->Add(this->txtCode);
			this->Controls->Add(this->lblCode);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmCourses";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Courses";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvPrereqs))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvList))->EndInit();
			this->grpPrereq->ResumeLayout(false);
			this->grpPrereq->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	private:
		User^ currentUser;
		DataTable^ table;
		String^ selectedCode;   // "" when no row is selected

		void SetupForm() {
			FillFixedCombo(cboLevel, gcnew array<String^> { "100", "200", "300", "400", "500", "600", "700" });
			BindCombo(cboDepartment, DepartmentList(false), "label", "id");
			LoadGrid();
		}

		void LoadGrid() {
			table = Db::GetTable(
				"SELECT c.courseCode AS Code, c.title AS Title, c.creditHours AS Credits, c.level AS Level, "
				"c.departmentId AS Department, IF(c.isActive = 1, 'Yes', 'No') AS Active, c.isActive AS ActiveValue, "
				"IFNULL(c.description, '') AS Description, "
				"(SELECT COUNT(*) FROM course_offering o WHERE o.courseCode = c.courseCode) AS Offerings "
				"FROM course c ORDER BY c.courseCode");
			dgvList->DataSource = table;
			HideColumns(dgvList, gcnew array<String^> { "ActiveValue", "Description" });
			ApplySearch(table, txtSearch->Text, gcnew array<String^> { "Code", "Title", "Department" });
			ClearFields();
		}

		void ClearFields() {
			selectedCode = "";
			txtCode->Clear();
			txtTitle->Clear();
			txtCredits->Text = "3";
			cboLevel->SelectedIndex = 0;
			txtDescription->Clear();
			chkActive->Checked = true;
			txtCode->ReadOnly = false;
			dgvList->ClearSelection();
			LoadPrereqs();
		}

		// Loads the selected course's prerequisites and available choices.
		void LoadPrereqs() {
			grpPrereq->Enabled = selectedCode->Length > 0;
			if (selectedCode->Length == 0) {
				dgvPrereqs->DataSource = nullptr;
				cboPrereq->DataSource = nullptr;
				return;
			}
			MySqlCommand^ listCmd = gcnew MySqlCommand(
				"SELECT cp.prerequisiteCourseCode AS Code, c.title AS Title FROM course_prerequisite cp "
				"JOIN course c ON c.courseCode = cp.prerequisiteCourseCode WHERE cp.courseCode = @c ORDER BY Code");
			listCmd->Parameters->AddWithValue("@c", selectedCode);
			dgvPrereqs->DataSource = Db::GetTable(listCmd);

			MySqlCommand^ choiceCmd = gcnew MySqlCommand(
				"SELECT courseCode AS id, CONCAT(courseCode, ' - ', title) AS label FROM course "
				"WHERE courseCode <> @c ORDER BY courseCode");
			choiceCmd->Parameters->AddWithValue("@c", selectedCode);
			BindCombo(cboPrereq, Db::GetTable(choiceCmd), "label", "id");
		}

		bool CheckInput(int% credits) {
			if (txtCode->Text->Trim()->Length == 0 || txtTitle->Text->Trim()->Length == 0) {
				SetupWarn("Enter the course code and title.");
				return false;
			}
			if (txtCode->Text->Trim()->Contains(" ")) { SetupWarn("The course code cannot contain spaces, e.g. CS313."); return false; }
			if (!Int32::TryParse(txtCredits->Text->Trim(), credits) || credits < 1 || credits > 6) {
				SetupWarn("Credit hours must be a whole number from 1 to 6.");
				return false;
			}
			if (cboDepartment->SelectedValue == nullptr) { SetupWarn("Choose a department."); return false; }
			return true;
		}

		MySqlCommand^ WithParams(String^ sql, int credits) {
			MySqlCommand^ cmd = gcnew MySqlCommand(sql);
			cmd->Parameters->AddWithValue("@code", txtCode->Text->Trim()->ToUpper());
			cmd->Parameters->AddWithValue("@title", txtTitle->Text->Trim());
			cmd->Parameters->AddWithValue("@desc", txtDescription->Text->Trim());
			cmd->Parameters->AddWithValue("@credits", credits);
			cmd->Parameters->AddWithValue("@level", Convert::ToInt32(cboLevel->Text));
			cmd->Parameters->AddWithValue("@dept", cboDepartment->SelectedValue);
			cmd->Parameters->AddWithValue("@active", chkActive->Checked);
			return cmd;
		}

	private: System::Void btnAdd_Click(System::Object^ sender, System::EventArgs^ e) {
		int credits = 0;
		if (!CheckInput(credits)) return;
		try {
			Db::Execute(WithParams(
				"INSERT INTO course (courseCode, title, description, creditHours, level, departmentId, isActive) "
				"VALUES (@code, @title, @desc, @credits, @level, @dept, @active)", credits));
			SetupInfo("Course added. Click it in the table to add its prerequisites.");
			LoadGrid();
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedCode->Length == 0) { SetupWarn("Click a course in the table first."); return; }
		int credits = 0;
		if (!CheckInput(credits)) return;
		try {
			Db::Execute(WithParams(
				"UPDATE course SET title = @title, description = @desc, creditHours = @credits, level = @level, "
				"departmentId = @dept, isActive = @active WHERE courseCode = @code", credits));
			SetupInfo("Course updated.");
			LoadGrid();
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}

		   // Offered courses cannot be deleted because of the foreign key constraint.
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedCode->Length == 0) { SetupWarn("Click a course in the table first."); return; }
		String^ code = selectedCode;
		if (!SetupConfirm("Delete course " + code + "?")) return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM course WHERE courseCode = @code");
			cmd->Parameters->AddWithValue("@code", code);
			Db::Execute(cmd);
			SetupInfo("Course " + code + " deleted.");
			LoadGrid();
		}
		catch (MySqlException^ ex) {
			if (ex->Number != 1451) { ShowDbError(ex, ""); return; }
			try {
				MySqlCommand^ countCmd = gcnew MySqlCommand(
					"SELECT COUNT(*) FROM registration r JOIN course_offering o ON o.offeringId = r.offeringId "
					"WHERE o.courseCode = @code");
				countCmd->Parameters->AddWithValue("@code", code);
				int registrations = Convert::ToInt32(Db::Scalar(countCmd));
				if (registrations > 0) {
					SetupWarn(String::Format(
						"{0} cannot be deleted: {1} student registration(s) exist for this course.\n\n"
						"Deleting it would remove courses from students' records and transcripts.\n"
						"To retire the course, untick \"Active\" and click Update instead.", code, registrations));
				}
				else {
					SetupWarn(code + " cannot be deleted because it is offered in a semester or is a prerequisite "
						"of another course. Remove those links first, or untick \"Active\" and click Update.");
				}
			}
			catch (Exception^ ex2) { ShowDbError(ex2, ""); }
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}

	private: System::Void btnAddPrereq_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedCode->Length == 0 || cboPrereq->SelectedValue == nullptr) {
			SetupWarn("Click a course in the table, then choose its prerequisite.");
			return;
		}
		String^ prereq = cboPrereq->SelectedValue->ToString();
		try {
			// Stop if the prerequisites would create a cycle.
			MySqlCommand^ loopCmd = gcnew MySqlCommand(
				"SELECT COUNT(*) FROM course_prerequisite WHERE courseCode = @p AND prerequisiteCourseCode = @c");
			loopCmd->Parameters->AddWithValue("@p", prereq);
			loopCmd->Parameters->AddWithValue("@c", selectedCode);
			if (Convert::ToInt32(Db::Scalar(loopCmd)) > 0) {
				SetupWarn(prereq + " already requires " + selectedCode + ", so this would create a loop.");
				return;
			}
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"INSERT INTO course_prerequisite (courseCode, prerequisiteCourseCode) VALUES (@c, @p)");
			cmd->Parameters->AddWithValue("@c", selectedCode);
			cmd->Parameters->AddWithValue("@p", prereq);
			Db::Execute(cmd);
			LoadPrereqs();
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}
	private: System::Void btnDeletePrereq_Click(System::Object^ sender, System::EventArgs^ e) {
		if (dgvPrereqs->CurrentRow == nullptr) { SetupWarn("Click a prerequisite in the small table first."); return; }
		String^ prereq = CellText(dgvPrereqs->CurrentRow, "Code");
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"DELETE FROM course_prerequisite WHERE courseCode = @c AND prerequisiteCourseCode = @p");
			cmd->Parameters->AddWithValue("@c", selectedCode);
			cmd->Parameters->AddWithValue("@p", prereq);
			Db::Execute(cmd);
			LoadPrereqs();
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}
	private: System::Void dgvPrereqs_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		// Used to remove the selected prerequisite.
	}
	private: System::Void dgvList_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) return;
		DataGridViewRow^ row = dgvList->Rows[e->RowIndex];
		selectedCode = CellText(row, "Code");
		txtCode->Text = selectedCode;
		txtCode->ReadOnly = true;   // the code is the key; delete and re-add to change it
		txtTitle->Text = CellText(row, "Title");
		txtCredits->Text = CellText(row, "Credits");
		cboLevel->SelectedIndex = cboLevel->FindStringExact(CellText(row, "Level"));
		SelectValue(cboDepartment, row->Cells["Department"]->Value);
		txtDescription->Text = CellText(row, "Description");
		chkActive->Checked = Convert::ToBoolean(row->Cells["ActiveValue"]->Value);
		try { LoadPrereqs(); }
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}
	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	private: System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
		ClearFields();
	}
	private: System::Void txtSearch_TextChanged(System::Object^ sender, System::EventArgs^ e) {
		ApplySearch(table, txtSearch->Text, gcnew array<String^> { "Code", "Title", "Department" });
	}
	};
}
