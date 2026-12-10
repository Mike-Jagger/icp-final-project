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
	/// Departments (admin only, opened from System Setup)
	/// </summary>
	public ref class frmDepartments : public System::Windows::Forms::Form
	{
	public:
		frmDepartments(User^ user)
		{
			InitializeComponent();
			Theme::ApplyDialog(this, "Add, update and delete academic departments");
			currentUser = user;
			selectedId = "";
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
		~frmDepartments()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblDeptId;
	private: System::Windows::Forms::TextBox^ txtDeptId;
	private: System::Windows::Forms::Label^ lblDeptName;
	private: System::Windows::Forms::TextBox^ txtDeptName;
	private: System::Windows::Forms::Label^ lblOffice;
	private: System::Windows::Forms::TextBox^ txtOffice;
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
			this->lblDeptId = (gcnew System::Windows::Forms::Label());
			this->txtDeptId = (gcnew System::Windows::Forms::TextBox());
			this->lblDeptName = (gcnew System::Windows::Forms::Label());
			this->txtDeptName = (gcnew System::Windows::Forms::TextBox());
			this->lblOffice = (gcnew System::Windows::Forms::Label());
			this->txtOffice = (gcnew System::Windows::Forms::TextBox());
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
			// lblDeptId
			// 
			this->lblDeptId->AutoSize = true;
			this->lblDeptId->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblDeptId->Location = System::Drawing::Point(32, 24);
			this->lblDeptId->Name = L"lblDeptId";
			this->lblDeptId->Size = System::Drawing::Size(126, 25);
			this->lblDeptId->TabIndex = 0;
			this->lblDeptId->Text = L"Department ID:";
			// 
			// txtDeptId
			// 
			this->txtDeptId->MaxLength = 10;
			this->txtDeptId->CharacterCasing = System::Windows::Forms::CharacterCasing::Upper;
			this->txtDeptId->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtDeptId->Location = System::Drawing::Point(190, 20);
			this->txtDeptId->Name = L"txtDeptId";
			this->txtDeptId->Size = System::Drawing::Size(160, 32);
			this->txtDeptId->TabIndex = 1;
			// 
			// lblDeptName
			// 
			this->lblDeptName->AutoSize = true;
			this->lblDeptName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblDeptName->Location = System::Drawing::Point(32, 68);
			this->lblDeptName->Name = L"lblDeptName";
			this->lblDeptName->Size = System::Drawing::Size(45, 25);
			this->lblDeptName->TabIndex = 2;
			this->lblDeptName->Text = L"Name:";
			// 
			// txtDeptName
			// 
			this->txtDeptName->MaxLength = 200;
			this->txtDeptName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtDeptName->Location = System::Drawing::Point(190, 64);
			this->txtDeptName->Name = L"txtDeptName";
			this->txtDeptName->Size = System::Drawing::Size(470, 32);
			this->txtDeptName->TabIndex = 3;
			// 
			// lblOffice
			// 
			this->lblOffice->AutoSize = true;
			this->lblOffice->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblOffice->Location = System::Drawing::Point(32, 112);
			this->lblOffice->Name = L"lblOffice";
			this->lblOffice->Size = System::Drawing::Size(144, 25);
			this->lblOffice->TabIndex = 4;
			this->lblOffice->Text = L"Office location:";
			// 
			// txtOffice
			// 
			this->txtOffice->MaxLength = 100;
			this->txtOffice->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtOffice->Location = System::Drawing::Point(190, 108);
			this->txtOffice->Name = L"txtOffice";
			this->txtOffice->Size = System::Drawing::Size(300, 32);
			this->txtOffice->TabIndex = 5;
			// 
			// btnAdd
			// 
			this->btnAdd->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnAdd->Location = System::Drawing::Point(32, 162);
			this->btnAdd->Name = L"btnAdd";
			this->btnAdd->Size = System::Drawing::Size(120, 40);
			this->btnAdd->TabIndex = 6;
			this->btnAdd->Text = L"Add";
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &frmDepartments::btnAdd_Click);
			// 
			// btnUpdate
			// 
			this->btnUpdate->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnUpdate->Location = System::Drawing::Point(164, 162);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(120, 40);
			this->btnUpdate->TabIndex = 7;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmDepartments::btnUpdate_Click);
			// 
			// btnDelete
			// 
			this->btnDelete->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnDelete->Location = System::Drawing::Point(296, 162);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(120, 40);
			this->btnDelete->TabIndex = 8;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmDepartments::btnDelete_Click);
			// 
			// btnClear
			// 
			this->btnClear->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClear->Location = System::Drawing::Point(428, 162);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(120, 40);
			this->btnClear->TabIndex = 9;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmDepartments::btnClear_Click);
			// 
			// lblSearch
			// 
			this->lblSearch->AutoSize = true;
			this->lblSearch->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSearch->Location = System::Drawing::Point(600, 170);
			this->lblSearch->Name = L"lblSearch";
			this->lblSearch->Size = System::Drawing::Size(63, 25);
			this->lblSearch->TabIndex = 10;
			this->lblSearch->Text = L"Search:";
			// 
			// txtSearch
			// 
			this->txtSearch->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtSearch->Location = System::Drawing::Point(680, 166);
			this->txtSearch->Name = L"txtSearch";
			this->txtSearch->Size = System::Drawing::Size(280, 32);
			this->txtSearch->TabIndex = 11;
			this->txtSearch->TextChanged += gcnew System::EventHandler(this, &frmDepartments::txtSearch_TextChanged);
			// 
			// dgvList
			// 
			this->dgvList->AllowUserToAddRows = false;
			this->dgvList->AllowUserToDeleteRows = false;
			this->dgvList->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvList->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvList->Location = System::Drawing::Point(32, 218);
			this->dgvList->MultiSelect = false;
			this->dgvList->Name = L"dgvList";
			this->dgvList->ReadOnly = true;
			this->dgvList->RowHeadersWidth = 51;
			this->dgvList->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvList->Size = System::Drawing::Size(928, 300);
			this->dgvList->TabIndex = 12;
			this->dgvList->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmDepartments::dgvList_CellClick);
			// 
			// btnClose
			// 
			this->btnClose->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClose->Location = System::Drawing::Point(840, 534);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(120, 40);
			this->btnClose->TabIndex = 13;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmDepartments::btnClose_Click);
			// 
			// frmDepartments
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(992, 590);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->dgvList);
			this->Controls->Add(this->txtSearch);
			this->Controls->Add(this->lblSearch);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnAdd);
			this->Controls->Add(this->txtOffice);
			this->Controls->Add(this->lblOffice);
			this->Controls->Add(this->txtDeptName);
			this->Controls->Add(this->lblDeptName);
			this->Controls->Add(this->txtDeptId);
			this->Controls->Add(this->lblDeptId);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmDepartments";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Departments";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvList))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	private:
		User^ currentUser;
		DataTable^ table;
		String^ selectedId;   // "" when no row is selected

		void SetupForm() {
			LoadGrid();
		}

		void LoadGrid() {
			table = Db::GetTable(
				"SELECT d.departmentId AS DepartmentID, d.departmentName AS Name, d.officeLocation AS Office, "
				"(SELECT COUNT(*) FROM programme p WHERE p.departmentId = d.departmentId) AS Programmes, "
				"(SELECT COUNT(*) FROM course c WHERE c.departmentId = d.departmentId) AS Courses "
				"FROM department d ORDER BY d.departmentId");
			dgvList->DataSource = table;
			ApplySearch(table, txtSearch->Text, gcnew array<String^> { "DepartmentID", "Name", "Office" });
			ClearFields();
		}

		void ClearFields() {
			selectedId = "";
			txtDeptId->Clear();
			txtDeptName->Clear();
			txtOffice->Clear();
			txtDeptId->ReadOnly = false;
			dgvList->ClearSelection();
		}

		bool CheckInput() {
			if (txtDeptId->Text->Trim()->Length == 0 || txtDeptName->Text->Trim()->Length == 0) {
				SetupWarn("Enter the department ID and name.");
				return false;
			}
			return true;
		}

		MySqlCommand^ WithParams(String^ sql) {
			MySqlCommand^ cmd = gcnew MySqlCommand(sql);
			cmd->Parameters->AddWithValue("@id", txtDeptId->Text->Trim()->ToUpper());
			cmd->Parameters->AddWithValue("@name", txtDeptName->Text->Trim());
			cmd->Parameters->AddWithValue("@office", txtOffice->Text->Trim());
			return cmd;
		}

	private: System::Void btnAdd_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!CheckInput()) return;
		try {
			Db::Execute(WithParams(
				"INSERT INTO department (departmentId, departmentName, officeLocation) VALUES (@id, @name, @office)"));
			SetupInfo("Department added.");
			LoadGrid();
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedId->Length == 0) { SetupWarn("Click a department in the table first."); return; }
		if (!CheckInput()) return;
		try {
			Db::Execute(WithParams(
				"UPDATE department SET departmentName = @name, officeLocation = @office WHERE departmentId = @id"));
			SetupInfo("Department updated.");
			LoadGrid();
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedId->Length == 0) { SetupWarn("Click a department in the table first."); return; }
		if (!SetupConfirm("Delete department " + selectedId + "?")) return;
		try {
			Db::Execute(WithParams("DELETE FROM department WHERE departmentId = @id"));
			SetupInfo("Department deleted.");
			LoadGrid();
		}
		catch (Exception^ ex) {
			ShowDbError(ex, "This department still has programmes, courses or staff linked to it. Move or delete those first.");
		}
	}
	private: System::Void dgvList_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) return;
		DataGridViewRow^ row = dgvList->Rows[e->RowIndex];
		selectedId = CellText(row, "DepartmentID");
		txtDeptId->Text = selectedId;
		txtDeptId->ReadOnly = true;   // the ID is the key; delete and re-add to change it
		txtDeptName->Text = CellText(row, "Name");
		txtOffice->Text = CellText(row, "Office");
	}
	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	private: System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
		ClearFields();
	}
	private: System::Void txtSearch_TextChanged(System::Object^ sender, System::EventArgs^ e) {
		ApplySearch(table, txtSearch->Text, gcnew array<String^> { "DepartmentID", "Name", "Office" });
	}
	};
}
