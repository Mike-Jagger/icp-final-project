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
	/// Semesters (admin only, opened from System Setup)
	/// </summary>
	public ref class frmSemesters : public System::Windows::Forms::Form
	{
	public:
		frmSemesters(User^ user)
		{
			InitializeComponent();
			Theme::ApplyDialog(this, "Semester dates, registration windows and the current semester");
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
		~frmSemesters()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblSemName;
	private: System::Windows::Forms::TextBox^ txtSemName;
	private: System::Windows::Forms::Label^ lblAcadYear;
	private: System::Windows::Forms::TextBox^ txtAcadYear;
	private: System::Windows::Forms::CheckBox^ chkCurrent;
	private: System::Windows::Forms::Label^ lblYearHint;
	private: System::Windows::Forms::Label^ lblStart;
	private: System::Windows::Forms::DateTimePicker^ dtpStart;
	private: System::Windows::Forms::Label^ lblEnd;
	private: System::Windows::Forms::DateTimePicker^ dtpEnd;
	private: System::Windows::Forms::Label^ lblRegOpen;
	private: System::Windows::Forms::DateTimePicker^ dtpRegOpen;
	private: System::Windows::Forms::Label^ lblRegClose;
	private: System::Windows::Forms::DateTimePicker^ dtpRegClose;
	private: System::Windows::Forms::Button^ btnAdd;
	private: System::Windows::Forms::Button^ btnUpdate;
	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnClear;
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
			this->lblSemName = (gcnew System::Windows::Forms::Label());
			this->txtSemName = (gcnew System::Windows::Forms::TextBox());
			this->lblAcadYear = (gcnew System::Windows::Forms::Label());
			this->txtAcadYear = (gcnew System::Windows::Forms::TextBox());
			this->chkCurrent = (gcnew System::Windows::Forms::CheckBox());
			this->lblYearHint = (gcnew System::Windows::Forms::Label());
			this->lblStart = (gcnew System::Windows::Forms::Label());
			this->dtpStart = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblEnd = (gcnew System::Windows::Forms::Label());
			this->dtpEnd = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblRegOpen = (gcnew System::Windows::Forms::Label());
			this->dtpRegOpen = (gcnew System::Windows::Forms::DateTimePicker());
			this->lblRegClose = (gcnew System::Windows::Forms::Label());
			this->dtpRegClose = (gcnew System::Windows::Forms::DateTimePicker());
			this->btnAdd = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->dgvList = (gcnew System::Windows::Forms::DataGridView());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvList))->BeginInit();
			this->SuspendLayout();
			// 
			// lblSemName
			// 
			this->lblSemName->AutoSize = true;
			this->lblSemName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSemName->Location = System::Drawing::Point(32, 24);
			this->lblSemName->Name = L"lblSemName";
			this->lblSemName->Size = System::Drawing::Size(45, 25);
			this->lblSemName->TabIndex = 0;
			this->lblSemName->Text = L"Name:";
			// 
			// txtSemName
			// 
			this->txtSemName->MaxLength = 50;
			this->txtSemName->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtSemName->Location = System::Drawing::Point(190, 20);
			this->txtSemName->Name = L"txtSemName";
			this->txtSemName->Size = System::Drawing::Size(220, 32);
			this->txtSemName->TabIndex = 1;
			// 
			// lblAcadYear
			// 
			this->lblAcadYear->AutoSize = true;
			this->lblAcadYear->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblAcadYear->Location = System::Drawing::Point(32, 68);
			this->lblAcadYear->Name = L"lblAcadYear";
			this->lblAcadYear->Size = System::Drawing::Size(126, 25);
			this->lblAcadYear->TabIndex = 2;
			this->lblAcadYear->Text = L"Academic year:";
			// 
			// txtAcadYear
			// 
			this->txtAcadYear->MaxLength = 9;
			this->txtAcadYear->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtAcadYear->Location = System::Drawing::Point(190, 64);
			this->txtAcadYear->Name = L"txtAcadYear";
			this->txtAcadYear->Size = System::Drawing::Size(160, 32);
			this->txtAcadYear->TabIndex = 3;
			// 
			// chkCurrent
			// 
			this->chkCurrent->AutoSize = true;
			this->chkCurrent->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->chkCurrent->Location = System::Drawing::Point(190, 122);
			this->chkCurrent->Name = L"chkCurrent";
			this->chkCurrent->Size = System::Drawing::Size(144, 25);
			this->chkCurrent->TabIndex = 4;
			this->chkCurrent->Text = L"Current semester";
			this->chkCurrent->UseVisualStyleBackColor = true;
			// 
			// lblYearHint
			// 
			this->lblYearHint->AutoSize = true;
			this->lblYearHint->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblYearHint->Location = System::Drawing::Point(190, 98);
			this->lblYearHint->Name = L"lblYearHint";
			this->lblYearHint->Size = System::Drawing::Size(234, 25);
			this->lblYearHint->TabIndex = 5;
			this->lblYearHint->Text = L"e.g. Semester 1, 2026/2027";
			// 
			// lblStart
			// 
			this->lblStart->AutoSize = true;
			this->lblStart->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblStart->Location = System::Drawing::Point(530, 24);
			this->lblStart->Name = L"lblStart";
			this->lblStart->Size = System::Drawing::Size(99, 25);
			this->lblStart->TabIndex = 6;
			this->lblStart->Text = L"Start date:";
			// 
			// dtpStart
			// 
			this->dtpStart->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpStart->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->dtpStart->Location = System::Drawing::Point(720, 20);
			this->dtpStart->Name = L"dtpStart";
			this->dtpStart->Size = System::Drawing::Size(240, 32);
			this->dtpStart->TabIndex = 7;
			// 
			// lblEnd
			// 
			this->lblEnd->AutoSize = true;
			this->lblEnd->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblEnd->Location = System::Drawing::Point(530, 68);
			this->lblEnd->Name = L"lblEnd";
			this->lblEnd->Size = System::Drawing::Size(81, 25);
			this->lblEnd->TabIndex = 8;
			this->lblEnd->Text = L"End date:";
			// 
			// dtpEnd
			// 
			this->dtpEnd->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpEnd->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->dtpEnd->Location = System::Drawing::Point(720, 64);
			this->dtpEnd->Name = L"dtpEnd";
			this->dtpEnd->Size = System::Drawing::Size(240, 32);
			this->dtpEnd->TabIndex = 9;
			// 
			// lblRegOpen
			// 
			this->lblRegOpen->AutoSize = true;
			this->lblRegOpen->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblRegOpen->Location = System::Drawing::Point(530, 112);
			this->lblRegOpen->Name = L"lblRegOpen";
			this->lblRegOpen->Size = System::Drawing::Size(171, 25);
			this->lblRegOpen->TabIndex = 10;
			this->lblRegOpen->Text = L"Registration opens:";
			// 
			// dtpRegOpen
			// 
			this->dtpRegOpen->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpRegOpen->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->dtpRegOpen->Location = System::Drawing::Point(720, 108);
			this->dtpRegOpen->Name = L"dtpRegOpen";
			this->dtpRegOpen->Size = System::Drawing::Size(240, 32);
			this->dtpRegOpen->TabIndex = 11;
			// 
			// lblRegClose
			// 
			this->lblRegClose->AutoSize = true;
			this->lblRegClose->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblRegClose->Location = System::Drawing::Point(530, 156);
			this->lblRegClose->Name = L"lblRegClose";
			this->lblRegClose->Size = System::Drawing::Size(180, 25);
			this->lblRegClose->TabIndex = 12;
			this->lblRegClose->Text = L"Registration closes:";
			// 
			// dtpRegClose
			// 
			this->dtpRegClose->Format = System::Windows::Forms::DateTimePickerFormat::Short;
			this->dtpRegClose->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->dtpRegClose->Location = System::Drawing::Point(720, 152);
			this->dtpRegClose->Name = L"dtpRegClose";
			this->dtpRegClose->Size = System::Drawing::Size(240, 32);
			this->dtpRegClose->TabIndex = 13;
			// 
			// btnAdd
			// 
			this->btnAdd->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnAdd->Location = System::Drawing::Point(32, 206);
			this->btnAdd->Name = L"btnAdd";
			this->btnAdd->Size = System::Drawing::Size(120, 40);
			this->btnAdd->TabIndex = 14;
			this->btnAdd->Text = L"Add";
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &frmSemesters::btnAdd_Click);
			// 
			// btnUpdate
			// 
			this->btnUpdate->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnUpdate->Location = System::Drawing::Point(164, 206);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(120, 40);
			this->btnUpdate->TabIndex = 15;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmSemesters::btnUpdate_Click);
			// 
			// btnDelete
			// 
			this->btnDelete->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnDelete->Location = System::Drawing::Point(296, 206);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(120, 40);
			this->btnDelete->TabIndex = 16;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmSemesters::btnDelete_Click);
			// 
			// btnClear
			// 
			this->btnClear->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClear->Location = System::Drawing::Point(428, 206);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(120, 40);
			this->btnClear->TabIndex = 17;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmSemesters::btnClear_Click);
			// 
			// dgvList
			// 
			this->dgvList->AllowUserToAddRows = false;
			this->dgvList->AllowUserToDeleteRows = false;
			this->dgvList->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvList->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvList->Location = System::Drawing::Point(32, 262);
			this->dgvList->MultiSelect = false;
			this->dgvList->Name = L"dgvList";
			this->dgvList->ReadOnly = true;
			this->dgvList->RowHeadersWidth = 51;
			this->dgvList->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvList->Size = System::Drawing::Size(928, 300);
			this->dgvList->TabIndex = 18;
			this->dgvList->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmSemesters::dgvList_CellClick);
			// 
			// btnClose
			// 
			this->btnClose->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClose->Location = System::Drawing::Point(840, 578);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(120, 40);
			this->btnClose->TabIndex = 19;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmSemesters::btnClose_Click);
			// 
			// frmSemesters
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(992, 634);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->dgvList);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnAdd);
			this->Controls->Add(this->dtpRegClose);
			this->Controls->Add(this->lblRegClose);
			this->Controls->Add(this->dtpRegOpen);
			this->Controls->Add(this->lblRegOpen);
			this->Controls->Add(this->dtpEnd);
			this->Controls->Add(this->lblEnd);
			this->Controls->Add(this->dtpStart);
			this->Controls->Add(this->lblStart);
			this->Controls->Add(this->lblYearHint);
			this->Controls->Add(this->chkCurrent);
			this->Controls->Add(this->txtAcadYear);
			this->Controls->Add(this->lblAcadYear);
			this->Controls->Add(this->txtSemName);
			this->Controls->Add(this->lblSemName);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmSemesters";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Semesters";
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
			LoadGrid();
		}

		void LoadGrid() {
			table = Db::GetTable(
				"SELECT s.semesterId AS SemesterID, s.name AS Name, s.academicYear AS AcademicYear, "
				"s.startDate AS Starts, s.endDate AS Ends, s.regOpenDate AS RegOpens, s.regCloseDate AS RegCloses, "
				"IF(s.isCurrent = 1, 'Yes', '') AS Current, "
				"(SELECT COUNT(*) FROM course_offering o WHERE o.semesterId = s.semesterId) AS Offerings "
				"FROM semester s ORDER BY s.startDate DESC");
			dgvList->DataSource = table;
			for each (String ^ column in gcnew array<String^> { "Starts", "Ends", "RegOpens", "RegCloses" }) {
				if (dgvList->Columns->Contains(column)) dgvList->Columns[column]->DefaultCellStyle->Format = "dd MMM yyyy";
			}
			ClearFields();
		}

		void ClearFields() {
			selectedId = 0;
			txtSemName->Clear();
			txtAcadYear->Clear();
			chkCurrent->Checked = false;
			dtpStart->Value = DateTime::Today;
			dtpEnd->Value = DateTime::Today.AddMonths(4);
			dtpRegOpen->Value = DateTime::Today;
			dtpRegClose->Value = DateTime::Today.AddDays(14);
			dgvList->ClearSelection();
		}

		bool CheckInput() {
			if (txtSemName->Text->Trim()->Length == 0) { SetupWarn("Enter the semester name, e.g. Semester 1."); return false; }
			if (!System::Text::RegularExpressions::Regex::IsMatch(txtAcadYear->Text->Trim(), "^[0-9]{4}/[0-9]{4}$")) {
				SetupWarn("Enter the academic year as YYYY/YYYY, e.g. 2026/2027.");
				return false;
			}
			if (dtpEnd->Value.Date <= dtpStart->Value.Date) { SetupWarn("The end date must be after the start date."); return false; }
			if (dtpRegClose->Value.Date < dtpRegOpen->Value.Date) {
				SetupWarn("Registration must close on or after the day it opens.");
				return false;
			}
			return true;
		}

		MySqlCommand^ WithParams(String^ sql) {
			MySqlCommand^ cmd = gcnew MySqlCommand(sql);
			cmd->Parameters->AddWithValue("@name", txtSemName->Text->Trim());
			cmd->Parameters->AddWithValue("@year", txtAcadYear->Text->Trim());
			cmd->Parameters->AddWithValue("@start", dtpStart->Value.Date);
			cmd->Parameters->AddWithValue("@end", dtpEnd->Value.Date);
			cmd->Parameters->AddWithValue("@open", dtpRegOpen->Value.Date);
			cmd->Parameters->AddWithValue("@close", dtpRegClose->Value.Date);
			cmd->Parameters->AddWithValue("@current", chkCurrent->Checked);
			cmd->Parameters->AddWithValue("@id", selectedId);
			return cmd;
		}

		// Only one semester can be current, so the old one is cleared in the same transaction.
		void Save(String^ sql) {
			System::Collections::Generic::List<MySqlCommand^>^ commands = gcnew System::Collections::Generic::List<MySqlCommand^>();
			if (chkCurrent->Checked) commands->Add(gcnew MySqlCommand("UPDATE semester SET isCurrent = 0"));
			commands->Add(WithParams(sql));
			Db::ExecuteAll(commands);
		}

	private: System::Void btnAdd_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!CheckInput()) return;
		try {
			Save("INSERT INTO semester (name, academicYear, startDate, endDate, regOpenDate, regCloseDate, isCurrent) "
				"VALUES (@name, @year, @start, @end, @open, @close, @current)");
			SetupInfo("Semester added.");
			LoadGrid();
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedId == 0) { SetupWarn("Click a semester in the table first."); return; }
		if (!CheckInput()) return;
		try {
			Save("UPDATE semester SET name = @name, academicYear = @year, startDate = @start, endDate = @end, "
				"regOpenDate = @open, regCloseDate = @close, isCurrent = @current WHERE semesterId = @id");
			SetupInfo("Semester updated.");
			LoadGrid();
		}
		catch (Exception^ ex) { ShowDbError(ex, ""); }
	}
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedId == 0) { SetupWarn("Click a semester in the table first."); return; }
		if (!SetupConfirm("Delete " + txtSemName->Text + " " + txtAcadYear->Text + "?")) return;
		try {
			Db::Execute(WithParams("DELETE FROM semester WHERE semesterId = @id"));
			SetupInfo("Semester deleted.");
			LoadGrid();
		}
		catch (Exception^ ex) {
			ShowDbError(ex, "This semester has course offerings, fees or academic standing records, so it cannot be deleted.");
		}
	}
	private: System::Void dgvList_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) return;
		DataGridViewRow^ row = dgvList->Rows[e->RowIndex];
		selectedId = Convert::ToInt32(row->Cells["SemesterID"]->Value);
		txtSemName->Text = CellText(row, "Name");
		txtAcadYear->Text = CellText(row, "AcademicYear");
		dtpStart->Value = Convert::ToDateTime(row->Cells["Starts"]->Value);
		dtpEnd->Value = Convert::ToDateTime(row->Cells["Ends"]->Value);
		dtpRegOpen->Value = Convert::ToDateTime(row->Cells["RegOpens"]->Value);
		dtpRegClose->Value = Convert::ToDateTime(row->Cells["RegCloses"]->Value);
		chkCurrent->Checked = CellText(row, "Current")->Equals("Yes");
	}
	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	private: System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
		ClearFields();
	}
	};
}
