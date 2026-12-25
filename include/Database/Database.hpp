#pragma once

#include <SQLiteCpp/SQLiteCpp.h>
#include <Models/Customer.hpp>
#include <Models/Reservation.hpp>
#include <Table/RegularTable.hpp>
#include <Table/Table.hpp>
#include <Table/VIPTable.hpp>

class Database
{
   private:
    SQLite::Database _db;

   public:
    // Initialization
    Database(const std::string& dbPath);
    bool InitSchema(const std::string& schemaPath);

    // --- Customers ---
    bool InsertCustomer(const Customer& customer);
    bool DeleteCustomer(const unsigned int id);
    std::unordered_map<unsigned int, Customer> LoadCustomers();

    // --- Tables ---
    bool InsertTable(const Table& table);
    bool DeleteTable(const unsigned int id);
    std::vector<std::unique_ptr<Table>> LoadTables();

    // --- Reservations ---
    bool InsertReservation(const Reservation& reservation);
    bool DeleteReservation(unsigned int id);
    bool UpdateReservation(const Reservation& reservation);
    std::vector<std::unique_ptr<Reservation>> LoadReservations();
};
