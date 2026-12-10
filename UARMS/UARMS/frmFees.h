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
	/// Summary for frmFees
	/// </summary>
	public ref class frmFees : public System::Windows::Forms::Form
	{
	public:
		frmFees(User^ user)
		{
			InitializeComponent();
			Theme::ApplyDialog(this, "Bills, payments and financial clearance");
			//
			//TODO: Add the constructor code here
			//
			currentUser = user;
			selectedFeeId = 0;
			selectedPaymentId = 0;
			loading = false;
			SetupForm();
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
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		User^ currentUser;
		int selectedFeeId;
		int selectedPaymentId;
	private: System::Windows::Forms::ComboBox^ cboSemester;

	private: System::Windows::Forms::Label^ lblSemester;
		   bool loading;   // true while ComboBoxes are being filled, so their events are ignored

		   void ShowError(Exception^ ex) {
			   MessageBox::Show(ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
		   }

		   void Warn(String^ message) {
			   MessageBox::Show(message, "Fees and Payments", MessageBoxButtons::OK, MessageBoxIcon::Warning);
		   }

		   void SetupForm() {
			   // Only admin staff may create, change or delete fees and payments.
			   bool isAdmin = currentUser->IsAdmin();
			   grpFee->Visible = isAdmin;
			   grpPayment->Visible = isAdmin;
			   cboStudent->Enabled = isAdmin;
			   if (currentUser->IsStudent()) this->Text = "My Fees and Financial Clearance";

			   cboMethod->Items->Clear();
			   cboMethod->Items->Add("Cash");
			   cboMethod->Items->Add("Mobile Money");
			   cboMethod->Items->Add("Bank Transfer");
			   cboMethod->Items->Add("Card");
			   cboMethod->SelectedIndex = 0;

			   try {
				   loading = true;
				   BindCombo(cboSemester, Db::GetTable(
					   "SELECT semesterId, CONCAT(name, ' ', academicYear) AS label FROM semester ORDER BY startDate DESC"),
					   "label", "semesterId");
				   BindCombo(cboStudent, GetStudentList(currentUser), "label", "studentId");
				   loading = false;
				   LoadFees();
			   }
			   catch (Exception^ ex) {
				   loading = false;
				   ShowError(ex);
			   }
		   }

		   String^ SelectedStudentId() {
			   if (cboStudent->SelectedValue == nullptr) return "";
			   return cboStudent->SelectedValue->ToString();
		   }

		   // Fills the fees grid and works out balance + clearance with the Fee class.
		   void LoadFees() {
			   selectedFeeId = 0;
			   selectedPaymentId = 0;
			   dgvPayments->DataSource = nullptr;
			   String^ studentId = SelectedStudentId();
			   if (studentId->Length == 0) return;

			   MySqlCommand^ cmd = gcnew MySqlCommand(
				   "SELECT v.feeId AS FeeID, CONCAT(s.name, ' ', s.academicYear) AS Semester, "
				   "v.description AS Description, v.amountDue AS AmountDue, v.amountPaid AS AmountPaid, "
				   "v.balance AS Balance, v.paymentStatus AS Status, v.semesterId AS SemesterID "
				   "FROM v_fee_status v JOIN semester s ON s.semesterId = v.semesterId "
				   "WHERE v.studentId = @id ORDER BY s.startDate DESC");
			   cmd->Parameters->AddWithValue("@id", studentId);
			   DataTable^ dt = Db::GetTable(cmd);
			   dgvFees->DataSource = dt;
			   if (dgvFees->Columns->Contains("SemesterID")) dgvFees->Columns["SemesterID"]->Visible = false;

			   // UML Fee: calculateBalance() and checkClearance()
			   std::vector<Fee> fees;
			   for each (DataRow ^ row in dt->Rows) {
				   fees.push_back(Fee(Convert::ToInt32(row["FeeID"]), ToStd(studentId),
					   Convert::ToDouble(row["AmountDue"]), Convert::ToDouble(row["AmountPaid"])));
			   }
			   lblBalance->Text = "Outstanding balance: GHS " + Money(Fee::totalBalance(fees));
			   if (Fee::isStudentCleared(fees)) {
				   lblClearance->Text = "Financial clearance: CLEARED";
				   lblClearance->ForeColor = Palette::Success();
			   }
			   else {
				   lblClearance->Text = "Financial clearance: NOT CLEARED (course registration is blocked)";
				   lblClearance->ForeColor = Palette::Danger();
			   }

			   txtDescription->Clear();
			   txtAmountDue->Clear();
			   txtAmountPaid->Clear();
			   txtReceipt->Clear();
		   }

		   void LoadPayments() {
			   selectedPaymentId = 0;
			   MySqlCommand^ cmd = gcnew MySqlCommand(
				   "SELECT paymentId AS PaymentID, paymentDate AS PaidOn, amountPaid AS Amount, "
				   "method AS Method, receiptNo AS ReceiptNo, recordedBy AS RecordedBy "
				   "FROM payment WHERE feeId = @fee ORDER BY paymentDate DESC");
			   cmd->Parameters->AddWithValue("@fee", selectedFeeId);
			   dgvPayments->DataSource = Db::GetTable(cmd);
		   }

		   // Reads the current due/paid of one fee into a Fee object.
		   Fee LoadFee(int feeId) {
			   MySqlCommand^ cmd = gcnew MySqlCommand(
				   "SELECT studentId, amountDue, amountPaid FROM v_fee_status WHERE feeId = @fee");
			   cmd->Parameters->AddWithValue("@fee", feeId);
			   DataTable^ dt = Db::GetTable(cmd);
			   if (dt->Rows->Count == 0) return Fee();
			   DataRow^ row = dt->Rows[0];
			   return Fee(feeId, ToStd(row["studentId"]->ToString()),
				   Convert::ToDouble(row["amountDue"]), Convert::ToDouble(row["amountPaid"]));
		   }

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
			   this->cboSemester = (gcnew System::Windows::Forms::ComboBox());
			   this->lblSemester = (gcnew System::Windows::Forms::Label());
			   this->btnDeleteFee = (gcnew System::Windows::Forms::Button());
			   this->btnUpdateFee = (gcnew System::Windows::Forms::Button());
			   this->btnAddFee = (gcnew System::Windows::Forms::Button());
			   this->txtAmountDue = (gcnew System::Windows::Forms::TextBox());
			   this->lblAmountDue = (gcnew System::Windows::Forms::Label());
			   this->txtDescription = (gcnew System::Windows::Forms::TextBox());
			   this->lblDescription = (gcnew System::Windows::Forms::Label());
			   this->dgvFees = (gcnew System::Windows::Forms::DataGridView());
			   this->grpPayment = (gcnew System::Windows::Forms::GroupBox());
			   this->btnDeletePayment = (gcnew System::Windows::Forms::Button());
			   this->txtReceipt = (gcnew System::Windows::Forms::TextBox());
			   this->lblReceipt = (gcnew System::Windows::Forms::Label());
			   this->cboMethod = (gcnew System::Windows::Forms::ComboBox());
			   this->btnRecordPayment = (gcnew System::Windows::Forms::Button());
			   this->lblMethod = (gcnew System::Windows::Forms::Label());
			   this->txtAmountPaid = (gcnew System::Windows::Forms::TextBox());
			   this->lblAmountPaid = (gcnew System::Windows::Forms::Label());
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
			   this->lblStudent->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->lblStudent->Location = System::Drawing::Point(32, 26);
			   this->lblStudent->Name = L"lblStudent";
			   this->lblStudent->Size = System::Drawing::Size(86, 25);
			   this->lblStudent->TabIndex = 0;
			   this->lblStudent->Text = L"Student:";
			   // 
			   // lblBalance
			   // 
			   this->lblBalance->AutoSize = true;
			   this->lblBalance->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->lblBalance->Location = System::Drawing::Point(32, 80);
			   this->lblBalance->Name = L"lblBalance";
			   this->lblBalance->Size = System::Drawing::Size(238, 25);
			   this->lblBalance->TabIndex = 1;
			   this->lblBalance->Text = L"Outstanding balance:  -";
			   // 
			   // lblClearance
			   // 
			   this->lblClearance->AutoSize = false;
			   this->lblClearance->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->lblClearance->Location = System::Drawing::Point(32, 116);
			   this->lblClearance->Name = L"lblClearance";
			   this->lblClearance->Size = System::Drawing::Size(560, 60);
			   this->lblClearance->TabIndex = 2;
			   this->lblClearance->Text = L"Financial clearance:    -";
			   this->lblClearance->Click += gcnew System::EventHandler(this, &frmFees::lblClearance_Click);
			   // 
			   // cboStudent
			   // 
			   this->cboStudent->FormattingEnabled = true;
			   this->cboStudent->Location = System::Drawing::Point(128, 22);
			   this->cboStudent->Name = L"cboStudent";
			   this->cboStudent->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->cboStudent->Size = System::Drawing::Size(440, 33);
			   this->cboStudent->TabIndex = 3;
			   this->cboStudent->SelectedIndexChanged += gcnew System::EventHandler(this, &frmFees::cboStudent_SelectedIndexChanged);
			   // 
			   // grpFee
			   // 
			   this->grpFee->Controls->Add(this->cboSemester);
			   this->grpFee->Controls->Add(this->lblSemester);
			   this->grpFee->Controls->Add(this->btnDeleteFee);
			   this->grpFee->Controls->Add(this->btnUpdateFee);
			   this->grpFee->Controls->Add(this->btnAddFee);
			   this->grpFee->Controls->Add(this->txtAmountDue);
			   this->grpFee->Controls->Add(this->lblAmountDue);
			   this->grpFee->Controls->Add(this->txtDescription);
			   this->grpFee->Controls->Add(this->lblDescription);
			   this->grpFee->Location = System::Drawing::Point(612, 14);
			   this->grpFee->Name = L"grpFee";
			   this->grpFee->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->grpFee->Size = System::Drawing::Size(514, 206);
			   this->grpFee->TabIndex = 4;
			   this->grpFee->TabStop = false;
			   this->grpFee->Text = L"Fee (bill)";
			   // 
			   // cboSemester
			   // 
			   this->cboSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			   this->cboSemester->FormattingEnabled = true;
			   this->cboSemester->Location = System::Drawing::Point(196, 34);
			   this->cboSemester->Name = L"cboSemester";
			   this->cboSemester->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->cboSemester->Size = System::Drawing::Size(300, 33);
			   this->cboSemester->TabIndex = 14;
			   // 
			   // lblSemester
			   // 
			   this->lblSemester->AutoSize = true;
			   this->lblSemester->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->lblSemester->Location = System::Drawing::Point(18, 38);
			   this->lblSemester->Name = L"lblSemester";
			   this->lblSemester->Size = System::Drawing::Size(102, 25);
			   this->lblSemester->TabIndex = 12;
			   this->lblSemester->Text = L"Semester:";
			   // 
			   // btnDeleteFee
			   // 
			   this->btnDeleteFee->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->btnDeleteFee->Location = System::Drawing::Point(342, 158);
			   this->btnDeleteFee->Name = L"btnDeleteFee";
			   this->btnDeleteFee->Size = System::Drawing::Size(154, 38);
			   this->btnDeleteFee->TabIndex = 11;
			   this->btnDeleteFee->Text = L"Delete Fee";
			   this->btnDeleteFee->UseVisualStyleBackColor = true;
			   this->btnDeleteFee->Click += gcnew System::EventHandler(this, &frmFees::btnDeleteFee_Click);
			   // 
			   // btnUpdateFee
			   // 
			   this->btnUpdateFee->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->btnUpdateFee->Location = System::Drawing::Point(180, 158);
			   this->btnUpdateFee->Name = L"btnUpdateFee";
			   this->btnUpdateFee->Size = System::Drawing::Size(150, 38);
			   this->btnUpdateFee->TabIndex = 10;
			   this->btnUpdateFee->Text = L"Update Fee";
			   this->btnUpdateFee->UseVisualStyleBackColor = true;
			   this->btnUpdateFee->Click += gcnew System::EventHandler(this, &frmFees::btnUpdateFee_Click);
			   // 
			   // btnAddFee
			   // 
			   this->btnAddFee->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->btnAddFee->Location = System::Drawing::Point(18, 158);
			   this->btnAddFee->Name = L"btnAddFee";
			   this->btnAddFee->Size = System::Drawing::Size(150, 38);
			   this->btnAddFee->TabIndex = 9;
			   this->btnAddFee->Text = L"Add Fee";
			   this->btnAddFee->UseVisualStyleBackColor = true;
			   this->btnAddFee->Click += gcnew System::EventHandler(this, &frmFees::btnAddFee_Click);
			   // 
			   // txtAmountDue
			   // 
			   this->txtAmountDue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->txtAmountDue->Location = System::Drawing::Point(196, 118);
			   this->txtAmountDue->Name = L"txtAmountDue";
			   this->txtAmountDue->Size = System::Drawing::Size(300, 32);
			   this->txtAmountDue->TabIndex = 8;
			   // 
			   // lblAmountDue
			   // 
			   this->lblAmountDue->AutoSize = true;
			   this->lblAmountDue->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->lblAmountDue->Location = System::Drawing::Point(18, 122);
			   this->lblAmountDue->Name = L"lblAmountDue";
			   this->lblAmountDue->Size = System::Drawing::Size(186, 25);
			   this->lblAmountDue->TabIndex = 7;
			   this->lblAmountDue->Text = L"Amount due (GHS):";
			   // 
			   // txtDescription
			   // 
			   this->txtDescription->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->txtDescription->Location = System::Drawing::Point(196, 76);
			   this->txtDescription->Name = L"txtDescription";
			   this->txtDescription->Size = System::Drawing::Size(300, 32);
			   this->txtDescription->TabIndex = 6;
			   // 
			   // lblDescription
			   // 
			   this->lblDescription->AutoSize = true;
			   this->lblDescription->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->lblDescription->Location = System::Drawing::Point(18, 80);
			   this->lblDescription->Name = L"lblDescription";
			   this->lblDescription->Size = System::Drawing::Size(115, 25);
			   this->lblDescription->TabIndex = 5;
			   this->lblDescription->Text = L"Description:";
			   // 
			   // dgvFees
			   // 
			   this->dgvFees->AllowUserToAddRows = false;
			   this->dgvFees->AllowUserToDeleteRows = false;
			   this->dgvFees->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			   this->dgvFees->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dgvFees->Location = System::Drawing::Point(32, 238);
			   this->dgvFees->MultiSelect = false;
			   this->dgvFees->Name = L"dgvFees";
			   this->dgvFees->ReadOnly = true;
			   this->dgvFees->RowHeadersWidth = 51;
			   this->dgvFees->RowTemplate->Height = 24;
			   this->dgvFees->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dgvFees->Size = System::Drawing::Size(1094, 180);
			   this->dgvFees->TabIndex = 5;
			   this->dgvFees->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmFees::dgvFees_CellClick);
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
			   this->grpPayment->Location = System::Drawing::Point(32, 436);
			   this->grpPayment->Name = L"grpPayment";
			   this->grpPayment->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.2F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->grpPayment->Size = System::Drawing::Size(514, 214);
			   this->grpPayment->TabIndex = 12;
			   this->grpPayment->TabStop = false;
			   this->grpPayment->Text = L"Payment for the selected fee";
			   // 
			   // btnDeletePayment
			   // 
			   this->btnDeletePayment->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->btnDeletePayment->Location = System::Drawing::Point(266, 162);
			   this->btnDeletePayment->Name = L"btnDeletePayment";
			   this->btnDeletePayment->Size = System::Drawing::Size(230, 38);
			   this->btnDeletePayment->TabIndex = 15;
			   this->btnDeletePayment->Text = L"Delete Payment";
			   this->btnDeletePayment->UseVisualStyleBackColor = true;
			   this->btnDeletePayment->Click += gcnew System::EventHandler(this, &frmFees::btnDeletePayment_Click);
			   // 
			   // txtReceipt
			   // 
			   this->txtReceipt->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->txtReceipt->Location = System::Drawing::Point(196, 118);
			   this->txtReceipt->Name = L"txtReceipt";
			   this->txtReceipt->Size = System::Drawing::Size(300, 32);
			   this->txtReceipt->TabIndex = 14;
			   // 
			   // lblReceipt
			   // 
			   this->lblReceipt->AutoSize = true;
			   this->lblReceipt->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->lblReceipt->Location = System::Drawing::Point(18, 122);
			   this->lblReceipt->Name = L"lblReceipt";
			   this->lblReceipt->Size = System::Drawing::Size(113, 25);
			   this->lblReceipt->TabIndex = 13;
			   this->lblReceipt->Text = L"Receipt No:";
			   // 
			   // cboMethod
			   // 
			   this->cboMethod->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			   this->cboMethod->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->cboMethod->FormattingEnabled = true;
			   this->cboMethod->Location = System::Drawing::Point(196, 76);
			   this->cboMethod->Name = L"cboMethod";
			   this->cboMethod->Size = System::Drawing::Size(300, 33);
			   this->cboMethod->TabIndex = 12;
			   // 
			   // btnRecordPayment
			   // 
			   this->btnRecordPayment->Font = (gcnew System::Drawing::Font(L"Segoe UI Semibold", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->btnRecordPayment->Location = System::Drawing::Point(18, 162);
			   this->btnRecordPayment->Name = L"btnRecordPayment";
			   this->btnRecordPayment->Size = System::Drawing::Size(230, 38);
			   this->btnRecordPayment->TabIndex = 9;
			   this->btnRecordPayment->Text = L"Record Payment";
			   this->btnRecordPayment->UseVisualStyleBackColor = true;
			   this->btnRecordPayment->Click += gcnew System::EventHandler(this, &frmFees::btnRecordPayment_Click);
			   // 
			   // lblMethod
			   // 
			   this->lblMethod->AutoSize = true;
			   this->lblMethod->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->lblMethod->Location = System::Drawing::Point(18, 80);
			   this->lblMethod->Name = L"lblMethod";
			   this->lblMethod->Size = System::Drawing::Size(84, 25);
			   this->lblMethod->TabIndex = 7;
			   this->lblMethod->Text = L"Method:";
			   this->lblMethod->Click += gcnew System::EventHandler(this, &frmFees::label1_Click);
			   // 
			   // txtAmountPaid
			   // 
			   this->txtAmountPaid->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->txtAmountPaid->Location = System::Drawing::Point(196, 34);
			   this->txtAmountPaid->Name = L"txtAmountPaid";
			   this->txtAmountPaid->Size = System::Drawing::Size(300, 32);
			   this->txtAmountPaid->TabIndex = 6;
			   // 
			   // lblAmountPaid
			   // 
			   this->lblAmountPaid->AutoSize = true;
			   this->lblAmountPaid->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->lblAmountPaid->Location = System::Drawing::Point(18, 38);
			   this->lblAmountPaid->Name = L"lblAmountPaid";
			   this->lblAmountPaid->Size = System::Drawing::Size(190, 25);
			   this->lblAmountPaid->TabIndex = 5;
			   this->lblAmountPaid->Text = L"Amount paid (GHS):";
			   // 
			   // dgvPayments
			   // 
			   this->dgvPayments->AllowUserToAddRows = false;
			   this->dgvPayments->AllowUserToDeleteRows = false;
			   this->dgvPayments->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			   this->dgvPayments->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			   this->dgvPayments->Location = System::Drawing::Point(566, 446);
			   this->dgvPayments->MultiSelect = false;
			   this->dgvPayments->Name = L"dgvPayments";
			   this->dgvPayments->ReadOnly = true;
			   this->dgvPayments->RowHeadersWidth = 51;
			   this->dgvPayments->RowTemplate->Height = 24;
			   this->dgvPayments->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			   this->dgvPayments->Size = System::Drawing::Size(560, 204);
			   this->dgvPayments->TabIndex = 13;
			   this->dgvPayments->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmFees::dgvPayments_CellClick);
			   // 
			   // btnClose
			   // 
			   this->btnClose->Font = (gcnew System::Drawing::Font(L"Segoe UI", 10.8F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				   static_cast<System::Byte>(0)));
			   this->btnClose->Location = System::Drawing::Point(1006, 668);
			   this->btnClose->Name = L"btnClose";
			   this->btnClose->Size = System::Drawing::Size(120, 40);
			   this->btnClose->TabIndex = 12;
			   this->btnClose->Text = L"Close";
			   this->btnClose->UseVisualStyleBackColor = true;
			   this->btnClose->Click += gcnew System::EventHandler(this, &frmFees::btnClose_Click);
			   // 
			   // frmFees
			   // 
			   this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			   this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			   this->ClientSize = System::Drawing::Size(1158, 728);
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
	private: System::Void cboStudent_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		if (loading) return;
		try { LoadFees(); }
		catch (Exception^ ex) { ShowError(ex); }
	}
	private: System::Void dgvFees_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) return;
		DataGridViewRow^ row = dgvFees->Rows[e->RowIndex];
		selectedFeeId = Convert::ToInt32(row->Cells["FeeID"]->Value);
		txtDescription->Text = row->Cells["Description"]->Value->ToString();
		txtAmountDue->Text = String::Format("{0:0.00}", row->Cells["AmountDue"]->Value);
		cboSemester->SelectedValue = row->Cells["SemesterID"]->Value;
		try { LoadPayments(); }
		catch (Exception^ ex) { ShowError(ex); }
	}
	private: System::Void dgvPayments_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) return;
		selectedPaymentId = Convert::ToInt32(dgvPayments->Rows[e->RowIndex]->Cells["PaymentID"]->Value);
	}
	private: System::Void btnAddFee_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ studentId = SelectedStudentId();
		String^ description = txtDescription->Text->Trim();
		double amount = 0;
		if (studentId->Length == 0 || cboSemester->SelectedValue == nullptr) { Warn("Choose a student and a semester."); return; }
		if (description->Length == 0) { Warn("Enter a description, e.g. Tuition 2026/2027 Semester 2."); return; }
		if (!Double::TryParse(txtAmountDue->Text->Trim(), amount) || amount <= 0) { Warn("Amount due must be a number above 0."); return; }
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"INSERT INTO fee (studentId, semesterId, description, amountDue) VALUES (@s, @sem, @d, @a)");
			cmd->Parameters->AddWithValue("@s", studentId);
			cmd->Parameters->AddWithValue("@sem", cboSemester->SelectedValue);
			cmd->Parameters->AddWithValue("@d", description);
			cmd->Parameters->AddWithValue("@a", amount);
			Db::Execute(cmd);
			MessageBox::Show("Fee added.");
			LoadFees();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}
	private: System::Void btnUpdateFee_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ description = txtDescription->Text->Trim();
		double amount = 0;
		if (selectedFeeId == 0) { Warn("Click a fee in the table first."); return; }
		if (description->Length == 0) { Warn("Enter a description."); return; }
		if (!Double::TryParse(txtAmountDue->Text->Trim(), amount) || amount <= 0) { Warn("Amount due must be a number above 0."); return; }
		try {
			Fee fee = LoadFee(selectedFeeId);
			if (amount < fee.getAmountPaid()) {
				Warn("Amount due cannot be less than what is already paid (GHS " + Money(fee.getAmountPaid()) + ").");
				return;
			}
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"UPDATE fee SET semesterId = @sem, description = @d, amountDue = @a WHERE feeId = @fee");
			cmd->Parameters->AddWithValue("@sem", cboSemester->SelectedValue);
			cmd->Parameters->AddWithValue("@d", description);
			cmd->Parameters->AddWithValue("@a", amount);
			cmd->Parameters->AddWithValue("@fee", selectedFeeId);
			Db::Execute(cmd);
			MessageBox::Show("Fee updated.");
			LoadFees();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}
	private: System::Void btnDeleteFee_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedFeeId == 0) { Warn("Click a fee in the table first."); return; }
		try {
			MySqlCommand^ countCmd = gcnew MySqlCommand("SELECT COUNT(*) FROM payment WHERE feeId = @fee");
			countCmd->Parameters->AddWithValue("@fee", selectedFeeId);
			if (Convert::ToInt32(Db::Scalar(countCmd)) > 0) {
				Warn("This fee already has payments. Delete its payments first.");
				return;
			}
			if (MessageBox::Show("Delete this fee?", "Confirm", MessageBoxButtons::YesNo, MessageBoxIcon::Question)
				!= System::Windows::Forms::DialogResult::Yes) return;

			MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM fee WHERE feeId = @fee");
			cmd->Parameters->AddWithValue("@fee", selectedFeeId);
			Db::Execute(cmd);
			MessageBox::Show("Fee deleted.");
			LoadFees();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}
	private: System::Void btnRecordPayment_Click(System::Object^ sender, System::EventArgs^ e) {
		double amount = 0;
		String^ receipt = txtReceipt->Text->Trim();
		if (selectedFeeId == 0) { Warn("Click the fee being paid in the fees table first."); return; }
		if (!Double::TryParse(txtAmountPaid->Text->Trim(), amount) || amount <= 0) { Warn("Amount paid must be a number above 0."); return; }
		if (receipt->Length == 0) { Warn("Enter the receipt number."); return; }
		try {
			Fee fee = LoadFee(selectedFeeId);
			if (amount > fee.calculateBalance() + 0.005) {
				Warn("Payment is more than the balance of GHS " + Money(fee.calculateBalance()) + ".");
				return;
			}
			MySqlCommand^ cmd = gcnew MySqlCommand(
				"INSERT INTO payment (feeId, amountPaid, paymentDate, method, receiptNo, recordedBy) "
				"VALUES (@fee, @a, CURDATE(), @m, @r, @by)");
			cmd->Parameters->AddWithValue("@fee", selectedFeeId);
			cmd->Parameters->AddWithValue("@a", amount);
			cmd->Parameters->AddWithValue("@m", cboMethod->Text);
			cmd->Parameters->AddWithValue("@r", receipt);
			cmd->Parameters->AddWithValue("@by", currentUser->email);   // audit: who recorded it
			Db::Execute(cmd);

			fee.recordPayment(amount);   // UML Fee: status after this payment
			MessageBox::Show("Payment recorded. This fee is now " + ToNet(fee.getPaymentStatus()) + ".");
			LoadFees();
		}
		catch (MySqlException^ ex) {
			if (ex->Number == 1062) Warn("That receipt number has already been used.");
			else ShowError(ex);
		}
		catch (Exception^ ex) { ShowError(ex); }
	}
	private: System::Void btnDeletePayment_Click(System::Object^ sender, System::EventArgs^ e) {
		if (selectedPaymentId == 0) { Warn("Click a payment in the payments table first."); return; }
		if (MessageBox::Show("Delete this payment?", "Confirm", MessageBoxButtons::YesNo, MessageBoxIcon::Question)
			!= System::Windows::Forms::DialogResult::Yes) return;
		try {
			MySqlCommand^ cmd = gcnew MySqlCommand("DELETE FROM payment WHERE paymentId = @p");
			cmd->Parameters->AddWithValue("@p", selectedPaymentId);
			Db::Execute(cmd);
			MessageBox::Show("Payment deleted.");
			LoadFees();
		}
		catch (Exception^ ex) { ShowError(ex); }
	}
	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
