#pragma once

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for frmTranscript
	/// </summary>
	public ref class frmTranscript : public System::Windows::Forms::Form
	{
	public:
		frmTranscript(void)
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
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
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
			this->lblStudent->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblStudent->Location = System::Drawing::Point(49, 32);
			this->lblStudent->Name = L"lblStudent";
			this->lblStudent->Size = System::Drawing::Size(86, 25);
			this->lblStudent->TabIndex = 0;
			this->lblStudent->Text = L"Student:";
			// 
			// cboStudent
			// 
			this->cboStudent->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboStudent->FormattingEnabled = true;
			this->cboStudent->Location = System::Drawing::Point(141, 32);
			this->cboStudent->Name = L"cboStudent";
			this->cboStudent->Size = System::Drawing::Size(350, 24);
			this->cboStudent->TabIndex = 1;
			// 
			// btnGenerate
			// 
			this->btnGenerate->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnGenerate->Location = System::Drawing::Point(545, 26);
			this->btnGenerate->Name = L"btnGenerate";
			this->btnGenerate->Size = System::Drawing::Size(209, 37);
			this->btnGenerate->TabIndex = 2;
			this->btnGenerate->Text = L"Generate Transcript";
			this->btnGenerate->UseVisualStyleBackColor = true;
			// 
			// txtTranscript
			// 
			this->txtTranscript->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtTranscript->Location = System::Drawing::Point(30, 69);
			this->txtTranscript->Multiline = true;
			this->txtTranscript->Name = L"txtTranscript";
			this->txtTranscript->ReadOnly = true;
			this->txtTranscript->ScrollBars = System::Windows::Forms::ScrollBars::Both;
			this->txtTranscript->Size = System::Drawing::Size(840, 540);
			this->txtTranscript->TabIndex = 3;
			this->txtTranscript->WordWrap = false;
			this->txtTranscript->TextChanged += gcnew System::EventHandler(this, &frmTranscript::txtTranscript_TextChanged);
			// 
			// btnSave
			// 
			this->btnSave->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnSave->Location = System::Drawing::Point(54, 624);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(170, 37);
			this->btnSave->TabIndex = 4;
			this->btnSave->Text = L"Save as .txt";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmTranscript::button1_Click);
			// 
			// btnPrint
			// 
			this->btnPrint->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnPrint->Location = System::Drawing::Point(253, 624);
			this->btnPrint->Name = L"btnPrint";
			this->btnPrint->Size = System::Drawing::Size(202, 37);
			this->btnPrint->TabIndex = 5;
			this->btnPrint->Text = L"Print / Save as PDF";
			this->btnPrint->UseVisualStyleBackColor = true;
			// 
			// btnClose
			// 
			this->btnClose->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClose->Location = System::Drawing::Point(714, 624);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(156, 37);
			this->btnClose->TabIndex = 6;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			// 
			// frmTranscript
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(882, 673);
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
};
}
