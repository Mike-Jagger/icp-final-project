#pragma once
#include "User.h"
#include "Theme.h"
#include "frmFees.h"
#include "frmRegistration.h"
#include "frmStanding.h"
#include "frmTranscript.h"
#include "frmGraduatingList.h"
#include "frmDepartments.h"
#include "frmProgrammes.h"
#include "frmCourses.h"
#include "frmSemesters.h"
#include "frmOfferings.h"
#include "frmStudents.h"
#include "frmFacultyRecords.h"
#include "frmAdminStaff.h"
#include "frmGrades.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for frmMain
	/// </summary>
	public ref class frmMain : public System::Windows::Forms::Form
	{
	public:
		frmMain(User^ user)
		{
			InitializeComponent();
			//
			//

			currentUser = user;
			ApplyRolePermissions();
			Theme::ApplyMain(this, menuStrip1, currentUser->FullName(), currentUser->RoleName());
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmMain()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::MenuStrip^ menuStrip1;
	protected:
	private: System::Windows::Forms::ToolStripMenuItem^ mnuStudent;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuMyCourses;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuMyFees;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuMyStanding;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuMyTranscript;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuFaculty;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuFacultyStanding;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuGradeEntry;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuGrades;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuAdministration;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuFees;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuRegistration;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuStanding;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuReports;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuTranscripts;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuGraduatingList;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuSystemSetup;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuSetupDepartments;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuSetupProgrammes;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuSetupCourses;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuSetupSemesters;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuSetupOfferings;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuSetupStudents;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuSetupFaculty;
	private: System::Windows::Forms::ToolStripMenuItem^ mnuSetupAdminStaff;
	private: System::Windows::Forms::ContextMenuStrip^ contextMenuStrip1;
	private: System::ComponentModel::IContainer^ components;

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>


#pragma region Windows Form Designer generated code

		User^ currentUser;

		// Role-based access
		void ApplyRolePermissions() {
			mnuStudent->Visible = currentUser->IsStudent();
			mnuFaculty->Visible = currentUser->IsFaculty();
			mnuAdministration->Visible = currentUser->IsAdmin();
			mnuReports->Visible = currentUser->IsAdmin();
			mnuSystemSetup->Visible = currentUser->IsAdmin();
			this->Text = "UARMS - " + currentUser->FullName() + " (" + currentUser->RoleName() + ")";
		}

		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(frmMain::typeid));
			this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
			this->mnuStudent = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuMyCourses = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuMyFees = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuMyStanding = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuMyTranscript = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuFaculty = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuGradeEntry = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuFacultyStanding = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuAdministration = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuFees = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuRegistration = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuGrades = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuStanding = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuReports = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuTranscripts = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuGraduatingList = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuSystemSetup = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuSetupDepartments = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuSetupProgrammes = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuSetupCourses = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuSetupSemesters = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuSetupOfferings = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuSetupStudents = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuSetupFaculty = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->mnuSetupAdminStaff = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->contextMenuStrip1 = (gcnew System::Windows::Forms::ContextMenuStrip(this->components));
			this->menuStrip1->SuspendLayout();
			this->SuspendLayout();
			// 
			// menuStrip1
			// 
			this->menuStrip1->ImageScalingSize = System::Drawing::Size(20, 20);
			this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(5) {
				this->mnuStudent, this->mnuFaculty,
					this->mnuAdministration, this->mnuReports, this->mnuSystemSetup
			});
			this->menuStrip1->Location = System::Drawing::Point(0, 0);
			this->menuStrip1->Name = L"menuStrip1";
			this->menuStrip1->Size = System::Drawing::Size(1100, 28);
			this->menuStrip1->TabIndex = 1;
			this->menuStrip1->Text = L"menuStrip1";
			// 
			// mnuStudent
			// 
			this->mnuStudent->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(4) {
				this->mnuMyCourses,
					this->mnuMyFees, this->mnuMyStanding, this->mnuMyTranscript
			});
			this->mnuStudent->Name = L"mnuStudent";
			this->mnuStudent->Size = System::Drawing::Size(74, 24);
			this->mnuStudent->Text = L"Student";
			// 
			// mnuMyCourses
			// 
			this->mnuMyCourses->Name = L"mnuMyCourses";
			this->mnuMyCourses->Size = System::Drawing::Size(257, 26);
			this->mnuMyCourses->Text = L"Register or Drop Courses";
			this->mnuMyCourses->Click += gcnew System::EventHandler(this, &frmMain::mnuMyCourses_Click);
			// 
			// mnuMyFees
			// 
			this->mnuMyFees->Name = L"mnuMyFees";
			this->mnuMyFees->Size = System::Drawing::Size(257, 26);
			this->mnuMyFees->Text = L"My Fees and Clearance";
			this->mnuMyFees->Click += gcnew System::EventHandler(this, &frmMain::mnuMyFees_Click);
			// 
			// mnuMyStanding
			// 
			this->mnuMyStanding->Name = L"mnuMyStanding";
			this->mnuMyStanding->Size = System::Drawing::Size(257, 26);
			this->mnuMyStanding->Text = L"My Academic Standing";
			this->mnuMyStanding->Click += gcnew System::EventHandler(this, &frmMain::mnuMyStanding_Click);
			// 
			// mnuMyTranscript
			// 
			this->mnuMyTranscript->Name = L"mnuMyTranscript";
			this->mnuMyTranscript->Size = System::Drawing::Size(257, 26);
			this->mnuMyTranscript->Text = L"My Transcript";
			this->mnuMyTranscript->Click += gcnew System::EventHandler(this, &frmMain::mnuMyTranscript_Click);
			// 
			// mnuFaculty
			// 
			this->mnuFaculty->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
				this->mnuGradeEntry,
					this->mnuFacultyStanding
			});
			this->mnuFaculty->Name = L"mnuFaculty";
			this->mnuFaculty->Size = System::Drawing::Size(68, 24);
			this->mnuFaculty->Text = L"Faculty";
			// 
			// mnuGradeEntry
			// 
			this->mnuGradeEntry->Name = L"mnuGradeEntry";
			this->mnuGradeEntry->Size = System::Drawing::Size(270, 26);
			this->mnuGradeEntry->Text = L"Enter Grades";
			this->mnuGradeEntry->Click += gcnew System::EventHandler(this, &frmMain::mnuGradeEntry_Click);
			// 
			// mnuFacultyStanding
			// 
			this->mnuFacultyStanding->Name = L"mnuFacultyStanding";
			this->mnuFacultyStanding->Size = System::Drawing::Size(270, 26);
			this->mnuFacultyStanding->Text = L"Academic Standing Report";
			this->mnuFacultyStanding->Click += gcnew System::EventHandler(this, &frmMain::mnuFacultyStanding_Click);
			// 
			// mnuAdministration
			// 
			this->mnuAdministration->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(4) {
				this->mnuFees,
					this->mnuRegistration, this->mnuGrades, this->mnuStanding
			});
			this->mnuAdministration->Name = L"mnuAdministration";
			this->mnuAdministration->Size = System::Drawing::Size(121, 24);
			this->mnuAdministration->Text = L"Administration";
			// 
			// mnuFees
			// 
			this->mnuFees->Name = L"mnuFees";
			this->mnuFees->Size = System::Drawing::Size(276, 26);
			this->mnuFees->Text = L"Fees and Payments";
			this->mnuFees->Click += gcnew System::EventHandler(this, &frmMain::mnuFees_Click);
			// 
			// mnuRegistration
			// 
			this->mnuRegistration->Name = L"mnuRegistration";
			this->mnuRegistration->Size = System::Drawing::Size(276, 26);
			this->mnuRegistration->Text = L"Student Course Registration";
			this->mnuRegistration->Click += gcnew System::EventHandler(this, &frmMain::mnuRegistration_Click);
			// 
			// mnuGrades
			// 
			this->mnuGrades->Name = L"mnuGrades";
			this->mnuGrades->Size = System::Drawing::Size(276, 26);
			this->mnuGrades->Text = L"Grades";
			this->mnuGrades->Click += gcnew System::EventHandler(this, &frmMain::mnuGrades_Click);
			// 
			// mnuStanding
			// 
			this->mnuStanding->Name = L"mnuStanding";
			this->mnuStanding->Size = System::Drawing::Size(276, 26);
			this->mnuStanding->Text = L"Academic Standing";
			this->mnuStanding->Click += gcnew System::EventHandler(this, &frmMain::mnuStanding_Click);
			// 
			// mnuReports
			// 
			this->mnuReports->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
				this->mnuTranscripts,
					this->mnuGraduatingList
			});
			this->mnuReports->Name = L"mnuReports";
			this->mnuReports->Size = System::Drawing::Size(74, 24);
			this->mnuReports->Text = L"Reports";
			// 
			// mnuTranscripts
			// 
			this->mnuTranscripts->Name = L"mnuTranscripts";
			this->mnuTranscripts->Size = System::Drawing::Size(224, 26);
			this->mnuTranscripts->Text = L"Transcripts";
			this->mnuTranscripts->Click += gcnew System::EventHandler(this, &frmMain::mnuTranscripts_Click);
			// 
			// mnuGraduatingList
			// 
			this->mnuGraduatingList->Name = L"mnuGraduatingList";
			this->mnuGraduatingList->Size = System::Drawing::Size(224, 26);
			this->mnuGraduatingList->Text = L"Graduating List";
			this->mnuGraduatingList->Click += gcnew System::EventHandler(this, &frmMain::mnuGraduatingList_Click);
			// 
			// mnuSystemSetup
			// 
			this->mnuSystemSetup->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(8) {
				this->mnuSetupDepartments,
					this->mnuSetupProgrammes, this->mnuSetupCourses, this->mnuSetupSemesters, this->mnuSetupOfferings, this->mnuSetupStudents, this->mnuSetupFaculty,
					this->mnuSetupAdminStaff
			});
			this->mnuSystemSetup->Name = L"mnuSystemSetup";
			this->mnuSystemSetup->Size = System::Drawing::Size(112, 24);
			this->mnuSystemSetup->Text = L"System Setup";
			// 
			// mnuSetupDepartments
			// 
			this->mnuSetupDepartments->Name = L"mnuSetupDepartments";
			this->mnuSetupDepartments->Size = System::Drawing::Size(202, 26);
			this->mnuSetupDepartments->Text = L"Departments";
			this->mnuSetupDepartments->Click += gcnew System::EventHandler(this, &frmMain::mnuSetupDepartments_Click);
			// 
			// mnuSetupProgrammes
			// 
			this->mnuSetupProgrammes->Name = L"mnuSetupProgrammes";
			this->mnuSetupProgrammes->Size = System::Drawing::Size(202, 26);
			this->mnuSetupProgrammes->Text = L"Programmes";
			this->mnuSetupProgrammes->Click += gcnew System::EventHandler(this, &frmMain::mnuSetupProgrammes_Click);
			// 
			// mnuSetupCourses
			// 
			this->mnuSetupCourses->Name = L"mnuSetupCourses";
			this->mnuSetupCourses->Size = System::Drawing::Size(202, 26);
			this->mnuSetupCourses->Text = L"Courses";
			this->mnuSetupCourses->Click += gcnew System::EventHandler(this, &frmMain::mnuSetupCourses_Click);
			// 
			// mnuSetupSemesters
			// 
			this->mnuSetupSemesters->Name = L"mnuSetupSemesters";
			this->mnuSetupSemesters->Size = System::Drawing::Size(202, 26);
			this->mnuSetupSemesters->Text = L"Semesters";
			this->mnuSetupSemesters->Click += gcnew System::EventHandler(this, &frmMain::mnuSetupSemesters_Click);
			// 
			// mnuSetupOfferings
			// 
			this->mnuSetupOfferings->Name = L"mnuSetupOfferings";
			this->mnuSetupOfferings->Size = System::Drawing::Size(202, 26);
			this->mnuSetupOfferings->Text = L"Course Offerings";
			this->mnuSetupOfferings->Click += gcnew System::EventHandler(this, &frmMain::mnuSetupOfferings_Click);
			// 
			// mnuSetupStudents
			// 
			this->mnuSetupStudents->Name = L"mnuSetupStudents";
			this->mnuSetupStudents->Size = System::Drawing::Size(202, 26);
			this->mnuSetupStudents->Text = L"Students";
			this->mnuSetupStudents->Click += gcnew System::EventHandler(this, &frmMain::mnuSetupStudents_Click);
			// 
			// mnuSetupFaculty
			// 
			this->mnuSetupFaculty->Name = L"mnuSetupFaculty";
			this->mnuSetupFaculty->Size = System::Drawing::Size(202, 26);
			this->mnuSetupFaculty->Text = L"Faculty";
			this->mnuSetupFaculty->Click += gcnew System::EventHandler(this, &frmMain::mnuSetupFaculty_Click);
			// 
			// mnuSetupAdminStaff
			// 
			this->mnuSetupAdminStaff->Name = L"mnuSetupAdminStaff";
			this->mnuSetupAdminStaff->Size = System::Drawing::Size(202, 26);
			this->mnuSetupAdminStaff->Text = L"Admin Staff";
			this->mnuSetupAdminStaff->Click += gcnew System::EventHandler(this, &frmMain::mnuSetupAdminStaff_Click);
			// 
			// contextMenuStrip1
			// 
			this->contextMenuStrip1->ImageScalingSize = System::Drawing::Size(20, 20);
			this->contextMenuStrip1->Name = L"contextMenuStrip1";
			this->contextMenuStrip1->Size = System::Drawing::Size(61, 4);
			// 
			// frmMain
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::SystemColors::Control;
			this->ClientSize = System::Drawing::Size(1100, 700);
			this->Controls->Add(this->menuStrip1);
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->IsMdiContainer = true;
			this->MainMenuStrip = this->menuStrip1;
			this->Name = L"frmMain";
			this->Text = L"UARMS ";
			this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &frmMain::frmMain_FormClosing);
			this->menuStrip1->ResumeLayout(false);
			this->menuStrip1->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void frmMain_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e) {
		if (MessageBox::Show("Do you want to exit?", "Confirm Exit", MessageBoxButtons::YesNo,
			MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::No) {
			e->Cancel = true;
		}
	}
	private: System::Void mnuFees_Click(System::Object^ sender, System::EventArgs^ e) {
		frmFees^ frm = gcnew frmFees(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuMyFees_Click(System::Object^ sender, System::EventArgs^ e) {
		frmFees^ frm = gcnew frmFees(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuMyCourses_Click(System::Object^ sender, System::EventArgs^ e) {
		frmRegistration^ frm = gcnew frmRegistration(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuRegistration_Click(System::Object^ sender, System::EventArgs^ e) {
		frmRegistration^ frm = gcnew frmRegistration(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuMyStanding_Click(System::Object^ sender, System::EventArgs^ e) {
		frmStanding^ frm = gcnew frmStanding(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuFacultyStanding_Click(System::Object^ sender, System::EventArgs^ e) {
		frmStanding^ frm = gcnew frmStanding(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuStanding_Click(System::Object^ sender, System::EventArgs^ e) {
		frmStanding^ frm = gcnew frmStanding(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuMyTranscript_Click(System::Object^ sender, System::EventArgs^ e) {
		frmTranscript^ frm = gcnew frmTranscript(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuTranscripts_Click(System::Object^ sender, System::EventArgs^ e) {
		frmTranscript^ frm = gcnew frmTranscript(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuGraduatingList_Click(System::Object^ sender, System::EventArgs^ e) {
		frmGraduatingList^ frm = gcnew frmGraduatingList(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuSetupDepartments_Click(System::Object^ sender, System::EventArgs^ e) {
		frmDepartments^ frm = gcnew frmDepartments(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuSetupProgrammes_Click(System::Object^ sender, System::EventArgs^ e) {
		frmProgrammes^ frm = gcnew frmProgrammes(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuSetupCourses_Click(System::Object^ sender, System::EventArgs^ e) {
		frmCourses^ frm = gcnew frmCourses(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuSetupSemesters_Click(System::Object^ sender, System::EventArgs^ e) {
		frmSemesters^ frm = gcnew frmSemesters(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuSetupOfferings_Click(System::Object^ sender, System::EventArgs^ e) {
		frmOfferings^ frm = gcnew frmOfferings(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuSetupStudents_Click(System::Object^ sender, System::EventArgs^ e) {
		frmStudents^ frm = gcnew frmStudents(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuSetupFaculty_Click(System::Object^ sender, System::EventArgs^ e) {
		frmFacultyRecords^ frm = gcnew frmFacultyRecords(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuSetupAdminStaff_Click(System::Object^ sender, System::EventArgs^ e) {
		frmAdminStaff^ frm = gcnew frmAdminStaff(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuGradeEntry_Click(System::Object^ sender, System::EventArgs^ e) {
		frmGrades^ frm = gcnew frmGrades(currentUser);
		frm->ShowDialog();
	}
	private: System::Void mnuGrades_Click(System::Object^ sender, System::EventArgs^ e) {
		frmGrades^ frm = gcnew frmGrades(currentUser);
		frm->ShowDialog();
	}
	};
}
