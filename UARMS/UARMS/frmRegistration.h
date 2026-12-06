#pragma once
#include "AcademicService.h"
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
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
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
			this->lblStudent->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblStudent->Location = System::Drawing::Point(49, 31);
			this->lblStudent->Name = L"lblStudent";
			this->lblStudent->Size = System::Drawing::Size(86, 25);
			this->lblStudent->TabIndex = 0;
			this->lblStudent->Text = L"Student:";
			// 
			// lblSemester
			// 
			this->lblSemester->AutoSize = true;
			this->lblSemester->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.2F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSemester->Location = System::Drawing::Point(50, 70);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->Size = System::Drawing::Size(108, 20);
			this->lblSemester->TabIndex = 1;
			this->lblSemester->Text = L"Semester: -";
			// 
			// lblClearance
			// 
			this->lblClearance->AutoSize = true;
			this->lblClearance->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.2F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblClearance->Location = System::Drawing::Point(50, 104);
			this->lblClearance->Name = L"lblClearance";
			this->lblClearance->Size = System::Drawing::Size(192, 20);
			this->lblClearance->TabIndex = 2;
			this->lblClearance->Text = L"Financial clearance: -";
			// 
			// lblAvailable
			// 
			this->lblAvailable->AutoSize = true;
			this->lblAvailable->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblAvailable->Location = System::Drawing::Point(49, 159);
			this->lblAvailable->Name = L"lblAvailable";
			this->lblAvailable->Size = System::Drawing::Size(286, 25);
			this->lblAvailable->TabIndex = 3;
			this->lblAvailable->Text = L"Available courses this semester";
			// 
			// cboStudent
			// 
			this->cboStudent->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboStudent->FormattingEnabled = true;
			this->cboStudent->Location = System::Drawing::Point(165, 31);
			this->cboStudent->Name = L"cboStudent";
			this->cboStudent->Size = System::Drawing::Size(350, 33);
			this->cboStudent->TabIndex = 4;
			this->cboStudent->SelectedIndexChanged += gcnew System::EventHandler(this, &frmRegistration::cboStudent_SelectedIndexChanged);
			// 
			// dgvOfferings
			// 
			this->dgvOfferings->AllowUserToAddRows = false;
			this->dgvOfferings->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvOfferings->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvOfferings->Location = System::Drawing::Point(54, 187);
			this->dgvOfferings->MultiSelect = false;
			this->dgvOfferings->Name = L"dgvOfferings";
			this->dgvOfferings->ReadOnly = true;
			this->dgvOfferings->RowHeadersWidth = 51;
			this->dgvOfferings->RowTemplate->Height = 24;
			this->dgvOfferings->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvOfferings->Size = System::Drawing::Size(676, 160);
			this->dgvOfferings->TabIndex = 5;
			// 
			// btnRegister
			// 
			this->btnRegister->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnRegister->Location = System::Drawing::Point(470, 353);
			this->btnRegister->Name = L"btnRegister";
			this->btnRegister->Size = System::Drawing::Size(260, 36);
			this->btnRegister->TabIndex = 6;
			this->btnRegister->Text = L"Register Selected Course";
			this->btnRegister->UseVisualStyleBackColor = true;
			// 
			// lblMine
			// 
			this->lblMine->AutoSize = true;
			this->lblMine->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblMine->Location = System::Drawing::Point(49, 400);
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
			this->dgvMyCourses->Location = System::Drawing::Point(54, 437);
			this->dgvMyCourses->MultiSelect = false;
			this->dgvMyCourses->Name = L"dgvMyCourses";
			this->dgvMyCourses->ReadOnly = true;
			this->dgvMyCourses->RowHeadersWidth = 51;
			this->dgvMyCourses->RowTemplate->Height = 24;
			this->dgvMyCourses->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvMyCourses->Size = System::Drawing::Size(676, 160);
			this->dgvMyCourses->TabIndex = 8;
			// 
			// btnDrop
			// 
			this->btnDrop->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnDrop->Location = System::Drawing::Point(470, 605);
			this->btnDrop->Name = L"btnDrop";
			this->btnDrop->Size = System::Drawing::Size(260, 36);
			this->btnDrop->TabIndex = 9;
			this->btnDrop->Text = L"Drop Selected Course";
			this->btnDrop->UseVisualStyleBackColor = true;
			// 
			// btnClose
			// 
			this->btnClose->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClose->Location = System::Drawing::Point(797, 643);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(158, 36);
			this->btnClose->TabIndex = 10;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			// 
			// frmRegistration
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(982, 691);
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
	private: System::Void cboStudent_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {}
};
}
