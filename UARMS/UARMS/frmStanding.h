#pragma once
#include "AcademicService.h"

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Summary for frmStanding
	/// </summary>
	public ref class frmStanding : public System::Windows::Forms::Form
	{
	public:
		frmStanding(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmStanding()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblStudent;
	private: System::Windows::Forms::Label^ lblSemester;

	private: System::Windows::Forms::ComboBox^ cboStudent;
	private: System::Windows::Forms::ComboBox^ cboSemester;
	private: System::Windows::Forms::Button^ btnCalculate;
	private: System::Windows::Forms::Button^ btnCalculateAll;
	private: System::Windows::Forms::TextBox^ txtResult;
	private: System::Windows::Forms::Label^ lblFilter;
	private: System::Windows::Forms::ComboBox^ cboFilter;
	private: System::Windows::Forms::Button^ btnShowReport;
	private: System::Windows::Forms::DataGridView^ dgvStanding;

	private: System::Windows::Forms::Button^ btnClose;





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
			this->cboStudent = (gcnew System::Windows::Forms::ComboBox());
			this->cboSemester = (gcnew System::Windows::Forms::ComboBox());
			this->btnCalculate = (gcnew System::Windows::Forms::Button());
			this->btnCalculateAll = (gcnew System::Windows::Forms::Button());
			this->txtResult = (gcnew System::Windows::Forms::TextBox());
			this->lblFilter = (gcnew System::Windows::Forms::Label());
			this->cboFilter = (gcnew System::Windows::Forms::ComboBox());
			this->btnShowReport = (gcnew System::Windows::Forms::Button());
			this->dgvStanding = (gcnew System::Windows::Forms::DataGridView());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStanding))->BeginInit();
			this->SuspendLayout();
			// 
			// lblStudent
			// 
			this->lblStudent->AutoSize = true;
			this->lblStudent->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblStudent->Location = System::Drawing::Point(45, 40);
			this->lblStudent->Name = L"lblStudent";
			this->lblStudent->Size = System::Drawing::Size(86, 25);
			this->lblStudent->TabIndex = 0;
			this->lblStudent->Text = L"Student:";
			// 
			// lblSemester
			// 
			this->lblSemester->AutoSize = true;
			this->lblSemester->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSemester->Location = System::Drawing::Point(45, 89);
			this->lblSemester->Name = L"lblSemester";
			this->lblSemester->Size = System::Drawing::Size(102, 25);
			this->lblSemester->TabIndex = 1;
			this->lblSemester->Text = L"Semester:";
			// 
			// cboStudent
			// 
			this->cboStudent->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboStudent->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboStudent->FormattingEnabled = true;
			this->cboStudent->Location = System::Drawing::Point(153, 40);
			this->cboStudent->Name = L"cboStudent";
			this->cboStudent->Size = System::Drawing::Size(350, 33);
			this->cboStudent->TabIndex = 2;
			// 
			// cboSemester
			// 
			this->cboSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboSemester->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboSemester->FormattingEnabled = true;
			this->cboSemester->Location = System::Drawing::Point(153, 89);
			this->cboSemester->Name = L"cboSemester";
			this->cboSemester->Size = System::Drawing::Size(350, 33);
			this->cboSemester->TabIndex = 3;
			// 
			// btnCalculate
			// 
			this->btnCalculate->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnCalculate->Location = System::Drawing::Point(50, 159);
			this->btnCalculate->Name = L"btnCalculate";
			this->btnCalculate->Size = System::Drawing::Size(221, 43);
			this->btnCalculate->TabIndex = 4;
			this->btnCalculate->Text = L"Calculate for Student";
			this->btnCalculate->UseVisualStyleBackColor = true;
			// 
			// btnCalculateAll
			// 
			this->btnCalculateAll->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnCalculateAll->Location = System::Drawing::Point(296, 159);
			this->btnCalculateAll->Name = L"btnCalculateAll";
			this->btnCalculateAll->Size = System::Drawing::Size(239, 43);
			this->btnCalculateAll->TabIndex = 5;
			this->btnCalculateAll->Text = L"Calculate for All Students";
			this->btnCalculateAll->UseVisualStyleBackColor = true;
			// 
			// txtResult
			// 
			this->txtResult->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtResult->Location = System::Drawing::Point(55, 242);
			this->txtResult->Multiline = true;
			this->txtResult->Name = L"txtResult";
			this->txtResult->ReadOnly = true;
			this->txtResult->Size = System::Drawing::Size(600, 130);
			this->txtResult->TabIndex = 6;
			// 
			// lblFilter
			// 
			this->lblFilter->AutoSize = true;
			this->lblFilter->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblFilter->Location = System::Drawing::Point(50, 402);
			this->lblFilter->Name = L"lblFilter";
			this->lblFilter->Size = System::Drawing::Size(68, 25);
			this->lblFilter->TabIndex = 7;
			this->lblFilter->Text = L"Show:";
			// 
			// cboFilter
			// 
			this->cboFilter->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboFilter->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboFilter->FormattingEnabled = true;
			this->cboFilter->Location = System::Drawing::Point(124, 402);
			this->cboFilter->Name = L"cboFilter";
			this->cboFilter->Size = System::Drawing::Size(350, 33);
			this->cboFilter->TabIndex = 8;
			// 
			// btnShowReport
			// 
			this->btnShowReport->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnShowReport->Location = System::Drawing::Point(510, 396);
			this->btnShowReport->Name = L"btnShowReport";
			this->btnShowReport->Size = System::Drawing::Size(170, 43);
			this->btnShowReport->TabIndex = 9;
			this->btnShowReport->Text = L"Show Report";
			this->btnShowReport->UseVisualStyleBackColor = true;
			this->btnShowReport->Click += gcnew System::EventHandler(this, &frmStanding::btnShowReport_Click);
			// 
			// dgvStanding
			// 
			this->dgvStanding->AllowUserToAddRows = false;
			this->dgvStanding->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvStanding->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvStanding->Location = System::Drawing::Point(50, 475);
			this->dgvStanding->Name = L"dgvStanding";
			this->dgvStanding->RowHeadersWidth = 51;
			this->dgvStanding->RowTemplate->Height = 24;
			this->dgvStanding->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvStanding->Size = System::Drawing::Size(723, 146);
			this->dgvStanding->TabIndex = 10;
			// 
			// btnClose
			// 
			this->btnClose->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClose->Location = System::Drawing::Point(779, 529);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(125, 43);
			this->btnClose->TabIndex = 11;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			// 
			// frmStanding
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(932, 633);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->dgvStanding);
			this->Controls->Add(this->btnShowReport);
			this->Controls->Add(this->cboFilter);
			this->Controls->Add(this->lblFilter);
			this->Controls->Add(this->txtResult);
			this->Controls->Add(this->btnCalculateAll);
			this->Controls->Add(this->btnCalculate);
			this->Controls->Add(this->cboSemester);
			this->Controls->Add(this->cboStudent);
			this->Controls->Add(this->lblSemester);
			this->Controls->Add(this->lblStudent);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->Name = L"frmStanding";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Academic Standing";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvStanding))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void btnShowReport_Click(System::Object^ sender, System::EventArgs^ e) {}
};
}
