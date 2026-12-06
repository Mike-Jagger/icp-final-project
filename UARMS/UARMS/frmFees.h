#pragma once

namespace UARMS {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for frmFees
	/// </summary>
	public ref class frmFees : public System::Windows::Forms::Form
	{
	public:
		frmFees(void)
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
		~frmFees()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ lblStudent;
	private: System::Windows::Forms::Label^ lblBalance;
	private: System::Windows::Forms::Label^ lblClearance;
	private: System::Windows::Forms::ComboBox^ cboStudent;

	private: System::Windows::Forms::GroupBox^ grpFee;
	private: System::Windows::Forms::Label^ lblDescription;
	private: System::Windows::Forms::TextBox^ txtDescription;
	private: System::Windows::Forms::Label^ lblAmountDue;
	private: System::Windows::Forms::TextBox^ txtAmountDue;
	private: System::Windows::Forms::Button^ btnDeleteFee;
	private: System::Windows::Forms::Button^ btnUpdateFee;
	private: System::Windows::Forms::Button^ btnAddFee;
	private: System::Windows::Forms::DataGridView^ dgvFees;

	private: System::Windows::Forms::GroupBox^ grpPayment;
	private: System::Windows::Forms::Button^ btnRecordPayment;





	private: System::Windows::Forms::Label^ lblMethod;

	private: System::Windows::Forms::TextBox^ txtAmountPaid;

	private: System::Windows::Forms::Label^ lblAmountPaid;
	private: System::Windows::Forms::ComboBox^ cboMethod;
	private: System::Windows::Forms::Label^ lblReceipt;
	private: System::Windows::Forms::Button^ btnDeletePayment;

	private: System::Windows::Forms::TextBox^ txtReceipt;
	private: System::Windows::Forms::DataGridView^ dgvPayments;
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
			this->lblBalance = (gcnew System::Windows::Forms::Label());
			this->lblClearance = (gcnew System::Windows::Forms::Label());
			this->cboStudent = (gcnew System::Windows::Forms::ComboBox());
			this->grpFee = (gcnew System::Windows::Forms::GroupBox());
			this->lblDescription = (gcnew System::Windows::Forms::Label());
			this->txtDescription = (gcnew System::Windows::Forms::TextBox());
			this->lblAmountDue = (gcnew System::Windows::Forms::Label());
			this->txtAmountDue = (gcnew System::Windows::Forms::TextBox());
			this->btnAddFee = (gcnew System::Windows::Forms::Button());
			this->btnUpdateFee = (gcnew System::Windows::Forms::Button());
			this->btnDeleteFee = (gcnew System::Windows::Forms::Button());
			this->dgvFees = (gcnew System::Windows::Forms::DataGridView());
			this->grpPayment = (gcnew System::Windows::Forms::GroupBox());
			this->btnRecordPayment = (gcnew System::Windows::Forms::Button());
			this->lblMethod = (gcnew System::Windows::Forms::Label());
			this->txtAmountPaid = (gcnew System::Windows::Forms::TextBox());
			this->lblAmountPaid = (gcnew System::Windows::Forms::Label());
			this->cboMethod = (gcnew System::Windows::Forms::ComboBox());
			this->lblReceipt = (gcnew System::Windows::Forms::Label());
			this->txtReceipt = (gcnew System::Windows::Forms::TextBox());
			this->btnDeletePayment = (gcnew System::Windows::Forms::Button());
			this->dgvPayments = (gcnew System::Windows::Forms::DataGridView());
			this->btnClose = (gcnew System::Windows::Forms::Button());
			this->grpFee->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFees))->BeginInit();
			this->grpPayment->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvPayments))->BeginInit();
			this->SuspendLayout();
			// 
			// lblStudent
			// 
			this->lblStudent->AutoSize = true;
			this->lblStudent->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblStudent->Location = System::Drawing::Point(65, 24);
			this->lblStudent->Name = L"lblStudent";
			this->lblStudent->Size = System::Drawing::Size(86, 25);
			this->lblStudent->TabIndex = 0;
			this->lblStudent->Text = L"Student:";
			// 
			// lblBalance
			// 
			this->lblBalance->AutoSize = true;
			this->lblBalance->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblBalance->Location = System::Drawing::Point(65, 62);
			this->lblBalance->Name = L"lblBalance";
			this->lblBalance->Size = System::Drawing::Size(238, 25);
			this->lblBalance->TabIndex = 1;
			this->lblBalance->Text = L"Outstanding balance:  -";
			// 
			// lblClearance
			// 
			this->lblClearance->AutoSize = true;
			this->lblClearance->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblClearance->Location = System::Drawing::Point(65, 97);
			this->lblClearance->Name = L"lblClearance";
			this->lblClearance->Size = System::Drawing::Size(238, 25);
			this->lblClearance->TabIndex = 2;
			this->lblClearance->Text = L"Financial clearance:    -";
			this->lblClearance->Click += gcnew System::EventHandler(this, &frmFees::lblClearance_Click);
			// 
			// cboStudent
			// 
			this->cboStudent->FormattingEnabled = true;
			this->cboStudent->Location = System::Drawing::Point(167, 25);
			this->cboStudent->Name = L"cboStudent";
			this->cboStudent->Size = System::Drawing::Size(403, 24);
			this->cboStudent->TabIndex = 3;
			// 
			// grpFee
			// 
			this->grpFee->Controls->Add(this->btnDeleteFee);
			this->grpFee->Controls->Add(this->btnUpdateFee);
			this->grpFee->Controls->Add(this->btnAddFee);
			this->grpFee->Controls->Add(this->txtAmountDue);
			this->grpFee->Controls->Add(this->lblAmountDue);
			this->grpFee->Controls->Add(this->txtDescription);
			this->grpFee->Controls->Add(this->lblDescription);
			this->grpFee->Location = System::Drawing::Point(621, 24);
			this->grpFee->Name = L"grpFee";
			this->grpFee->Size = System::Drawing::Size(495, 200);
			this->grpFee->TabIndex = 4;
			this->grpFee->TabStop = false;
			this->grpFee->Text = L"Fee (bill)";
			// 
			// lblDescription
			// 
			this->lblDescription->AutoSize = true;
			this->lblDescription->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblDescription->Location = System::Drawing::Point(7, 32);
			this->lblDescription->Name = L"lblDescription";
			this->lblDescription->Size = System::Drawing::Size(115, 25);
			this->lblDescription->TabIndex = 5;
			this->lblDescription->Text = L"Description:";
			// 
			// txtDescription
			// 
			this->txtDescription->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtDescription->Location = System::Drawing::Point(128, 32);
			this->txtDescription->Name = L"txtDescription";
			this->txtDescription->Size = System::Drawing::Size(300, 30);
			this->txtDescription->TabIndex = 6;
			// 
			// lblAmountDue
			// 
			this->lblAmountDue->AutoSize = true;
			this->lblAmountDue->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblAmountDue->Location = System::Drawing::Point(6, 77);
			this->lblAmountDue->Name = L"lblAmountDue";
			this->lblAmountDue->Size = System::Drawing::Size(186, 25);
			this->lblAmountDue->TabIndex = 7;
			this->lblAmountDue->Text = L"Amount due (GHS):";
			// 
			// txtAmountDue
			// 
			this->txtAmountDue->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtAmountDue->Location = System::Drawing::Point(198, 77);
			this->txtAmountDue->Name = L"txtAmountDue";
			this->txtAmountDue->Size = System::Drawing::Size(230, 30);
			this->txtAmountDue->TabIndex = 8;
			// 
			// btnAddFee
			// 
			this->btnAddFee->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnAddFee->Location = System::Drawing::Point(17, 152);
			this->btnAddFee->Name = L"btnAddFee";
			this->btnAddFee->Size = System::Drawing::Size(105, 36);
			this->btnAddFee->TabIndex = 9;
			this->btnAddFee->Text = L"Add Fee";
			this->btnAddFee->UseVisualStyleBackColor = true;
			// 
			// btnUpdateFee
			// 
			this->btnUpdateFee->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnUpdateFee->Location = System::Drawing::Point(164, 152);
			this->btnUpdateFee->Name = L"btnUpdateFee";
			this->btnUpdateFee->Size = System::Drawing::Size(148, 36);
			this->btnUpdateFee->TabIndex = 10;
			this->btnUpdateFee->Text = L"Update Fee";
			this->btnUpdateFee->UseVisualStyleBackColor = true;
			// 
			// btnDeleteFee
			// 
			this->btnDeleteFee->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnDeleteFee->Location = System::Drawing::Point(353, 152);
			this->btnDeleteFee->Name = L"btnDeleteFee";
			this->btnDeleteFee->Size = System::Drawing::Size(128, 36);
			this->btnDeleteFee->TabIndex = 11;
			this->btnDeleteFee->Text = L"Delete Fee";
			this->btnDeleteFee->UseVisualStyleBackColor = true;
			// 
			// dgvFees
			// 
			this->dgvFees->AllowUserToAddRows = false;
			this->dgvFees->AllowUserToDeleteRows = false;
			this->dgvFees->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvFees->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvFees->Location = System::Drawing::Point(146, 247);
			this->dgvFees->MultiSelect = false;
			this->dgvFees->Name = L"dgvFees";
			this->dgvFees->ReadOnly = true;
			this->dgvFees->RowHeadersWidth = 51;
			this->dgvFees->RowTemplate->Height = 24;
			this->dgvFees->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvFees->Size = System::Drawing::Size(837, 145);
			this->dgvFees->TabIndex = 5;
			// 
			// grpPayment
			// 
			this->grpPayment->Controls->Add(this->btnDeletePayment);
			this->grpPayment->Controls->Add(this->txtReceipt);
			this->grpPayment->Controls->Add(this->lblReceipt);
			this->grpPayment->Controls->Add(this->cboMethod);
			this->grpPayment->Controls->Add(this->btnRecordPayment);
			this->grpPayment->Controls->Add(this->lblMethod);
			this->grpPayment->Controls->Add(this->txtAmountPaid);
			this->grpPayment->Controls->Add(this->lblAmountPaid);
			this->grpPayment->Location = System::Drawing::Point(146, 421);
			this->grpPayment->Name = L"grpPayment";
			this->grpPayment->Size = System::Drawing::Size(500, 232);
			this->grpPayment->TabIndex = 12;
			this->grpPayment->TabStop = false;
			this->grpPayment->Text = L"Payment for the selected fee";
			// 
			// btnRecordPayment
			// 
			this->btnRecordPayment->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.8F, System::Drawing::FontStyle::Regular,
				System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
			this->btnRecordPayment->Location = System::Drawing::Point(12, 174);
			this->btnRecordPayment->Name = L"btnRecordPayment";
			this->btnRecordPayment->Size = System::Drawing::Size(163, 36);
			this->btnRecordPayment->TabIndex = 9;
			this->btnRecordPayment->Text = L"Record Payment";
			this->btnRecordPayment->UseVisualStyleBackColor = true;
			// 
			// lblMethod
			// 
			this->lblMethod->AutoSize = true;
			this->lblMethod->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblMethod->Location = System::Drawing::Point(7, 77);
			this->lblMethod->Name = L"lblMethod";
			this->lblMethod->Size = System::Drawing::Size(84, 25);
			this->lblMethod->TabIndex = 7;
			this->lblMethod->Text = L"Method:";
			this->lblMethod->Click += gcnew System::EventHandler(this, &frmFees::label1_Click);
			// 
			// txtAmountPaid
			// 
			this->txtAmountPaid->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtAmountPaid->Location = System::Drawing::Point(200, 32);
			this->txtAmountPaid->Name = L"txtAmountPaid";
			this->txtAmountPaid->Size = System::Drawing::Size(228, 30);
			this->txtAmountPaid->TabIndex = 6;
			// 
			// lblAmountPaid
			// 
			this->lblAmountPaid->AutoSize = true;
			this->lblAmountPaid->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblAmountPaid->Location = System::Drawing::Point(7, 32);
			this->lblAmountPaid->Name = L"lblAmountPaid";
			this->lblAmountPaid->Size = System::Drawing::Size(190, 25);
			this->lblAmountPaid->TabIndex = 5;
			this->lblAmountPaid->Text = L"Amount paid (GHS):";
			// 
			// cboMethod
			// 
			this->cboMethod->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cboMethod->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cboMethod->FormattingEnabled = true;
			this->cboMethod->Location = System::Drawing::Point(97, 77);
			this->cboMethod->Name = L"cboMethod";
			this->cboMethod->Size = System::Drawing::Size(275, 33);
			this->cboMethod->TabIndex = 12;
			// 
			// lblReceipt
			// 
			this->lblReceipt->AutoSize = true;
			this->lblReceipt->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblReceipt->Location = System::Drawing::Point(7, 124);
			this->lblReceipt->Name = L"lblReceipt";
			this->lblReceipt->Size = System::Drawing::Size(113, 25);
			this->lblReceipt->TabIndex = 13;
			this->lblReceipt->Text = L"Receipt No:";
			// 
			// txtReceipt
			// 
			this->txtReceipt->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->txtReceipt->Location = System::Drawing::Point(126, 124);
			this->txtReceipt->Name = L"txtReceipt";
			this->txtReceipt->Size = System::Drawing::Size(228, 30);
			this->txtReceipt->TabIndex = 14;
			// 
			// btnDeletePayment
			// 
			this->btnDeletePayment->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.8F, System::Drawing::FontStyle::Regular,
				System::Drawing::GraphicsUnit::Point, static_cast<System::Byte>(0)));
			this->btnDeletePayment->Location = System::Drawing::Point(200, 174);
			this->btnDeletePayment->Name = L"btnDeletePayment";
			this->btnDeletePayment->Size = System::Drawing::Size(163, 36);
			this->btnDeletePayment->TabIndex = 15;
			this->btnDeletePayment->Text = L"Delete Payment";
			this->btnDeletePayment->UseVisualStyleBackColor = true;
			// 
			// dgvPayments
			// 
			this->dgvPayments->AllowUserToAddRows = false;
			this->dgvPayments->AllowUserToDeleteRows = false;
			this->dgvPayments->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dgvPayments->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvPayments->Location = System::Drawing::Point(146, 680);
			this->dgvPayments->MultiSelect = false;
			this->dgvPayments->Name = L"dgvPayments";
			this->dgvPayments->ReadOnly = true;
			this->dgvPayments->RowHeadersWidth = 51;
			this->dgvPayments->RowTemplate->Height = 24;
			this->dgvPayments->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dgvPayments->Size = System::Drawing::Size(837, 145);
			this->dgvPayments->TabIndex = 13;
			// 
			// btnClose
			// 
			this->btnClose->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnClose->Location = System::Drawing::Point(1011, 743);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = System::Drawing::Size(105, 36);
			this->btnClose->TabIndex = 12;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			// 
			// frmFees
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1158, 860);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->dgvPayments);
			this->Controls->Add(this->grpPayment);
			this->Controls->Add(this->dgvFees);
			this->Controls->Add(this->grpFee);
			this->Controls->Add(this->cboStudent);
			this->Controls->Add(this->lblClearance);
			this->Controls->Add(this->lblBalance);
			this->Controls->Add(this->lblStudent);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MinimizeBox = false;
			this->Name = L"frmFees";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Fees and Payments";
			this->grpFee->ResumeLayout(false);
			this->grpFee->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvFees))->EndInit();
			this->grpPayment->ResumeLayout(false);
			this->grpPayment->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvPayments))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void lblClearance_Click(System::Object^ sender, System::EventArgs^ e) {}
private: System::Void label1_Click(System::Object^ sender, System::EventArgs^ e) {}
};
}
