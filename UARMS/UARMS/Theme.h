#pragma once
// Theme.h  (Member 3) - LOOKS ONLY.
// Colours, fonts, flat buttons, grid styling, a header band on each dialog,
// and a styled menu + welcome screen on the main window.
// It never reads or writes data and never changes what a button does.
//
// Usage (already added to every form's constructor, right after InitializeComponent()):
//     Theme::ApplyDialog(this, "Subtitle text");                 // most forms
//     Theme::ApplyDialog(this, "UARMS", "Subtitle", false);       // login (fixed title)
//     Theme::ApplyMain(this, menuStrip1, fullName, roleName);     // main window

namespace UARMS {
    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    // ---------- Colour palette (change these to re-colour the whole app) ----------
    public ref class Palette abstract sealed {
    public:
        static Color Primary() { return Color::FromArgb(122, 31, 43); }   // maroon
        static Color PrimaryHover() { return Color::FromArgb(146, 40, 55); }
        static Color PrimaryDark() { return Color::FromArgb(92, 22, 32); }
        static Color PrimarySoft() { return Color::FromArgb(248, 232, 235); }
        static Color Accent() { return Color::FromArgb(201, 150, 62); }  // gold line under headers
        static Color HeaderSub() { return Color::FromArgb(240, 214, 219); }
        static Color Page() { return Color::FromArgb(245, 246, 248); }
        static Color Surface() { return Color::White; }
        static Color Border() { return Color::FromArgb(209, 213, 219); }
        static Color Ink() { return Color::FromArgb(31, 41, 55); }
        static Color Muted() { return Color::FromArgb(107, 114, 128); }
        static Color Danger() { return Color::FromArgb(180, 35, 24); }
        static Color DangerSoft() { return Color::FromArgb(254, 236, 234); }
        static Color Success() { return Color::FromArgb(21, 128, 61); }
        static Color GridHeader() { return Color::FromArgb(243, 244, 246); }
        static Color GridAlt() { return Color::FromArgb(249, 250, 251); }
        static Color GridLine() { return Color::FromArgb(229, 231, 235); }
        static Color Disabled() { return Color::FromArgb(229, 231, 235); }
        static Color DisabledText() { return Color::FromArgb(156, 163, 175); }
    };

    // ---------- Menu colours for the main window ----------
    public ref class MenuColors : public ProfessionalColorTable {
    public:
        property Color MenuStripGradientBegin { virtual Color get() override { return Palette::Primary(); } }
        property Color MenuStripGradientEnd { virtual Color get() override { return Palette::Primary(); } }
        property Color ToolStripDropDownBackground { virtual Color get() override { return Palette::Surface(); } }
        property Color ImageMarginGradientBegin { virtual Color get() override { return Palette::Surface(); } }
        property Color ImageMarginGradientMiddle { virtual Color get() override { return Palette::Surface(); } }
        property Color ImageMarginGradientEnd { virtual Color get() override { return Palette::Surface(); } }
        property Color MenuBorder { virtual Color get() override { return Palette::Border(); } }
        property Color StatusStripGradientBegin { virtual Color get() override { return Palette::Surface(); } }
        property Color StatusStripGradientEnd { virtual Color get() override { return Palette::Surface(); } }
    };

