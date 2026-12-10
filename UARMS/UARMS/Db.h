#pragma once

// Handles MySQL connections and the basic query operations used by the app.

namespace UARMS {
    using namespace System;
    using namespace System::Data;
    using namespace MySql::Data::MySqlClient;

    public ref class Db abstract sealed {
    public:
        static String^ ConnectionString() {
            return "datasource=localhost; port=3306; username=root; password=; database=uarms";
        }

        // Run a SELECT and return the rows as a DataTable.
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

        // Shortcut for a SELECT with no parameters.
        static DataTable^ GetTable(String^ sql) {
            return GetTable(gcnew MySqlCommand(sql));
        }

        // Run INSERT, UPDATE or DELETE and return the affected row count.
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

        // Run several commands as one transaction.
        // This is useful for records that need updates in multiple tables.
        static void ExecuteAll(System::Collections::Generic::List<MySqlCommand^>^ commands) {
            MySqlConnection^ conn = gcnew MySqlConnection(ConnectionString());
            conn->Open();
            MySqlTransaction^ tx = conn->BeginTransaction();
            try {
                for each(MySqlCommand ^ cmd in commands) {
                    cmd->Connection = conn;
                    cmd->Transaction = tx;
                    cmd->ExecuteNonQuery();
                }
                tx->Commit();
            }
            catch (Exception^) {
                tx->Rollback();
                throw;
            }
            finally {
                conn->Close();
            }
        }

        // Run a query that returns one value, such as COUNT or SUM.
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