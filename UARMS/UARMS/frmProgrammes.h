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
	/// Programmes (admin only, opened from System Setup)
	/// </summary>
	public ref class frmProgrammes : public System::Windows::Forms::Form
	{
	public:
		frmProgrammes(User^ user)
		{
			InitializeComponent();
			Theme::ApplyDialog(this, "Degree programmes, their department, length and credits to graduate");
			currentUser = user;
			selectedId = 0;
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
		~frmProgrammes()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblProgName;
	private: System::Windows::Forms::TextBox^ txtProgName;
	private: System::Windows::Forms::Label^ lblDepartment;
	private: System::Windows::Forms::ComboBox^ cboDepartment;
	private: System::Windows::Forms::Label^ lblDuration;
	private: System::Windows::Forms::TextBox^ txtDuration;
	private: System::Windows::Forms::Label^ lblCredits;
	private: System::Windows::Forms::TextBox^ txtCredits;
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
			this->lblProgName = (gcnew System::Windows::Forms::Label());
			this->txtProgName = (gcnew System::Windows::Forms::TextBox());
			this->lblDepartment = (gcnew System::Windows::Forms::Label());
			this->cboDepartment = (gcnew System::Windows::Forms::ComboBox());
			this->lblDuration = (gcnew System::Windows::Forms::Label());
			this->txtDuration = (gcnew System::Windows::Forms::TextBox());
			this->lblCredits = (gcnew System::Windows::Forms::Label());
			this->txtCredits = (gcnew System::Windows::Forms::TextBox());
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
			// lblProgName
			// 
			this->lblProgName->AutoSize = true;
			this->lblProgName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblProgName->Location = System::Drawing::Point(32, 24);
			this->lblProgName->Name = L"lblProgName";
			this->lblProgName->Size = System::Drawing::Size(135, 25);
			this->lblProgName->TabIndex = 0;
			this->lblProgName->Text = L"Programme name:";
			// 
			// txtProgName
			// 
			this->txtProgName->MaxLength = 200;
			this->txtProgName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtProgName->Location = System::Drawing::Point(190, 20);
			this->txtProgName->Name = L"txtProgName";
			this->txtProgName->Size = System::Drawing::Size(300, 32);
			this->txtProgName->TabIndex = 1;
			// 
			// lblDepartment
			// 
			this->lblDepartment->AutoSize = true;
			this->lblDepartment->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblDepartment->Location = System::Drawing::Point(32, 68);
			this->lblDepartment->Name = L"lblDepartment";
			this->lblDepartment->Size = System::Drawing::Size(99, 25);
			this->lblDepartment->TabIndex = 2;
			this->lblDepartment->Text = L"Department:";
			// 
			// cboDepartment
			// 
			this->cboDepartment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboDepartment->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboDepartment->FormattingEnabled = true;
			this->cboDepartment->Location = System::Drawing::Point(190, 64);
			this->cboDepartment->Name = L"cboDepartment";
			this->cboDepartment->Size = System::Drawing::Size(300, 33);
			this->cboDepartment->TabIndex = 3;
			// 
			// lblDuration
			// 
			this->lblDuration->AutoSize = true;
			this->lblDuration->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblDuration->Location = System::Drawing::Point(530, 24);
			this->lblDuration->Name = L"lblDuration";
			this->lblDuration->Size = System::Drawing::Size(153, 25);
			this->lblDuration->TabIndex = 4;
			this->lblDuration->Text = L"Duration (years):";
			// 
			// txtDuration
			// 
			this->txtDuration->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtDuration->Location = System::Drawing::Point(700, 20);
			this->txtDuration->Name = L"txtDuration";
			this->txtDuration->Size = System::Drawing::Size(120, 32);
			this->txtDuration->TabIndex = 5;
			// 
			// lblCredits
			// 
			this->lblCredits->AutoSize = true;
			this->lblCredits->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblCredits->Location = System::Drawing::Point(530, 68);
			this->lblCredits->Name = L"lblCredits";
			this->lblCredits->Size = System::Drawing::Size(135, 25);
			this->lblCredits->TabIndex = 6;
			this->lblCredits->Text = L"Credits needed:";
			// 
			// txtCredits
			// 
			this->txtCredits->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtCredits->Location = System::Drawing::Point(700, 64);
			this->txtCredits->Name = L"txtCredits";
			this->txtCredits->Size = System::Drawing::Size(120, 32);
			this->txtCredits->TabIndex = 7;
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
			this->btnAdd->Click += gcnew System::EventHandler(this, &frmProgrammes::btnAdd_Click);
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
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmProgrammes::btnUpdate_Click);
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
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmProgrammes::btnDelete_Click);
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
			this->btnClear->Click += gcnew System::EventHandler(this, &frmProgrammes::btnClear_Click);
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
			this->txtSearch->TextChanged += gcnew System::EventHandler(this, &frmProgrammes::txtSearch_TextChanged);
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
			this->dgvList->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmProgrammes::dgvList_CellClick);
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
			this->btnClose->Click += gcnew System::EventHandler(this, &frmProgrammes::btnClose_Click);
			// 
			// frmProgrammes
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
			this->Controls->Add(this->txtCredits);
			this->Controls->Add(this->lblCredits);
			this->Controls->Add(this->txtDuration);
			this->Controls->Add(this->lblDuration);
			this->Controls->Add(this->cboDepartment);
			this->Controls->Add(this->lblDepartment);
			this->Controls->Add(this->txtProgName);
			this->Controls->Add(this->lblProgName);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmProgrammes";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Programmes";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvList))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	private:
		User^ currentUser;
		DataTable^ table;
		int selectedId;   // 0 when no row is selected

		void SetupForm() {
			BindCombo(cboDepartment, DepartmentList(false), "label", "id");
			LoadGrid();
		}

		void LoadGrid() {
			table = Db::GetTable(
				"SELECT p.programmeId AS ProgrammeID, p.programmeName AS Programme, p.departmentId AS DepartmentID, "
				"d.departmentName AS Department, p.duration AS Years, p.requiredCredits AS RequiredCredits, "
				"(SELECT COUNT(*) FROM student s WHERE s.programmeId = p.programmeId) AS Students "
				"FROM programme p JOIN department d ON d.departmentId = p.departmentId ORDER BY p.programmeName");
			dgvList->DataSource = table;
			HideColumns(dgvList, gcnew array<String^> { "DepartmentID" });
			ApplySearch(table, txtSearch->Text, gcnew array<String^> { "Programme", "Department" });
			ClearFields();
		}

		void ClearFields() {
			selectedId = 0;
			txtProgName->Clear();
			txtDuration->Text = "4";
			txtCredits->Clear();
			dgvList->ClearSelection();
		}

		bool CheckInput(int% years, int% credits) {
			if (txtProgName->Text->Trim()->Length == 0) { SetupWarn("Enter the programme name."); return false; }
			if (cboDepartment->SelectedValue == nullptr) { SetupWarn("Choose a department."); return false; }
			if (!Int32::TryParse(txtDuration->Text->Trim(), years) || years < 1 || years > 7) {
				SetupWarn("Duration must be a whole number of years from 1 to 7.");
				return false;
			}
			if (!Int32::TryParse(txtCredits->Text->Trim(), credits) || credits < 1 || credits > 400) {
				SetupWarn("Credits to graduate must be a whole number from 1 to 400.");
				return false;
			}
			return true;
		}

		MySqlCommand^ WithParams(String^ sql, int years, int credits) {
			MySqlCommand^ cmd = gcnew MySqlCommand(sql);
			cmd->Parameters->AddWithValue("@name", txtProgName->Text->Trim());
			cmd->Parameters->AddWithValue("@dept", cboDepartment->SelectedValue);
			cmd->Parameters->AddWithValue("@years", years);
			cmd->Parameters->AddWithValue("@credits", credits);
			cmd->Parameters->AddWithValue("@id", selectedId);
			return cmd;
		}

	private: System::Void btnAdd_Click(System::Object^ sender, System::EventArgs^ e) {
		int years = 0, credits = 0;
		if (!CheckInput(years, credits)) return;
		try {
			Db::Execute(WithParams(
				"INSERT INTO programme (programmeName, departmentId, duration, requiredCredits) "
				"VALUES (@name, @dept, @years, @credits)", years, credits));
			SetupInfo("Programme added.");
			LoadGrid();
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedId == 0) { SetupWarn("Click a programme in the table first."); return; }
		int years = 0, credits = 0;
		if (!CheckInput(years, credits)) return;
		try {
			Db::Execute(WithParams(
				"UPDATE programme SET programmeName = @name, departmentId = @dept, duration = @years, "
				"requiredCredits = @credits WHERE programmeId = @id", years, credits));
			SetupInfo("Programme updated.");
			LoadGrid();
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedId == 0) { SetupWarn("Click a programme in the table first."); return; }
		if (!SetupConfirm("Delete programme " + txtProgName->Text + "?")) return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM programme WHERE programmeId = @id");
			cmd->Parameters->AddWithValue("@id", selectedId);
			Db::Execute(cmd);
			SetupInfo("Programme deleted.");
			LoadGrid();
		}
		catch (Exception^ ex) {
			ShowDbError(ex, "Students are enrolled in this programme, so it cannot be deleted. Move them to another programme first.");
		}
	}
	private: System::Void dgvList_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) return;
		DataGridViewRow^ row = dgvList->Rows[e->RowIndex];
		selectedId = Convert::ToInt32(row->Cells["ProgrammeID"]->Value);
		txtProgName->Text = CellText(row, "Programme");
		SelectValue(cboDepartment, row->Cells["DepartmentID"]->Value);
		txtDuration->Text = CellText(row, "Years");
		txtCredits->Text = CellText(row, "RequiredCredits");
	}
	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	private: System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
		ClearFields();
	}
	private: System::Void txtSearch_TextChanged(System::Object^ sender, System::EventArgs^ e) {
		ApplySearch(table, txtSearch->Text, gcnew array<String^> { "Programme", "Department" });
	}
	};
}
