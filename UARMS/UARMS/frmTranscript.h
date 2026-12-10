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
	/// Summary for frmTranscript
	/// </summary>
	public ref class frmTranscript : public System::Windows::Forms::Form
	{
	public:
		frmTranscript(User^ user)
		{
			InitializeComponent();
			Theme::ApplyDialog(this, "Full academic record by semester");
			//
			//TODO: Add the constructor code here
			//
			currentUser = user;
			printIndex = 0;
			SetupForm();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmTranscript()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblStudent;
	private: System::Windows::Forms::ComboBox^ cboStudent;
	private: System::Windows::Forms::Button^ btnGenerate;
	private: System::Windows::Forms::TextBox^ txtTranscript;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::Button^ btnPrint;
	private: System::Windows::Forms::Button^ btnClose;


	protected:

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		User^ currentUser;
		array<String^>^ printLines;   // lines still to print
		int printIndex;

		void ShowError(Exception^ ex) {
			MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		}

		String^ SelectedStudentId() {
			if (cboStudent->SelectedValue == nullptr) return "";
			return cboStudent->SelectedValue->ToString();
		}

		void SetupForm() {
			cboStudent->Enabled = currentUser->IsAdmin();
			if (currentUser->IsStudent()) this->Text = "My Transcript";
			try {
				BindCombo(cboStudent, GetStudentList(currentUser), "label", "studentId");
				if (currentUser->IsStudent()) txtTranscript->Text = BuildTranscript(SelectedStudentId());
			}
			catch (Exception^ ex) { ShowError(ex); }
		}

		// Semester footer: semester GPA from this semester's courses, CGPA from all courses so far.
		void AppendSemesterTotals(System::Text::StringBuilder^ sb,
			const std::vector<CourseResult>& semesterResults,
			const std::vector<CourseResult>& allResults) {
			sb->AppendLine(gcnew String(L'-', 70));
			sb->AppendLine(String::Format("Semester: {0} credits, GPA {1:0.00}     Cumulative: {2} credits earned, CGPA {3:0.00}",
				AcademicStanding::creditsAttempted(semesterResults), AcademicStanding::calculateGPA(semesterResults),
				AcademicStanding::creditsEarned(allResults), AcademicStanding::calculateGPA(allResults)));
		}

		String^ BuildTranscript(String^ studentId) {
			MySqlCommand^ infoCmd = gcnew MySqlCommand(
				"SELECT s.studentId, p.firstName, p.lastName, pr.programmeName, d.departmentName, s.admissionYear, s.status "
				"FROM student s JOIN person p ON p.personId = s.personId "
				"JOIN programme pr ON pr.programmeId = s.programmeId "
				"JOIN department d ON d.departmentId = pr.departmentId "
				"WHERE s.studentId = @id");
			infoCmd->Parameters->AddWithValue("@id", studentId);
			DataTable^ info = Db::GetTable(infoCmd);
			if (info->Rows->Count == 0) return "Student not found.";
			DataRow^ st = info->Rows[0];

			StandingRules rules = LoadStandingRules();
			DataTable^ rows = GetGradedCourses(studentId);
			String^ doubleLine = gcnew String(L'=', 70);
			String^ singleLine = gcnew String(L'-', 70);
			System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();

			// Header
			sb->AppendLine(doubleLine);
			sb->AppendLine("                         ASHESI UNIVERSITY");
			sb->AppendLine("                        ACADEMIC TRANSCRIPT");
			sb->AppendLine(doubleLine);
			sb->AppendLine(String::Format("Name:        {0} {1}", st["firstName"], st["lastName"]));
			sb->AppendLine(String::Format("Student ID:  {0}", st["studentId"]));
			sb->AppendLine(String::Format("Programme:   {0}", st["programmeName"]));
			sb->AppendLine(String::Format("Department:  {0}", st["departmentName"]));
			sb->AppendLine(String::Format("Admitted:    {0}        Status: {1}", st["admissionYear"], st["status"]));

			// Courses, grouped by semester (rows are ordered by semester start date)
			std::vector<CourseResult> semesterResults;
			std::vector<CourseResult> allResults;
			int currentSemester = -1;

			for each (DataRow ^ row in rows->Rows) {
				int semesterId = Convert::ToInt32(row["semesterId"]);
				if (semesterId != currentSemester) {
					if (currentSemester != -1) AppendSemesterTotals(sb, semesterResults, allResults);
					semesterResults.clear();
					currentSemester = semesterId;
					sb->AppendLine();
					sb->AppendLine(String::Format("{0} {1}", row["semesterName"], row["academicYear"])->ToUpper());
					sb->AppendLine(singleLine);
					sb->AppendLine(String::Format("{0,-9} {1,-34} {2,6} {3,6} {4,-5} {5,5}",
						"Code", "Course title", "Credit", "Score", "Grade", "GP"));
					sb->AppendLine(singleLine);
				}

				double score = Convert::ToDouble(row["score"]);
				CourseResult result = MakeResult(row);
				semesterResults.push_back(result);
				allResults.push_back(result);

				String^ title = row["title"]->ToString();
				if (title->Length > 34) title = title->Substring(0, 31) + "...";
				sb->AppendLine(String::Format("{0,-9} {1,-34} {2,6} {3,6:0.0} {4,-5} {5,5:0.00}",
					row["courseCode"], title, result.creditHours, score, LetterFor(score), result.gradePoint));
			}

			if (currentSemester != -1) {
				AppendSemesterTotals(sb, semesterResults, allResults);
			}
			else {
				sb->AppendLine();
				sb->AppendLine("No graded courses yet.");
			}

			// Summary
			double cgpa = AcademicStanding::calculateGPA(allResults);
			String^ standing = "Good standing";
			if (!allResults.empty() && cgpa < rules.probationBelowCgpa) standing = "Academic probation";

			sb->AppendLine();
			sb->AppendLine(doubleLine);
			sb->AppendLine(String::Format("Credits attempted: {0}     Credits earned: {1}",
				AcademicStanding::creditsAttempted(allResults), AcademicStanding::creditsEarned(allResults)));
			sb->AppendLine(String::Format("CUMULATIVE GPA:    {0:0.00}", cgpa));
			sb->AppendLine("Academic standing: " + standing);
			sb->AppendLine("Class on current CGPA: " + ToNet(AcademicStanding::classifyDegree(cgpa, rules)));
			sb->AppendLine(doubleLine);
			sb->AppendLine(String::Format("Generated {0:dd MMM yyyy HH:mm} by {1}", DateTime::Now, currentUser->FullName()));
			sb->AppendLine("Only graded courses are listed. Courses in progress appear once graded.");
			return sb->ToString();
		}

		// Draws the transcript lines page by page (used by Print).
		void PrintTranscriptPage(System::Object^ sender, System::Drawing::Printing::PrintPageEventArgs^ e) {
			System::Drawing::Font^ font = gcnew System::Drawing::Font("Courier New", 9);
			float lineHeight = font->GetHeight(e->Graphics);
			float y = (float)e->MarginBounds.Top;
			while (printIndex < printLines->Length && y + lineHeight <= e->MarginBounds.Bottom) {
				e->Graphics->DrawString(printLines[printIndex], font, Brushes::Black, (float)e->MarginBounds.Left, y);
				y += lineHeight;
				printIndex++;
			}
			e->HasMorePages = printIndex < printLines->Length;
		}

		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->lblStudent = (gcnew System::Windows::Forms::Label());
			this->cboStudent = (gcnew System::Windows::Forms::ComboBox());
			this->btnGenerate = (gcnew System::Windows::Forms::Button());
			this->txtTranscript = (gcnew System::Windows::Forms::TextBox());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnPrint = (gcnew System::Windows::Forms::Button());
			this->btnClose = (gcnew System::Windows::Forms::Button());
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
			// cboStudent
			// 
			this->cboStudent->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboStudent->FormattingEnabled = true;
			this->cboStudent->Location = System::Drawing::Point(128, 22);
			this->cboStudent->Name = L"cboStudent";
			this->cboStudent->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboStudent->Size = System::Drawing::Size(420, 33);
			this->cboStudent->TabIndex = 1;
			// 
			// btnGenerate
			// 
			this->btnGenerate->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnGenerate->Location = System::Drawing::Point(640, 18);
			this->btnGenerate->Name = L"btnGenerate";
			this->btnGenerate->Size = System::Drawing::Size(210, 40);
			this->btnGenerate->TabIndex = 2;
			this->btnGenerate->Text = L"Generate Transcript";
			this->btnGenerate->UseVisualStyleBackColor = true;
			this->btnGenerate->Click += gcnew System::EventHandler(this, &frmTranscript::btnGenerate_Click);
			// 
			// txtTranscript
			// 
			this->txtTranscript->Font = (gcnew System::Drawing::Font(L"Consolas", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtTranscript->Location = System::Drawing::Point(32, 78);
			this->txtTranscript->Multiline = true;
			this->txtTranscript->Name = L"txtTranscript";
			this->txtTranscript->ReadOnly = true;
			this->txtTranscript->ScrollBars = System::Windows::Forms::ScrollBars::Both;
			this->txtTranscript->Size = System::Drawing::Size(818, 520);
			this->txtTranscript->TabIndex = 3;
			this->txtTranscript->WordWrap = false;
			this->txtTranscript->TextChanged += gcnew System::EventHandler(this, &frmTranscript::txtTranscript_TextChanged);
			// 
			// btnSave
			// 
			this->btnSave->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnSave->Location = System::Drawing::Point(32, 614);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(160, 40);
			this->btnSave->TabIndex = 4;
			this->btnSave->Text = L"Save as .txt";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmTranscript::btnSave_Click);
			// 
			// btnPrint
			// 
			this->btnPrint->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnPrint->Location = System::Drawing::Point(204, 614);
			this->btnPrint->Name = L"btnPrint";
			this->btnPrint->Size = System::Drawing::Size(210, 40);
			this->btnPrint->TabIndex = 5;
			this->btnPrint->Text = L"Print / Save as PDF";
			this->btnPrint->UseVisualStyleBackColor = true;
			this->btnPrint->Click += gcnew System::EventHandler(this, &frmTranscript::btnPrint_Click);
			// 
			// btnClose
			// 
			this->btnClose->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClose->Location = System::Drawing::Point(730, 614);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(120, 40);
			this->btnClose->TabIndex = 6;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			this->btnClose->Click += gcnew System::EventHandler(this, &frmTranscript::btnClose_Click);
			// 
			// frmTranscript
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(882, 678);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnPrint);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->txtTranscript);
			this->Controls->Add(this->btnGenerate);
			this->Controls->Add(this->cboStudent);
			this->Controls->Add(this->lblStudent);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->Name = L"frmTranscript";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Transcript";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void txtTranscript_TextChanged(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {}
	private: System::Void btnGenerate_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ studentId = SelectedStudentId();
		if (studentId->Length == 0) { MessageBox::Show("Choose a student."); return; }
		try { txtTranscript->Text = BuildTranscript(studentId); }
		catch (Exception^ ex) { ShowError(ex); }
	}
	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		if (txtTranscript->TextLength == 0) { MessageBox::Show("Generate a transcript first."); return; }
		SaveFileDialog^ dlg = gcnew SaveFileDialog();
		dlg->Filter = "Text file (*.txt)|*.txt";
		dlg->FileName = "Transcript_" + SelectedStudentId() + ".txt";
		if (dlg->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
			System::IO::File::WriteAllText(dlg->FileName, txtTranscript->Text);
			MessageBox::Show("Saved to " + dlg->FileName);
		}
	}
	private: System::Void btnPrint_Click(System::Object^ sender, System::EventArgs^ e) {
		if (txtTranscript->TextLength == 0) { MessageBox::Show("Generate a transcript first."); return; }
		printLines = txtTranscript->Lines;
		printIndex = 0;
		System::Drawing::Printing::PrintDocument^ doc = gcnew System::Drawing::Printing::PrintDocument();
		doc->DocumentName = "Transcript " + SelectedStudentId();
		doc->PrintPage += gcnew System::Drawing::Printing::PrintPageEventHandler(this, &frmTranscript::PrintTranscriptPage);
		PrintDialog^ dlg = gcnew PrintDialog();
		dlg->Document = doc;
		dlg->UseEXDialog = true;
		if (dlg->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
			doc->Print();
		}
	}
	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