    public ref class MenuRenderer : public ToolStripProfessionalRenderer {
    public:
        MenuRenderer() : ToolStripProfessionalRenderer(gcnew MenuColors()) {
            this->RoundedEdges = false;
        }
    protected:
        // Note: no "Rectangle" variables here on purpose. windows.h (pulled in by msclr) defines a
        // function called Rectangle, which clashes with System::Drawing::Rectangle. Plain ints avoid it.
        virtual void OnRenderMenuItemBackground(ToolStripItemRenderEventArgs^ e) override {
            int w = e->Item->Width;
            int h = e->Item->Height;
            if (!e->Item->IsOnDropDown) {
                // top bar item
                if (e->Item->Pressed) {
                    SolidBrush^ brush = gcnew SolidBrush(Palette::PrimaryDark());
                    e->Graphics->FillRectangle(brush, 0, 0, w, h);
                    delete brush;
                }
                else if (e->Item->Selected) {
                    SolidBrush^ brush = gcnew SolidBrush(Palette::PrimaryHover());
                    e->Graphics->FillRectangle(brush, 0, 0, w, h);
                    delete brush;
                }
            }
            else {
                // item inside a drop-down list
                Color back = (e->Item->Selected && e->Item->Enabled) ? Palette::PrimarySoft() : Palette::Surface();
                SolidBrush^ brush = gcnew SolidBrush(back);
                e->Graphics->FillRectangle(brush, 0, 0, w, h);
                delete brush;
            }
        }

        virtual void OnRenderToolStripBorder(ToolStripRenderEventArgs^ e) override {
            Pen^ pen = gcnew Pen(Palette::Border());
            if (dynamic_cast<ToolStripDropDown^>(e->ToolStrip) != nullptr) {
                e->Graphics->DrawRectangle(pen, 0, 0, e->ToolStrip->Width - 1, e->ToolStrip->Height - 1);
            }
            else if (dynamic_cast<StatusStrip^>(e->ToolStrip) != nullptr) {
                e->Graphics->DrawLine(pen, 0, 0, e->ToolStrip->Width, 0);
            }
            delete pen;
        }
    };

    // ---------- Keeps a dialog's header title in sync with the form's Text ----------
    public ref class HeaderTitleBinder {
    public:
        Label^ titleLabel;
        HeaderTitleBinder(Label^ label) { titleLabel = label; }
        void OnFormTextChanged(Object^ sender, EventArgs^ e) {
            titleLabel->Text = safe_cast<Form^>(sender)->Text;
        }
    };

    // ---------- Draws the welcome message on the empty main window ----------
    public ref class WelcomePainter {
    public:
        String^ fullName;
        String^ roleName;
        System::Drawing::Font^ bigFont;
        System::Drawing::Font^ subFont;
        WelcomePainter(String^ name, String^ role) { fullName = name; roleName = role; bigFont = nullptr; subFont = nullptr; }

        void OnPaint(Object^ sender, PaintEventArgs^ e) {
            Control^ area = safe_cast<Control^>(sender);
            if (bigFont == nullptr) {
                bigFont = gcnew System::Drawing::Font(L"Segoe UI Light", 26.0F);
                subFont = gcnew System::Drawing::Font(L"Segoe UI", 11.0F);
            }
            float width = (float)area->ClientSize.Width;
            float centreY = area->ClientSize.Height / 2.0F;
            float bigH = (float)bigFont->Height;
            float subH = (float)subFont->Height;

            RectangleF line1 = RectangleF(0, centreY - bigH - subH, width, bigH);
            RectangleF line2 = RectangleF(0, centreY - subH / 2, width, subH);
            RectangleF line3 = RectangleF(0, centreY + subH, width, subH);
            StringFormat^ centre = gcnew StringFormat();
            centre->Alignment = StringAlignment::Center;
            centre->LineAlignment = StringAlignment::Center;

            SolidBrush^ maroon = gcnew SolidBrush(Palette::Primary());
            SolidBrush^ grey = gcnew SolidBrush(Palette::Muted());
            e->Graphics->TextRenderingHint = System::Drawing::Text::TextRenderingHint::ClearTypeGridFit;
            e->Graphics->DrawString("Welcome, " + fullName, bigFont, maroon, line1, centre);
            e->Graphics->DrawString("Signed in as " + roleName + "   |   " +
                DateTime::Today.ToString("dddd, d MMMM yyyy"), subFont, grey, line2, centre);
            e->Graphics->DrawString("Use the menu above to get started.", subFont, grey, line3, centre);
            delete maroon;
            delete grey;

            // short gold accent line under the greeting
            int accentWidth = 64;
            SolidBrush^ gold = gcnew SolidBrush(Palette::Accent());
            e->Graphics->FillRectangle(gold, (area->ClientSize.Width - accentWidth) / 2, (int)line1.Bottom + 4, accentWidth, 3);
            delete gold;
        }

        void OnResize(Object^ sender, EventArgs^ e) {
            safe_cast<Control^>(sender)->Invalidate();
        }
    };

