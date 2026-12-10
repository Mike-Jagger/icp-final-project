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
	/// Students (admin only, opened from System Setup)
	/// </summary>
	public ref class frmStudents : public System::Windows::Forms::Form
	{
	public:
		frmStudents(User^ user)
		{
			InitializeComponent();
			Theme::ApplyDialog(this, "Capture and maintain student records and their logins");
			currentUser = user;
			selectedRoleId = "";
			selectedPersonId = "";
			selectedEmail = "";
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
		~frmStudents()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblRoleId;
	private: System::Windows::Forms::TextBox^ txtRoleId;
	private: System::Windows::Forms::Label^ lblFirstName;
	private: System::Windows::Forms::TextBox^ txtFirstName;
	private: System::Windows::Forms::Label^ lblLastName;
	private: System::Windows::Forms::TextBox^ txtLastName;
	private: System::Windows::Forms::Label^ lblEmail;
	private: System::Windows::Forms::TextBox^ txtEmail;
	private: System::Windows::Forms::Label^ lblPassword;
	private: System::Windows::Forms::TextBox^ txtPassword;
	private: System::Windows::Forms::Label^ lblPasswordHint;
	private: System::Windows::Forms::Label^ lblPhone;
	private: System::Windows::Forms::TextBox^ txtPhone;
	private: System::Windows::Forms::Label^ lblProgramme;
	private: System::Windows::Forms::ComboBox^ cboProgramme;
	private: System::Windows::Forms::Label^ lblAdmissionYear;
	private: System::Windows::Forms::TextBox^ txtAdmissionYear;
	private: System::Windows::Forms::Label^ lblStatus;
	private: System::Windows::Forms::ComboBox^ cboStatus;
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
			this->lblRoleId = (gcnew System::Windows::Forms::Label());
			this->txtRoleId = (gcnew System::Windows::Forms::TextBox());
			this->lblFirstName = (gcnew System::Windows::Forms::Label());
			this->txtFirstName = (gcnew System::Windows::Forms::TextBox());
			this->lblLastName = (gcnew System::Windows::Forms::Label());
			this->txtLastName = (gcnew System::Windows::Forms::TextBox());
			this->lblEmail = (gcnew System::Windows::Forms::Label());
			this->txtEmail = (gcnew System::Windows::Forms::TextBox());
			this->lblPassword = (gcnew System::Windows::Forms::Label());
			this->txtPassword = (gcnew System::Windows::Forms::TextBox());
			this->lblPasswordHint = (gcnew System::Windows::Forms::Label());
			this->lblPhone = (gcnew System::Windows::Forms::Label());
			this->txtPhone = (gcnew System::Windows::Forms::TextBox());
			this->lblProgramme = (gcnew System::Windows::Forms::Label());
			this->cboProgramme = (gcnew System::Windows::Forms::ComboBox());
			this->lblAdmissionYear = (gcnew System::Windows::Forms::Label());
			this->txtAdmissionYear = (gcnew System::Windows::Forms::TextBox());
			this->lblStatus = (gcnew System::Windows::Forms::Label());
			this->cboStatus = (gcnew System::Windows::Forms::ComboBox());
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
			// lblRoleId
			// 
			this->lblRoleId->AutoSize = true;
			this->lblRoleId->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblRoleId->Location = System::Drawing::Point(32, 24);
			this->lblRoleId->Name = L"lblRoleId";
			this->lblRoleId->Size = System::Drawing::Size(99, 25);
			this->lblRoleId->TabIndex = 0;
			this->lblRoleId->Text = L"Student ID:";
			// 
			// txtRoleId
			// 
			this->txtRoleId->MaxLength = 20;
			this->txtRoleId->CharacterCasing = System::Windows::Forms::CharacterCasing::Upper;
			this->txtRoleId->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtRoleId->Location = System::Drawing::Point(190, 20);
			this->txtRoleId->Name = L"txtRoleId";
			this->txtRoleId->Size = System::Drawing::Size(200, 32);
			this->txtRoleId->TabIndex = 1;
			// 
			// lblFirstName
			// 
			this->lblFirstName->AutoSize = true;
			this->lblFirstName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblFirstName->Location = System::Drawing::Point(32, 68);
			this->lblFirstName->Name = L"lblFirstName";
			this->lblFirstName->Size = System::Drawing::Size(99, 25);
			this->lblFirstName->TabIndex = 2;
			this->lblFirstName->Text = L"First name:";
			// 
			// txtFirstName
			// 
			this->txtFirstName->MaxLength = 100;
			this->txtFirstName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtFirstName->Location = System::Drawing::Point(190, 64);
			this->txtFirstName->Name = L"txtFirstName";
			this->txtFirstName->Size = System::Drawing::Size(300, 32);
			this->txtFirstName->TabIndex = 3;
			// 
			// lblLastName
			// 
			this->lblLastName->AutoSize = true;
			this->lblLastName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblLastName->Location = System::Drawing::Point(32, 112);
			this->lblLastName->Name = L"lblLastName";
			this->lblLastName->Size = System::Drawing::Size(90, 25);
			this->lblLastName->TabIndex = 4;
			this->lblLastName->Text = L"Last name:";
			// 
			// txtLastName
			// 
			this->txtLastName->MaxLength = 100;
			this->txtLastName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtLastName->Location = System::Drawing::Point(190, 108);
			this->txtLastName->Name = L"txtLastName";
			this->txtLastName->Size = System::Drawing::Size(300, 32);
			this->txtLastName->TabIndex = 5;
			// 
			// lblEmail
			// 
			this->lblEmail->AutoSize = true;
			this->lblEmail->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblEmail->Location = System::Drawing::Point(32, 156);
			this->lblEmail->Name = L"lblEmail";
			this->lblEmail->Size = System::Drawing::Size(54, 25);
			this->lblEmail->TabIndex = 6;
			this->lblEmail->Text = L"Email:";
			// 
			// txtEmail
			// 
			this->txtEmail->MaxLength = 150;
			this->txtEmail->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtEmail->Location = System::Drawing::Point(190, 152);
			this->txtEmail->Name = L"txtEmail";
			this->txtEmail->Size = System::Drawing::Size(300, 32);
			this->txtEmail->TabIndex = 7;
			// 
			// lblPassword
			// 
			this->lblPassword->AutoSize = true;
			this->lblPassword->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblPassword->Location = System::Drawing::Point(32, 200);
			this->lblPassword->Name = L"lblPassword";
			this->lblPassword->Size = System::Drawing::Size(81, 25);
			this->lblPassword->TabIndex = 8;
			this->lblPassword->Text = L"Password:";
			// 
			// txtPassword
			// 
			this->txtPassword->PasswordChar = '*';
			this->txtPassword->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtPassword->Location = System::Drawing::Point(190, 196);
			this->txtPassword->Name = L"txtPassword";
			this->txtPassword->Size = System::Drawing::Size(220, 32);
			this->txtPassword->TabIndex = 9;
			// 
			// lblPasswordHint
			// 
			this->lblPasswordHint->AutoSize = true;
			this->lblPasswordHint->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblPasswordHint->Location = System::Drawing::Point(190, 232);
			this->lblPasswordHint->Name = L"lblPasswordHint";
			this->lblPasswordHint->Size = System::Drawing::Size(702, 25);
			this->lblPasswordHint->TabIndex = 10;
			this->lblPasswordHint->Text = L"Required when adding. When updating, leave blank to keep the current password.";
			// 
			// lblPhone
			// 
			this->lblPhone->AutoSize = true;
			this->lblPhone->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblPhone->Location = System::Drawing::Point(530, 24);
			this->lblPhone->Name = L"lblPhone";
			this->lblPhone->Size = System::Drawing::Size(54, 25);
			this->lblPhone->TabIndex = 11;
			this->lblPhone->Text = L"Phone:";
			// 
			// txtPhone
			// 
			this->txtPhone->MaxLength = 20;
			this->txtPhone->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtPhone->Location = System::Drawing::Point(700, 20);
			this->txtPhone->Name = L"txtPhone";
			this->txtPhone->Size = System::Drawing::Size(260, 32);
			this->txtPhone->TabIndex = 12;
			// 
			// lblProgramme
			// 
			this->lblProgramme->AutoSize = true;
			this->lblProgramme->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblProgramme->Location = System::Drawing::Point(530, 68);
			this->lblProgramme->Name = L"lblProgramme";
			this->lblProgramme->Size = System::Drawing::Size(90, 25);
			this->lblProgramme->TabIndex = 13;
			this->lblProgramme->Text = L"Programme:";
			// 
			// cboProgramme
			// 
			this->cboProgramme->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboProgramme->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboProgramme->FormattingEnabled = true;
			this->cboProgramme->Location = System::Drawing::Point(700, 64);
			this->cboProgramme->Name = L"cboProgramme";
			this->cboProgramme->Size = System::Drawing::Size(260, 33);
			this->cboProgramme->TabIndex = 14;
			// 
			// lblAdmissionYear
			// 
			this->lblAdmissionYear->AutoSize = true;
			this->lblAdmissionYear->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblAdmissionYear->Location = System::Drawing::Point(530, 112);
			this->lblAdmissionYear->Name = L"lblAdmissionYear";
			this->lblAdmissionYear->Size = System::Drawing::Size(135, 25);
			this->lblAdmissionYear->TabIndex = 15;
			this->lblAdmissionYear->Text = L"Admission year:";
			// 
			// txtAdmissionYear
			// 
			this->txtAdmissionYear->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtAdmissionYear->Location = System::Drawing::Point(700, 108);
			this->txtAdmissionYear->Name = L"txtAdmissionYear";
			this->txtAdmissionYear->Size = System::Drawing::Size(120, 32);
			this->txtAdmissionYear->TabIndex = 16;
			// 
			// lblStatus
			// 
			this->lblStatus->AutoSize = true;
			this->lblStatus->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblStatus->Location = System::Drawing::Point(530, 156);
			this->lblStatus->Name = L"lblStatus";
			this->lblStatus->Size = System::Drawing::Size(63, 25);
			this->lblStatus->TabIndex = 17;
			this->lblStatus->Text = L"Status:";
			// 
			// cboStatus
			// 
			this->cboStatus->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboStatus->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboStatus->FormattingEnabled = true;
			this->cboStatus->Location = System::Drawing::Point(700, 152);
			this->cboStatus->Name = L"cboStatus";
			this->cboStatus->Size = System::Drawing::Size(200, 33);
			this->cboStatus->TabIndex = 18;
			// 
			// btnAdd
			// 
			this->btnAdd->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnAdd->Location = System::Drawing::Point(32, 270);
			this->btnAdd->Name = L"btnAdd";
			this->btnAdd->Size = System::Drawing::Size(120, 40);
			this->btnAdd->TabIndex = 19;
			this->btnAdd->Text = L"Add";
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &frmStudents::btnAdd_Click);
			// 
			// btnUpdate
			// 
			this->btnUpdate->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnUpdate->Location = System::Drawing::Point(164, 270);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(120, 40);
			this->btnUpdate->TabIndex = 20;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmStudents::btnUpdate_Click);
			// 
			// btnDelete
			// 
			this->btnDelete->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnDelete->Location = System::Drawing::Point(296, 270);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(120, 40);
			this->btnDelete->TabIndex = 21;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmStudents::btnDelete_Click);
			// 
			// btnClear
			// 
			this->btnClear->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClear->Location = System::Drawing::Point(428, 270);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(120, 40);
			this->btnClear->TabIndex = 22;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmStudents::btnClear_Click);
			// 
			// lblSearch
			// 
			this->lblSearch->AutoSize = true;
			this->lblSearch->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSearch->Location = System::Drawing::Point(600, 278);
			this->lblSearch->Name = L"lblSearch";
			this->lblSearch->Size = System::Drawing::Size(63, 25);
			this->lblSearch->TabIndex = 23;
			this->lblSearch->Text = L"Search:";
			// 
			// txtSearch
			// 
			this->txtSearch->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtSearch->Location = System::Drawing::Point(680, 274);
			this->txtSearch->Name = L"txtSearch";
			this->txtSearch->Size = System::Drawing::Size(280, 32);
			this->txtSearch->TabIndex = 24;
			this->txtSearch->TextChanged += gcnew System::EventHandler(this, &frmStudents::txtSearch_TextChanged);
			// 
			// dgvList
			// 
			this->dgvList->AllowUserToAddRows = false;
			this->dgvList->AllowUserToDeleteRows = false;
			this->dgvList->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvList->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvList->Location = System::Drawing::Point(32, 326);
			this->dgvList->MultiSelect = false;
			this->dgvList->Name = L"dgvList";
			this->dgvList->ReadOnly = true;
			this->dgvList->RowHeadersWidth = 51;
			this->dgvList->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvList->Size = System::Drawing::Size(928, 290);
			this->dgvList->TabIndex = 25;
			this->dgvList->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmStudents::dgvList_CellClick);
			// 
			// btnClose
			// 
			this->btnClose->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClose->Location = System::Drawing::Point(840, 632);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(120, 40);
			this->btnClose->TabIndex = 26;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmStudents::btnClose_Click);
			// 
			// frmStudents
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(992, 688);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->dgvList);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnAdd);
			this->Controls->Add(this->cboStatus);
			this->Controls->Add(this->lblStatus);
			this->Controls->Add(this->txtAdmissionYear);
			this->Controls->Add(this->lblAdmissionYear);
			this->Controls->Add(this->cboProgramme);
			this->Controls->Add(this->lblProgramme);
			this->Controls->Add(this->txtPhone);
			this->Controls->Add(this->lblPhone);
			this->Controls->Add(this->lblPasswordHint);
			this->Controls->Add(this->txtPassword);
			this->Controls->Add(this->lblPassword);
			this->Controls->Add(this->txtEmail);
			this->Controls->Add(this->lblEmail);
			this->Controls->Add(this->txtLastName);
			this->Controls->Add(this->lblLastName);
			this->Controls->Add(this->txtFirstName);
			this->Controls->Add(this->lblFirstName);
			this->Controls->Add(this->txtRoleId);
			this->Controls->Add(this->lblRoleId);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmStudents";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Students";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvList))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	private:
		User^ currentUser;
		DataTable^ table;
		String^ selectedRoleId;    // e.g. ASH1005; "" when no row is selected
		String^ selectedPersonId;  // e.g. P007
		String^ selectedEmail;

		void SetupForm() {
			BindCombo(cboProgramme, ProgrammeList(), "label", "id");
			FillFixedCombo(cboStatus, gcnew array<String^> { "ACTIVE", "GRADUATED", "WITHDRAWN" });
			LoadGrid();
		}

		void LoadGrid() {
			table = Db::GetTable(
				"SELECT s.studentId AS StudentID, p.firstName AS FirstName, p.lastName AS LastName, p.email AS Email, p.phoneNumber AS Phone, s.programmeId AS ProgrammeID, pr.programmeName AS Programme, s.admissionYear AS AdmissionYear, s.status AS Status, s.personId AS PersonID FROM student s JOIN person p ON p.personId = s.personId JOIN programme pr ON pr.programmeId = s.programmeId ORDER BY s.studentId");
			dgvList->DataSource = table;
			HideColumns(dgvList, gcnew array<String^> { "PersonID", "ProgrammeID" });
			ApplySearch(table, txtSearch->Text, gcnew array<String^> { "StudentID", "FirstName", "LastName", "Email", "Programme" });
			ClearFields();
		}

		void ClearFields() {
			selectedRoleId = "";
			selectedPersonId = "";
			selectedEmail = "";
			txtRoleId->Clear();
			txtRoleId->ReadOnly = false;
			txtFirstName->Clear();
			txtLastName->Clear();
			txtEmail->Clear();
			txtPhone->Clear();
			txtPassword->Clear();
			txtAdmissionYear->Text = DateTime::Today.Year.ToString();
			cboStatus->SelectedIndex = 0;
			dgvList->ClearSelection();
		}

		bool CheckInput(bool adding) {
			if (txtRoleId->Text->Trim()->Length == 0) { SetupWarn("Enter the student ID."); return false; }
			if (txtFirstName->Text->Trim()->Length == 0 || txtLastName->Text->Trim()->Length == 0) {
				SetupWarn("Enter the first and last name.");
				return false;
			}
			if (!LooksLikeEmail(txtEmail->Text->Trim())) { SetupWarn("Enter a valid email address."); return false; }
			if (adding && txtPassword->Text->Length < 6) {
				SetupWarn("Enter a password of at least 6 characters. It is used to log in to UARMS.");
				return false;
			}
			if (!adding && txtPassword->Text->Length > 0 && txtPassword->Text->Length < 6) {
				SetupWarn("A new password must be at least 6 characters (or leave it blank to keep the old one).");
				return false;
			}
			if (cboProgramme->SelectedValue == nullptr) { SetupWarn("Choose a programme."); return false; }
			int year = 0;
			if (!Int32::TryParse(txtAdmissionYear->Text->Trim(), year) || year < 1990 || year > 2100) {
				SetupWarn("Admission year must be a year such as 2026.");
				return false;
			}
			return true;
		}

		// Adds the parameters used by the commands below.
		MySqlCommand^ WithParams(String^ sql, String^ personId) {
			MySqlCommand^ cmd = gcnew MySqlCommand(sql);
			cmd->Parameters->AddWithValue("@pid", personId);
			cmd->Parameters->AddWithValue("@rid", txtRoleId->Text->Trim()->ToUpper());
			cmd->Parameters->AddWithValue("@first", txtFirstName->Text->Trim());
			cmd->Parameters->AddWithValue("@last", txtLastName->Text->Trim());
			cmd->Parameters->AddWithValue("@email", txtEmail->Text->Trim()->ToLower());
			cmd->Parameters->AddWithValue("@phone", txtPhone->Text->Trim());
			cmd->Parameters->AddWithValue("@pwd", txtPassword->Text);
			cmd->Parameters->AddWithValue("@programme", cboProgramme->SelectedValue);
			cmd->Parameters->AddWithValue("@year", txtAdmissionYear->Text->Trim());
			cmd->Parameters->AddWithValue("@status", cboStatus->Text);
			return cmd;
		}

		// Saves a person as one record across person, student and users.
	private: System::Void btnAdd_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!CheckInput(true)) return;
		try {
			String^ personId = NextPersonId();
			System::Collections::Generic::List<MySqlCommand^>^ commands = gcnew System::Collections::Generic::List<MySqlCommand^>();
			commands->Add(WithParams(
				"INSERT INTO person (personId, firstName, lastName, email, phoneNumber) "
				"VALUES (@pid, @first, @last, @email, @phone)", personId));
			commands->Add(WithParams(
				"INSERT INTO student (studentId, personId, programmeId, admissionYear, status) VALUES (@rid, @pid, @programme, @year, @status)", personId));
			commands->Add(WithParams(
				"INSERT INTO users (FirstName, LastName, Email, Password, Role, personId) "
				"VALUES (@first, @last, @email, SHA2(@pwd, 256), 3, @pid)", personId));
			Db::ExecuteAll(commands);
			SetupInfo("Student added. They can now log in with " + txtEmail->Text->Trim()->ToLower() + ".");
			LoadGrid();
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedRoleId->Length == 0) { SetupWarn("Click a row in the table first."); return; }
		if (!CheckInput(false)) return;
		try {
			System::Collections::Generic::List<MySqlCommand^>^ commands = gcnew System::Collections::Generic::List<MySqlCommand^>();
			commands->Add(WithParams(
				"UPDATE person SET firstName = @first, lastName = @last, email = @email, phoneNumber = @phone "
				"WHERE personId = @pid", selectedPersonId));
			commands->Add(WithParams(
				"UPDATE student SET programmeId = @programme, admissionYear = @year, status = @status WHERE studentId = @rid", selectedPersonId));
			commands->Add(WithParams(
				"UPDATE users SET FirstName = @first, LastName = @last, Email = @email WHERE personId = @pid", selectedPersonId));
			if (txtPassword->Text->Length > 0) {
				commands->Add(WithParams("UPDATE users SET Password = SHA2(@pwd, 256) WHERE personId = @pid", selectedPersonId));
			}
			Db::ExecuteAll(commands);
			SetupInfo("Student updated.");
			LoadGrid();
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedRoleId->Length == 0) { SetupWarn("Click a row in the table first."); return; }

		if (!SetupConfirm("Delete student " + selectedRoleId + " (" + txtFirstName->Text + " " + txtLastName->Text + ")?")) return;
		try {
			System::Collections::Generic::List<MySqlCommand^>^ commands = gcnew System::Collections::Generic::List<MySqlCommand^>();
			commands->Add(WithParams("DELETE FROM users WHERE personId = @pid", selectedPersonId));
			commands->Add(WithParams("DELETE FROM student WHERE studentId = @rid", selectedPersonId));
			commands->Add(WithParams("DELETE FROM person WHERE personId = @pid", selectedPersonId));
			Db::ExecuteAll(commands);   // all three or nothing
			SetupInfo("Student deleted.");
			LoadGrid();
		}
		catch (Exception^ ex) {
			ShowDbError(ex, "This student has course registrations, fees or academic records, so the record cannot be deleted. Set Status to WITHDRAWN and click Update instead.");
		}
	}
	private: System::Void dgvList_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) return;
		DataGridViewRow^ row = dgvList->Rows[e->RowIndex];
		selectedRoleId = CellText(row, "StudentID");
		selectedPersonId = CellText(row, "PersonID");
		selectedEmail = CellText(row, "Email");
		txtRoleId->Text = selectedRoleId;
		txtRoleId->ReadOnly = true;   // the ID is the key; delete and re-add to change it
		txtFirstName->Text = CellText(row, "FirstName");
		txtLastName->Text = CellText(row, "LastName");
		txtEmail->Text = selectedEmail;
		txtPhone->Text = CellText(row, "Phone");
		txtPassword->Clear();
		SelectValue(cboProgramme, row->Cells["ProgrammeID"]->Value);
		txtAdmissionYear->Text = CellText(row, "AdmissionYear");
		cboStatus->SelectedIndex = cboStatus->FindStringExact(CellText(row, "Status"));
	}
	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	private: System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
		ClearFields();
	}
	private: System::Void txtSearch_TextChanged(System::Object^ sender, System::EventArgs^ e) {
		ApplySearch(table, txtSearch->Text, gcnew array<String^> { "StudentID", "FirstName", "LastName", "Email", "Programme" });
	}
	};
}
