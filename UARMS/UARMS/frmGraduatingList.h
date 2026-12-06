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
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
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
			this->lblProgramme->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblProgramme->Location = System::Drawing::Point(53, 44);
			this->lblProgramme->Name = L"lblProgramme";
			this->lblProgramme->Size = System::Drawing::Size(119, 25);
			this->lblProgramme->TabIndex = 0;
			this->lblProgramme->Text = L"Programme:";
			// 
			// cboProgramme
			// 
			this->cboProgramme->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboProgramme->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboProgramme->FormattingEnabled = true;
			this->cboProgramme->Location = System::Drawing::Point(178, 44);
			this->cboProgramme->Name = L"cboProgramme";
			this->cboProgramme->Size = System::Drawing::Size(335, 33);
			this->cboProgramme->TabIndex = 1;
			// 
			// chkShowAll
			// 
			this->chkShowAll->AutoSize = true;
			this->chkShowAll->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->chkShowAll->Location = System::Drawing::Point(58, 104);
			this->chkShowAll->Name = L"chkShowAll";
			this->chkShowAll->Size = System::Drawing::Size(455, 26);
			this->chkShowAll->TabIndex = 2;
			this->chkShowAll->Text = L"Also show students who do not qualify (with reasons)";
			this->chkShowAll->UseVisualStyleBackColor = true;
			// 
			// btnGenerate
			// 
			this->btnGenerate->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnGenerate->Location = System::Drawing::Point(554, 44);
			this->btnGenerate->Name = L"btnGenerate";
			this->btnGenerate->Size = System::Drawing::Size(143, 34);
			this->btnGenerate->TabIndex = 3;
			this->btnGenerate->Text = L"Generate List";
			this->btnGenerate->UseVisualStyleBackColor = true;
			// 
			// lblSummary
			// 
			this->lblSummary->AutoSize = true;
			this->lblSummary->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSummary->Location = System::Drawing::Point(54, 152);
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
			this->dgvList->Location = System::Drawing::Point(58, 184);
			this->dgvList->Name = L"dgvList";
			this->dgvList->ReadOnly = true;
			this->dgvList->RowHeadersWidth = 51;
			this->dgvList->RowTemplate->Height = 24;
			this->dgvList->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvList->Size = System::Drawing::Size(639, 294);
			this->dgvList->TabIndex = 5;
			// 
			// btnExport
			// 
			this->btnExport->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnExport->Location = System::Drawing::Point(58, 519);
			this->btnExport->Name = L"btnExport";
			this->btnExport->Size = System::Drawing::Size(196, 34);
			this->btnExport->TabIndex = 6;
			this->btnExport->Text = L"Export to CSV (Excel)";
			this->btnExport->UseVisualStyleBackColor = true;
			// 
			// btnClose
			// 
			this->btnClose->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClose->Location = System::Drawing::Point(554, 519);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(143, 34);
			this->btnClose->TabIndex = 7;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			// 
			// frmGraduatingList
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(982, 603);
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
};
}
