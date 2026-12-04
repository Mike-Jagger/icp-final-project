#pragma once

// One place for the MySQL connection string and the three ways the app talks to MySQL.

namespace UARMS {
    using namespace System;
    using namespace System::Data;
    using namespace MySql::Data::MySqlClient;

    public ref class Db abstract sealed {
    public:
        static String^ ConnectionString() {
            return "datasource=localhost; port=3306; username=root; password=; database=uarms";
        }

        // SELECT -> DataTable (for DataGridViews, ComboBoxes and loops)
        static DataTable^ GetTable(MySqlCommand^ cmd) {
            MySqlConnection^ conn = gcnew MySqlConnection(ConnectionString());
            try {
                cmd->Connection = conn;
                MySqlDataAdapter^ da = gcnew MySqlDataAdapter(cmd);
                DataTable^ dt = gcnew DataTable();
                da->Fill(dt);
                return dt;
            }
            finally {
                conn->Close();
            }
        }

        // Shortcut for SELECTs that have no parameters
        static DataTable^ GetTable(String^ sql) {
            return GetTable(gcnew MySqlCommand(sql));
        }

        // INSERT / UPDATE / DELETE -> number of rows changed
        static int Execute(MySqlCommand^ cmd) {
            MySqlConnection^ conn = gcnew MySqlConnection(ConnectionString());
            try {
                cmd->Connection = conn;
                conn->Open();
                return cmd->ExecuteNonQuery();
            }
            finally {
                conn->Close();
            }
        }

        // SELECT one value (COUNT, SUM ...) -> Object^ (may be DBNull)
        static Object^ Scalar(MySqlCommand^ cmd) {
            MySqlConnection^ conn = gcnew MySqlConnection(ConnectionString());
            try {
                cmd->Connection = conn;
                conn->Open();
                return cmd->ExecuteScalar();
            }
            finally {
                conn->Close();
            }
        }
    };
}