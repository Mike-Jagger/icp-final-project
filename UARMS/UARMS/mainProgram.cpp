#include "frmLogin.h"
#include "frmMain.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace UARMS;

[STAThreadAttribute]
int main(array<String^>^ args) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    frmLogin^ login = gcnew frmLogin();
    login->ShowDialog();
    User^ user = login->user;

    if (user->id != 0) {
        Application::Run(gcnew frmMain(user));
    }
    return 0;
}
