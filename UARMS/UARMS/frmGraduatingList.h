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
	using namespace System::Collections::Generic;

	/// <summary>
	/// Summary for frmGraduatingList
	/// </summary>
	public ref class frmGraduatingList : public System::Windows::Forms::Form
	{
	public:
		frmGraduatingList(User^ user)
		{
			InitializeComponent();
			Theme::ApplyDialog(this, "Students who qualify to graduate, with CGPA and class");
			//
			//TODO: Add the constructor code here
			//
			currentUser = user;
			lastResult = nullptr;
			SetupForm();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmGraduatingList()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblProgramme;
	private: System::Windows::Forms::ComboBox^ cboProgramme;

	private: System::Windows::Forms::CheckBox^ chkShowAll;
	private: System::Windows::Forms::Button^ btnGenerate;
	private: System::Windows::Forms::Label^ lblSummary;
	private: System::Windows::Forms::DataGridView^ dgvList;
	private: System::Windows::Forms::Button^ btnExport;
	private: System::Windows::Forms::Button^ btnClose;




	protected:

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code

		User^ currentUser;
		DataTable^ lastResult;   // kept for Export

		void ShowError(Exception^ ex) {
			MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		void SetupForm() {
			btnGenerate->Enabled = currentUser->IsAdmin();   // admin-only report
			try {
				DataTable^ programmes = Db::GetTable("SELECT programmeId, programmeName FROM programme ORDER BY programmeName");
				DataRow^ all = programmes->NewRow();
				all["programmeId"] = 0;
				all["programmeName"] = gcnew String("All programmes");
				programmes->Rows->InsertAt(all, 0);
				BindCombo(cboProgramme, programmes, "programmeName", "programmeId");
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		// studentId -> row numbers of that student's rows in the table
		Dictionary<String^, List<int>^>^ GroupRowsByStudent(DataTable^ dt) {
			Dictionary<String^, List<int>^>^ groups = gcnew Dictionary<String^, List<int>^>();
			for (int i = 0; i < dt->Rows->Count; i++) {
				String^ studentId = dt->Rows[i]["studentId"]->ToString();
				if (!groups->ContainsKey(studentId)) groups->Add(studentId, gcnew List<int>());
				groups[studentId]->Add(i);
			}
			return groups;
		}

		MySqlCommand^ ProgrammeCommand(String^ sql, int programmeId) {
			MySqlCommand^ cmd = gcnew MySqlCommand(sql);
			cmd->Parameters->AddWithValue("@prog", programmeId);
			return cmd;
		}

		void Generate() {
			int programmeId = Convert::ToInt32(cboProgramme->SelectedValue);
			StandingRules rules = LoadStandingRules();

			// 1. Active students (with each programme's required credits)
			DataTable^ students = Db::GetTable(ProgrammeCommand(
				"SELECT s.studentId, CONCAT(p.firstName, ' ', p.lastName) AS name, pr.programmeName, pr.requiredCredits "
				"FROM student s JOIN person p ON p.personId = s.personId "
				"JOIN programme pr ON pr.programmeId = s.programmeId "
				"WHERE s.status = 'ACTIVE' AND (@prog = 0 OR s.programmeId = @prog) ORDER BY s.studentId", programmeId));

			// 2. All their graded courses, in one query
			DataTable^ graded = Db::GetTable(ProgrammeCommand(
				"SELECT r.studentId, c.creditHours, g.score FROM registration r "
				"JOIN student s ON s.studentId = r.studentId "
				"JOIN course_offering o ON o.offeringId = r.offeringId "
				"JOIN course c ON c.courseCode = o.courseCode "
				"JOIN grade g ON g.registrationId = r.registrationId "
				"WHERE r.status <> 'DROPPED' AND s.status = 'ACTIVE' AND (@prog = 0 OR s.programmeId = @prog)", programmeId));

			// 3. All their fees, in one query
			DataTable^ fees = Db::GetTable(ProgrammeCommand(
				"SELECT v.studentId, v.feeId, v.amountDue, v.amountPaid FROM v_fee_status v "
				"JOIN student s ON s.studentId = v.studentId "
				"WHERE s.status = 'ACTIVE' AND (@prog = 0 OR s.programmeId = @prog)", programmeId));

			Dictionary<String^, List<int>^>^ gradedByStudent = GroupRowsByStudent(graded);
			Dictionary<String^, List<int>^>^ feesByStudent = GroupRowsByStudent(fees);

			DataTable^ result = gcnew DataTable();
			result->Columns->Add("StudentID", String::typeid);
			result->Columns->Add("Name", String::typeid);
			result->Columns->Add("Programme", String::typeid);
			result->Columns->Add("Credits", Int32::typeid);
			result->Columns->Add("CGPA", Double::typeid);
			result->Columns->Add("Class", String::typeid);
			result->Columns->Add("Status", String::typeid);
			result->Columns->Add("SortOrder", Int32::typeid);

			int qualifiedCount = 0;
			for each (DataRow ^ st in students->Rows) {
				String^ studentId = st["studentId"]->ToString();

				// Results -> AcademicStanding; fees -> Fee
				std::vector<CourseResult> results;
				if (gradedByStudent->ContainsKey(studentId)) {
					for each (int i in gradedByStudent[studentId]) results.push_back(MakeResult(graded->Rows[i]));
				}
				std::vector<Fee> studentFees;
				if (feesByStudent->ContainsKey(studentId)) {
					for each (int i in feesByStudent[studentId]) {
						DataRow^ f = fees->Rows[i];
						studentFees.push_back(Fee(Convert::ToInt32(f["feeId"]), ToStd(studentId),
							Convert::ToDouble(f["amountDue"]), Convert::ToDouble(f["amountPaid"])));
					}
				}

				double cgpa = AcademicStanding::calculateGPA(results);
				int earned = AcademicStanding::creditsEarned(results);
				int requiredCredits = Convert::ToInt32(st["requiredCredits"]);

				List<String^>^ reasons = gcnew List<String^>();
				if (earned < requiredCredits) reasons->Add(String::Format("credits {0}/{1}", earned, requiredCredits));
				if (results.empty() || cgpa < rules.graduationMinCgpa) reasons->Add("CGPA below minimum");
				if (!Fee::isStudentCleared(studentFees)) reasons->Add("fees outstanding");

				bool qualified = reasons->Count == 0;
				if (qualified) qualifiedCount++;
				if (!qualified && !chkShowAll->Checked) continue;

				DataRow^ newRow = result->NewRow();
				newRow["StudentID"] = studentId;
				newRow["Name"] = st["name"];
				newRow["Programme"] = st["programmeName"];
				newRow["Credits"] = earned;
				newRow["CGPA"] = Math::Round(cgpa, 2);
				if (qualified) {
					newRow["Class"] = ToNet(AcademicStanding::classifyDegree(cgpa, rules));
					newRow["Status"] = gcnew String("Qualified");
					newRow["SortOrder"] = 0;
				}
				else {
					newRow["Class"] = gcnew String("-");
					newRow["Status"] = "Not qualified: " + String::Join("; ", reasons->ToArray());
					newRow["SortOrder"] = 1;
				}
				result->Rows->Add(newRow);
			}

			result->DefaultView->Sort = "SortOrder ASC, CGPA DESC";   // qualified first, best CGPA first
			lastResult = result;
			dgvList->DataSource = result->DefaultView;
			if (dgvList->Columns->Contains("SortOrder")) dgvList->Columns["SortOrder"]->Visible = false;
			if (dgvList->Columns->Contains("CGPA")) dgvList->Columns["CGPA"]->DefaultCellStyle->Format = "0.00";
			lblSummary->Text = String::Format("{0} of {1} active student(s) qualify to graduate.",
				qualifiedCount, students->Rows->Count);
		}

		String^ Csv(Object^ value) {
			return "\"" + value->ToString()->Replace("\"", "\"\"") + "\"";
		}

		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->lblProgramme = (gcnew System::Windows::Forms::Label());
			this->cboProgramme = (gcnew System::Windows::Forms::ComboBox());
			this->chkShowAll = (gcnew System::Windows::Forms::CheckBox());
			this->btnGenerate = (gcnew System::Windows::Forms::Button());
			this->lblSummary = (gcnew System::Windows::Forms::Label());
			this->dgvList = (gcnew System::Windows::Forms::DataGridView());
			this->btnExport = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvList))->BeginInit();
			this->SuspendLayout();
			// 
			// lblProgramme
			// 
			this->lblProgramme->AutoSize = true;
			this->lblProgramme->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblProgramme->Location = System::Drawing::Point(32, 26);
			this->lblProgramme->Name = L"lblProgramme";
			this->lblProgramme->Size = System::Drawing::Size(119, 25);
			this->lblProgramme->TabIndex = 0;
			this->lblProgramme->Text = L"Programme:";
			// 
			// cboProgramme
			// 
			this->cboProgramme->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboProgramme->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboProgramme->FormattingEnabled = true;
			this->cboProgramme->Location = System::Drawing::Point(150, 22);
			this->cboProgramme->Name = L"cboProgramme";
			this->cboProgramme->Size = System::Drawing::Size(420, 33);
			this->cboProgramme->TabIndex = 1;
			// 
			// chkShowAll
			// 
			this->chkShowAll->AutoSize = true;
			this->chkShowAll->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->chkShowAll->Location = System::Drawing::Point(32, 72);
			this->chkShowAll->Name = L"chkShowAll";
			this->chkShowAll->Size = System::Drawing::Size(455, 26);
			this->chkShowAll->TabIndex = 2;
			this->chkShowAll->Text = L"Also show students who do not qualify (with reasons)";
			this->chkShowAll->UseVisualStyleBackColor = true;
			// 
			// btnGenerate
			// 
			this->btnGenerate->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnGenerate->Location = System::Drawing::Point(770, 18);
			this->btnGenerate->Name = L"btnGenerate";
			this->btnGenerate->Size = System::Drawing::Size(180, 40);
			this->btnGenerate->TabIndex = 3;
			this->btnGenerate->Text = L"Generate List";
			this->btnGenerate->UseVisualStyleBackColor = true;
			this->btnGenerate->Click += gcnew System::EventHandler(this, &frmGraduatingList::btnGenerate_Click);
			// 
			// lblSummary
			// 
			this->lblSummary->AutoSize = true;
			this->lblSummary->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSummary->Location = System::Drawing::Point(32, 112);
			this->lblSummary->Name = L"lblSummary";
			this->lblSummary->Size = System::Drawing::Size(15, 20);
			this->lblSummary->TabIndex = 4;
			this->lblSummary->Text = L"-";
			// 
			// dgvList
			// 
			this->dgvList->AllowUserToAddRows = false;
			this->dgvList->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvList->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvList->Location = System::Drawing::Point(32, 146);
			this->dgvList->Name = L"dgvList";
			this->dgvList->ReadOnly = true;
			this->dgvList->RowHeadersWidth = 51;
			this->dgvList->RowTemplate->Height = 24;
			this->dgvList->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvList->Size = System::Drawing::Size(918, 380);
			this->dgvList->TabIndex = 5;
			// 
			// btnExport
			// 
			this->btnExport->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnExport->Location = System::Drawing::Point(32, 542);
			this->btnExport->Name = L"btnExport";
			this->btnExport->Size = System::Drawing::Size(240, 40);
			this->btnExport->TabIndex = 6;
			this->btnExport->Text = L"Export to CSV (Excel)";
			this->btnExport->UseVisualStyleBackColor = true;
			this->btnExport->Click += gcnew System::EventHandler(this, &frmGraduatingList::btnExport_Click);
			// 
			// btnClose
			// 
			this->btnClose->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClose->Location = System::Drawing::Point(830, 542);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(120, 40);
			this->btnClose->TabIndex = 7;
			this->btnClose->Text = L"Close";
			this->btnClose->Click += gcnew System::EventHandler(this, &frmGraduatingList::btnClose_Click);
			// 
			// frmGraduatingList
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(982, 606);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnExport);
			this->Controls->Add(this->dgvList);
			this->Controls->Add(this->lblSummary);
			this->Controls->Add(this->btnGenerate);
			this->Controls->Add(this->chkShowAll);
			this->Controls->Add(this->cboProgramme);
			this->Controls->Add(this->lblProgramme);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->Name = L"frmGraduatingList";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Graduating List";
			this->Load += gcnew System::EventHandler(this, &frmGraduatingList::frmGraduatingList_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvList))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void frmGraduatingList_Load(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void btnGenerate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (cboProgramme->SelectedValue == nullptr) return;
		try { Generate(); }
		catch (Exception^ ex) { ShowError(ex); }
	}
	private: System::Void btnExport_Click(System::Object^ sender, System::EventArgs^ e) {
		if (lastResult == nullptr || lastResult->Rows->Count == 0) { MessageBox::Show("Generate the list first."); return; }
		SaveFileDialog^ dlg = gcnew SaveFileDialog();
		dlg->Filter = "CSV file (*.csv)|*.csv";
		dlg->FileName = "Graduating_List.csv";
		if (dlg->ShowDialog() != System::Windows::Forms::DialogResult::OK) return;

		System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();
		sb->AppendLine("StudentID,Name,Programme,CreditsEarned,CGPA,Class,Status");
		for each (DataRowView ^ v in lastResult->DefaultView) {
			sb->AppendLine(String::Format("{0},{1},{2},{3},{4:0.00},{5},{6}",
				Csv(v["StudentID"]), Csv(v["Name"]), Csv(v["Programme"]), v["Credits"], v["CGPA"],
				Csv(v["Class"]), Csv(v["Status"])));
		}
		try {
			System::IO::File::WriteAllText(dlg->FileName, sb->ToString());
			MessageBox::Show("Saved to " + dlg->FileName);
		}
		catch (Exception^ ex) { ShowError(ex); }
	}
	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