    // ---------- The theme itself ----------
    public ref class Theme abstract sealed {
    public:
        // Any dialog form: header band + styles for every control on it.
        static void ApplyDialog(Form^ form, String^ subtitle) {
            ApplyDialog(form, form->Text, subtitle, true);
        }

        static void ApplyDialog(Form^ form, String^ title, String^ subtitle, bool followFormText) {
            form->SuspendLayout();
            form->BackColor = Palette::Page();
            StyleControls(form->Controls);
            AddHeader(form, title, subtitle, followFormText);
            form->ResumeLayout(false);
            form->PerformLayout();
        }

        // Main MDI window: coloured menu, welcome text, status bar.
        static void ApplyMain(Form^ form, MenuStrip^ menu, String^ fullName, String^ roleName) {
            form->BackColor = Palette::Page();

            // Menu bar
            menu->Renderer = gcnew MenuRenderer();
            menu->Font = gcnew System::Drawing::Font(L"Segoe UI", 10.5F);
            menu->Padding = System::Windows::Forms::Padding(10, 6, 0, 6);
            for each (ToolStripItem ^ item in menu->Items) {
                item->ForeColor = Color::White;
                item->Padding = System::Windows::Forms::Padding(8, 2, 8, 2);
                ToolStripMenuItem^ top = dynamic_cast<ToolStripMenuItem^>(item);
                if (top == nullptr) continue;
                for each (ToolStripItem ^ child in top->DropDownItems) {
                    child->ForeColor = Palette::Ink();
                    child->Padding = System::Windows::Forms::Padding(4, 6, 4, 6);
                }
            }

            // Welcome text painted on the grey MDI area
            WelcomePainter^ painter = gcnew WelcomePainter(fullName, roleName);
            for each (Control ^ c in form->Controls) {
                MdiClient^ mdi = dynamic_cast<MdiClient^>(c);
                if (mdi == nullptr) continue;
                mdi->BackColor = Palette::Page();
                mdi->Paint += gcnew PaintEventHandler(painter, &WelcomePainter::OnPaint);
                mdi->Resize += gcnew EventHandler(painter, &WelcomePainter::OnResize);
            }

            // Status bar at the bottom
            StatusStrip^ status = gcnew StatusStrip();
            status->Renderer = gcnew MenuRenderer();
            status->SizingGrip = false;
            status->Font = gcnew System::Drawing::Font(L"Segoe UI", 9.75F);
            status->Padding = System::Windows::Forms::Padding(12, 4, 12, 4);
            ToolStripStatusLabel^ who = gcnew ToolStripStatusLabel("Signed in: " + fullName + "  (" + roleName + ")");
            who->ForeColor = Palette::Muted();
            who->Spring = true;
            who->TextAlign = ContentAlignment::MiddleLeft;
            ToolStripStatusLabel^ app = gcnew ToolStripStatusLabel("UARMS  |  University Academic Record Management System");
            app->ForeColor = Palette::Muted();
            status->Items->Add(who);
            status->Items->Add(app);
            form->Controls->Add(status);
        }

    private:
        static System::Drawing::Font^ UiFont(float size) {
            return gcnew System::Drawing::Font(L"Segoe UI", size);
        }
        static System::Drawing::Font^ UiFontSemibold(float size) {
            return gcnew System::Drawing::Font(L"Segoe UI Semibold", size);
        }

        static void StyleControls(Control::ControlCollection^ controls) {
            for each (Control ^ c in controls) {
                if (dynamic_cast<Button^>(c) != nullptr) {
                    Button^ b = safe_cast<Button^>(c);
                    b->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
                    b->UseVisualStyleBackColor = false;
                    b->Cursor = Cursors::Hand;
                    b->FlatAppearance->BorderSize = 1;
                    PaintButton(b);
                    b->EnabledChanged += gcnew EventHandler(&Theme::OnButtonEnabledChanged);
                }
                else if (dynamic_cast<DataGridView^>(c) != nullptr) {
                    StyleGrid(safe_cast<DataGridView^>(c));
                }
                else if (dynamic_cast<TextBox^>(c) != nullptr) {
                    TextBox^ t = safe_cast<TextBox^>(c);
                    t->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
                    t->BackColor = Palette::Surface();   // also for read-only boxes
                    t->ForeColor = Palette::Ink();
                }
                else if (dynamic_cast<ComboBox^>(c) != nullptr) {
                    ComboBox^ cb = safe_cast<ComboBox^>(c);
                    cb->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
                    cb->BackColor = Palette::Surface();
                    cb->ForeColor = Palette::Ink();
                }
                else if (dynamic_cast<GroupBox^>(c) != nullptr) {
                    GroupBox^ g = safe_cast<GroupBox^>(c);
                    g->BackColor = Palette::Surface();
                    g->ForeColor = Palette::Primary();
                    g->Font = UiFontSemibold(10.2F);
                    StyleControls(g->Controls);           // style what is inside the box
                }
                else if (dynamic_cast<CheckBox^>(c) != nullptr) {
                    c->ForeColor = Palette::Ink();
                    c->BackColor = Color::Transparent;
                }
                else if (dynamic_cast<Label^>(c) != nullptr) {
                    c->ForeColor = Palette::Ink();
                    c->BackColor = Color::Transparent;
                }
                else if (c->HasChildren) {
                    StyleControls(c->Controls);
                }
            }
        }

        static bool IsSecondaryButton(String^ name) {
            return name->Equals("btnClose") || name->Equals("btnCancel") || name->StartsWith("btnUpdate") ||
                name->Equals("btnSave") || name->Equals("btnPrint") || name->Equals("btnExport") ||
                name->Equals("btnShowReport") || name->Equals("btnCalculateAll");
        }

        static bool IsDangerButton(String^ name) {
            return name->Contains("Delete") || name->Contains("Drop");
        }

        // Colours a button by its role: primary (maroon), secondary (white) or danger (red outline).
        static void PaintButton(Button^ b) {
            String^ name = b->Name;
            if (!b->Enabled) {
                b->BackColor = Palette::Disabled();
                b->ForeColor = Palette::DisabledText();
                b->FlatAppearance->BorderColor = Palette::Disabled();
                return;
            }
            if (IsDangerButton(name)) {
                b->BackColor = Palette::Surface();
                b->ForeColor = Palette::Danger();
                b->FlatAppearance->BorderColor = Palette::Danger();
                b->FlatAppearance->MouseOverBackColor = Palette::DangerSoft();
                b->FlatAppearance->MouseDownBackColor = Palette::DangerSoft();
            }
            else if (IsSecondaryButton(name)) {
                b->BackColor = Palette::Surface();
                b->ForeColor = Palette::Ink();
                b->FlatAppearance->BorderColor = Palette::Border();
                b->FlatAppearance->MouseOverBackColor = Palette::Page();
                b->FlatAppearance->MouseDownBackColor = Palette::GridLine();
            }
            else {
                b->BackColor = Palette::Primary();
                b->ForeColor = Color::White;
                b->FlatAppearance->BorderColor = Palette::Primary();
                b->FlatAppearance->MouseOverBackColor = Palette::PrimaryHover();
                b->FlatAppearance->MouseDownBackColor = Palette::PrimaryDark();
            }
        }

        static void OnButtonEnabledChanged(Object^ sender, EventArgs^ e) {
            PaintButton(safe_cast<Button^>(sender));
        }

        static void StyleGrid(DataGridView^ g) {
            System::Drawing::Font^ cellFont = UiFont(10.0F);
            System::Drawing::Font^ headFont = UiFontSemibold(10.0F);

            g->BackgroundColor = Palette::Surface();
            g->BorderStyle = System::Windows::Forms::BorderStyle::None;
            g->CellBorderStyle = DataGridViewCellBorderStyle::SingleHorizontal;
            g->GridColor = Palette::GridLine();
            g->RowHeadersVisible = false;
            g->AllowUserToResizeRows = false;
            g->EnableHeadersVisualStyles = false;

            g->ColumnHeadersBorderStyle = DataGridViewHeaderBorderStyle::None;
            g->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
            g->ColumnHeadersHeight = headFont->Height * 2;
            g->ColumnHeadersDefaultCellStyle->BackColor = Palette::GridHeader();
            g->ColumnHeadersDefaultCellStyle->ForeColor = Palette::Ink();
            g->ColumnHeadersDefaultCellStyle->SelectionBackColor = Palette::GridHeader();
            g->ColumnHeadersDefaultCellStyle->SelectionForeColor = Palette::Ink();
            g->ColumnHeadersDefaultCellStyle->Font = headFont;
            g->ColumnHeadersDefaultCellStyle->Padding = System::Windows::Forms::Padding(6, 0, 6, 0);

            g->DefaultCellStyle->Font = cellFont;
            g->DefaultCellStyle->BackColor = Palette::Surface();
            g->DefaultCellStyle->ForeColor = Palette::Ink();
            g->DefaultCellStyle->SelectionBackColor = Palette::PrimarySoft();
            g->DefaultCellStyle->SelectionForeColor = Palette::Ink();
            g->DefaultCellStyle->Padding = System::Windows::Forms::Padding(6, 0, 6, 0);
            g->AlternatingRowsDefaultCellStyle->BackColor = Palette::GridAlt();
            g->RowTemplate->Height = (int)(cellFont->Height * 1.8);
        }

        // Maroon band across the top of a dialog with a title and subtitle.
        // Existing controls are moved down by the band's height, so nothing overlaps.
        static void AddHeader(Form^ form, String^ title, String^ subtitle, bool followFormText) {
            System::Drawing::Font^ titleFont = UiFontSemibold(15.0F);
            System::Drawing::Font^ subFont = UiFont(10.0F);
            int left = 32;
            int top = subFont->Height;
            int accentHeight = 3;
            int height = top + titleFont->Height + subFont->Height + top + accentHeight;

            for each (Control ^ c in form->Controls) {
                c->Top += height;
            }
            form->ClientSize = System::Drawing::Size(form->ClientSize.Width, form->ClientSize.Height + height);

            Panel^ header = gcnew Panel();
            header->Name = L"pnlThemeHeader";
            header->Dock = DockStyle::Top;
            header->Height = height;
            header->BackColor = Palette::Primary();

            Label^ titleLabel = gcnew Label();
            titleLabel->AutoSize = true;
            titleLabel->Font = titleFont;
            titleLabel->ForeColor = Color::White;
            titleLabel->BackColor = Color::Transparent;
            titleLabel->Text = title;
            titleLabel->Location = Point(left - 3, top - 4);

            Label^ subLabel = gcnew Label();
            subLabel->AutoSize = true;
            subLabel->Font = subFont;
            subLabel->ForeColor = Palette::HeaderSub();
            subLabel->BackColor = Color::Transparent;
            subLabel->Text = subtitle;
            subLabel->Location = Point(left - 1, top - 4 + titleFont->Height);

            Panel^ accent = gcnew Panel();
            accent->Dock = DockStyle::Bottom;
            accent->Height = accentHeight;
            accent->BackColor = Palette::Accent();

            header->Controls->Add(titleLabel);
            header->Controls->Add(subLabel);
            header->Controls->Add(accent);
            form->Controls->Add(header);

            if (followFormText) {
                HeaderTitleBinder^ binder = gcnew HeaderTitleBinder(titleLabel);
                form->TextChanged += gcnew EventHandler(binder, &HeaderTitleBinder::OnFormTextChanged);
            }
        }
    };
}